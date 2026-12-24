# PowerShell script for parallel incremental compilation with timing.
# Supports Debug/Release configurations and keeps outputs separated:
#   build\Debug\...
#   build\Release\...
#
# Incremental dependency tracking:
#   Uses cl.exe /showIncludes to capture header dependencies per translation unit.
#   Saves them under:
#     build\<Config>\obj\deps\<relative-source-path>.deps.txt
#   Rebuilds a translation unit if the .cpp file or any tracked project-local
#   header is newer than the corresponding .obj.
#
# Performance notes:
#   - We do not print noisy /showIncludes lines to the console.
#   - We also filter /showIncludes lines when compilation fails.
#   - We store only project-local headers, under $PSScriptRoot, as dependencies.
#     System headers almost never change and checking them would be expensive.
#   - We skip the link step if nothing was recompiled and the executable exists.
#   - We stop before linking if any compilation job fails.
#   - We regenerate compile_commands.json when:
#       * it is missing,
#       * any .cpp file is newer than the database,
#       * build.ps1 changed,
#       * the translation-unit list changed.
#
# Visual Studio discovery notes:
#   - We do not hardcode the vcvars64.bat path.
#   - We discover it via vswhere.exe and cache it under .vscode\vcvars64_path.txt.
#   - We cache the vcvars environment under .vscode\vcvars_env.ps1.
#   - We auto-regenerate vcvars_env.ps1 when vcvars64.bat changes.

param(
    # Base build directory (config subdirs will be created under it)
    [string]$BuildDir = (Join-Path $PSScriptRoot "build"),

    # Build configuration
    [ValidateSet("Debug", "Release")]
    [string]$Config = "Debug"
)

$ProjectRoot = (Resolve-Path -LiteralPath $PSScriptRoot).Path
$vscodeDir   = Join-Path $PSScriptRoot ".vscode"

# Resolve BuildDir (relative -> under project root)
if (![System.IO.Path]::IsPathRooted($BuildDir)) {
    $BuildDir = Join-Path $PSScriptRoot $BuildDir
}

# Ensure directories exist
if (!(Test-Path $vscodeDir)) { New-Item -ItemType Directory -Path $vscodeDir | Out-Null }
if (!(Test-Path $BuildDir))  { New-Item -ItemType Directory -Path $BuildDir  | Out-Null }

# Normalize BuildDir to an absolute path
$BuildDir = (Resolve-Path -LiteralPath $BuildDir).Path

# Discover translation units without entering generated or editor directories.
function Get-ProjectCppFiles {
    param(
        [string]$Root,
        [string]$OutputDir
    )

    $excludedDirNames = @(".git", ".vscode", "build", "out", "bin", "obj")
    $dirs = [System.Collections.Generic.Stack[string]]::new()
    $dirs.Push($Root)

    while ($dirs.Count -gt 0) {
        $dir = $dirs.Pop()

        Get-ChildItem -LiteralPath $dir -Filter "*.cpp" -File -ErrorAction Stop

        Get-ChildItem -LiteralPath $dir -Directory -Force -ErrorAction Stop |
            Where-Object {
                $excludedDirNames -notcontains $_.Name -and
                ![string]::Equals(
                    $_.FullName,
                    $OutputDir,
                    [System.StringComparison]::OrdinalIgnoreCase
                ) -and
                !(($_.Attributes -band [System.IO.FileAttributes]::ReparsePoint) -ne 0)
            } |
            ForEach-Object { $dirs.Push($_.FullName) }
    }
}

$cppFiles = @(Get-ProjectCppFiles -Root $ProjectRoot -OutputDir $BuildDir |
    Sort-Object FullName)

# -----------------------------------------------------------------------------
# Locate vcvars64.bat once (fast path: cached), otherwise discover via vswhere
# Cache file: .vscode\vcvars64_path.txt
# -----------------------------------------------------------------------------

$vcvarsPathCache = Join-Path $vscodeDir "vcvars64_path.txt"

function Resolve-VswherePath {
    # vswhere is normally installed here for VS 2017+ (including Build Tools).
    $candidates = @(
        (Join-Path ${env:ProgramFiles(x86)} "Microsoft Visual Studio\Installer\vswhere.exe"),
        (Join-Path ${env:ProgramFiles}       "Microsoft Visual Studio\Installer\vswhere.exe")
    ) | Where-Object { $_ -and $_.Trim().Length -gt 0 } | Select-Object -Unique

    foreach ($p in $candidates) {
        if (Test-Path -LiteralPath $p) { return $p }
    }

    return $null
}

function Resolve-Vcvars64Path {
    param(
        [string]$CacheFile
    )

    # 1) Fast path: cached and still valid
    if (Test-Path -LiteralPath $CacheFile) {
        $p = (Get-Content -LiteralPath $CacheFile -ErrorAction SilentlyContinue | Select-Object -First 1).Trim()
        if ($p -and (Test-Path -LiteralPath $p)) {
            return $p
        }
    }

    # 2) Discover via vswhere (official VS locator)
    $vswhere = Resolve-VswherePath
    if (!$vswhere) {
        throw "vswhere.exe not found. Install Visual Studio / Build Tools 2017+ (C++ workload) first."
    }

    # -latest: pick the most recent instance (Community/Pro/Enterprise/BuildTools)
    # -requires: ensure the VC x86/x64 toolchain is installed
    # -products *: include Build Tools
    $vsInstallPath = & $vswhere `
        -latest `
        -products * `
        -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 `
        -property installationPath

    if (!$vsInstallPath) {
        throw "No Visual Studio instance with 'VC Tools x86/x64' found. Install workload: Desktop development with C++."
    }

    $candidate = Join-Path $vsInstallPath "VC\Auxiliary\Build\vcvars64.bat"
    if (!(Test-Path -LiteralPath $candidate)) {
        throw "vcvars64.bat not found at: $candidate"
    }

    # 3) Write cache (single line, ASCII is enough for Windows paths)
    Set-Content -LiteralPath $CacheFile -Value $candidate -Encoding ASCII
    return $candidate
}

$vcvars64 = Resolve-Vcvars64Path -CacheFile $vcvarsPathCache

# -----------------------------------------------------------------------------
# vcvars environment cache:
#   .vscode\vcvars_env.ps1 + stamp that tracks vcvars64.bat mtime
# -----------------------------------------------------------------------------

$vcvarsCache = Join-Path $vscodeDir "vcvars_env.ps1"
$vcvarsStamp = Join-Path $vscodeDir "vcvars_env.stamp.txt"

function Get-VcvarsStampValue {
    param([string]$VcvarsBatPath)
    return (Get-Item -LiteralPath $VcvarsBatPath).LastWriteTimeUtc.Ticks.ToString()
}

$needVcvarsEnvRegen = $true
if ((Test-Path -LiteralPath $vcvarsCache) -and (Test-Path -LiteralPath $vcvarsStamp)) {
    $cachedStamp  = (Get-Content -LiteralPath $vcvarsStamp -ErrorAction SilentlyContinue | Select-Object -First 1).Trim()
    $currentStamp = Get-VcvarsStampValue -VcvarsBatPath $vcvars64
    if ($cachedStamp -eq $currentStamp) {
        $needVcvarsEnvRegen = $false
    }
}

if ($needVcvarsEnvRegen) {
    Write-Host "Generating vcvars environment cache (this should happen only after VS updates or first run)..."

    # Snapshot environment before and after vcvars.
    cmd.exe /c "set" >  (Join-Path $vscodeDir "before_vcvars.txt")
    cmd.exe /c "call `"$vcvars64`" && set" > (Join-Path $vscodeDir "after_vcvars.txt")

    # Persist only variables that changed as Set-Item commands.
    Compare-Object `
      (Get-Content (Join-Path $vscodeDir "before_vcvars.txt")) `
      (Get-Content (Join-Path $vscodeDir "after_vcvars.txt")) |
      Where-Object { $_.SideIndicator -eq '=>' } |
      ForEach-Object {
          if ($_.InputObject -match "^(.*?)=(.*)$") {
              "Set-Item -Path env:$($matches[1]) -Value `"$($matches[2])`""
          }
      } | Out-File -Encoding ASCII $vcvarsCache

    # Stamp so we can cheaply detect when vcvars changes.
    $stampValue = Get-VcvarsStampValue -VcvarsBatPath $vcvars64
    Set-Content -LiteralPath $vcvarsStamp -Value $stampValue -Encoding ASCII

    Remove-Item `
      (Join-Path $vscodeDir "before_vcvars.txt"), `
      (Join-Path $vscodeDir "after_vcvars.txt") `
      -ErrorAction SilentlyContinue
}

# Load cached vcvars environment
Write-Host "Loading cached vcvars environment..."
. $vcvarsCache

# Prefer English MSVC tool output (helps with log consistency and copy/paste to search engines).
# This is best-effort: it only works if the English language pack/resources are installed.
# Note: this is inherited by Start-Job child processes as well.
$env:VSLANG = "1033"

# -----------------------------------------------------------------------------
# Build directory layout (config-specific)
# -----------------------------------------------------------------------------

$ConfigBuildDir = Join-Path $BuildDir $Config
if (!(Test-Path $ConfigBuildDir)) { New-Item -ItemType Directory -Path $ConfigBuildDir | Out-Null }

$ObjDir = Join-Path $ConfigBuildDir "obj"
if (!(Test-Path $ObjDir)) { New-Item -ItemType Directory -Path $ObjDir | Out-Null }

# Remove stale compilation failure markers from previous build attempts.
Get-ChildItem -Path $ObjDir -Filter "*.failed" -Recurse -ErrorAction SilentlyContinue |
    Remove-Item -Force -ErrorAction SilentlyContinue

# Per-TU dependency files (one per .cpp)
$DepDir = Join-Path $ObjDir "deps"
if (!(Test-Path $DepDir)) { New-Item -ItemType Directory -Path $DepDir | Out-Null }

# Detect the number of logical processors
$maxParallel = [System.Environment]::ProcessorCount
$jobs       = @()
$objFiles   = @()

# Track whether we actually compiled anything in this run
$compiledAny = $false
$compileFailed = $false

# Start timing
$startTime = [System.Diagnostics.Stopwatch]::StartNew()

# Shared compiler PDB per config (so /Zi does not spill vc*.pdb into the project root)
$compilerPdb = Join-Path $ConfigBuildDir "vc_compile.pdb"

# --- Determine flags per configuration ---
$commonFlags = @(
    # Use /std:c++latest to pick up the newest language mode supported by the installed MSVC.
    '/std:c++latest',
    '/utf-8',
    '/EHsc',
    '/nologo',
    '/FS',
    '/W4',
    '/permissive-',
    '/external:anglebrackets',
    '/external:W0'
)

# Debug vs Release flags
if ($Config -eq "Debug") {
    $configFlags = @(
        '/Od',
        '/Zi',
        '/MDd',
        '/D_DEBUG'
    )
    $linkExtraFlags = @(
        '/DEBUG',
        '/INCREMENTAL'
    )
} else {
    $configFlags = @(
        '/O2',
        '/Zi',
        '/MD',
        '/DNDEBUG'
    )
    $linkExtraFlags = @(
        '/DEBUG',
        '/INCREMENTAL:NO',
        '/OPT:REF',
        '/OPT:ICF'
    )
}

# --- Include/define flags (explicit, so we don't rely on "environment magic") ---
$includeFlags = @(
    '/I"{0}"' -f $ProjectRoot
)
if ($env:INCLUDE) {
    $includeFlags += $env:INCLUDE.Split(';') |
        Where-Object { $_ -and $_.Trim().Length -gt 0 } |
        ForEach-Object { '/I"{0}"' -f $_ }
}
$defineFlags = @()

function Get-RelativePathCompat {
    param(
        [string]$BasePath,
        [string]$TargetPath
    )

    $baseFull = [System.IO.Path]::GetFullPath($BasePath)
    $targetFull = [System.IO.Path]::GetFullPath($TargetPath)

    # Uri.MakeRelativeUri treats BasePath as a directory only if it ends with a separator.
    if (!$baseFull.EndsWith([System.IO.Path]::DirectorySeparatorChar)) {
        $baseFull += [System.IO.Path]::DirectorySeparatorChar
    }

    $baseUri = New-Object System.Uri($baseFull)
    $targetUri = New-Object System.Uri($targetFull)

    # Different drives/schemes cannot be expressed as a normal relative path.
    # In this project all sources should be under ProjectRoot, so this is just a safety net.
    if ($baseUri.Scheme -ne $targetUri.Scheme) {
        return $targetFull
    }

    $relativeUri = $baseUri.MakeRelativeUri($targetUri)
    $relativePath = [System.Uri]::UnescapeDataString($relativeUri.ToString())

    if ($targetUri.Scheme -eq "file") {
        $relativePath = $relativePath.Replace(
            '/',
            [System.IO.Path]::DirectorySeparatorChar
        )
    }

    return $relativePath
}

function Get-TranslationUnitOutputs {
    param(
        [System.IO.FileInfo]$CppFile,
        [string]$ObjectRoot,
        [string]$DependencyRoot
    )

    $relativePath = Get-RelativePathCompat `
        -BasePath $ProjectRoot `
        -TargetPath $CppFile.FullName

    $extension = [System.IO.Path]::GetExtension($relativePath)
    $relativeWithoutExtension = $relativePath.Substring(
        0,
        $relativePath.Length - $extension.Length
    )

    $objFile = Join-Path $ObjectRoot ($relativeWithoutExtension + ".obj")
    $depFile = Join-Path $DependencyRoot ($relativeWithoutExtension + ".deps.txt")
    $failFile = Join-Path $ObjectRoot ($relativeWithoutExtension + ".failed")

    return [PSCustomObject]@{
        ObjFile  = $objFile
        DepFile  = $depFile
        FailFile = $failFile
    }
}

function Initialize-ParentDirectory {
    param([string]$Path)

    $parent = Split-Path -Parent $Path

    if (!(Test-Path -LiteralPath $parent)) {
        New-Item -ItemType Directory -Path $parent -Force | Out-Null
    }
}

# --- Generate compile_commands.json for IntelliSense (MSVC), only when needed ---
$compileCommandsPath       = Join-Path $ConfigBuildDir "compile_commands.json"
$compileCommandsLatest     = Join-Path $BuildDir "compile_commands.json"
$compileCommandsSourceList = Join-Path $ConfigBuildDir "compile_commands.sources.txt"

# Timestamps alone are not enough here. A pure git mv can change the source
# path set without changing file contents, and compile_commands.json must still
# be regenerated so IDE metadata and object output paths stay correct.
$currentCompileDbSources = @(
    $cppFiles |
        ForEach-Object {
            Get-RelativePathCompat `
                -BasePath $ProjectRoot `
                -TargetPath $_.FullName
        } |
        Sort-Object
)

$needCompileDb = $false
if (!(Test-Path -LiteralPath $compileCommandsPath)) {
    $needCompileDb = $true
} else {
    $ccTime = (Get-Item -LiteralPath $compileCommandsPath).LastWriteTime

    if (($cppFiles | Where-Object { $_.LastWriteTime -gt $ccTime }).Count -gt 0) {
        $needCompileDb = $true
    }

    # If build.ps1 itself changed, the commands/flags might have changed too.
    if ((Get-Item -LiteralPath $MyInvocation.MyCommand.Path).LastWriteTime -gt $ccTime) {
        $needCompileDb = $true
    }

    # Regenerate if the translation-unit list changed, even if timestamps did not.
    # This catches moved, added, removed, or renamed .cpp files.
    if (!(Test-Path -LiteralPath $compileCommandsSourceList)) {
        $needCompileDb = $true
    } else {
        $previousCompileDbSources = @(
            Get-Content `
                -LiteralPath $compileCommandsSourceList `
                -ErrorAction SilentlyContinue
        )

        $sourceListDiff = Compare-Object `
            -ReferenceObject $previousCompileDbSources `
            -DifferenceObject $currentCompileDbSources

        if ($sourceListDiff) {
            $needCompileDb = $true
        }
    }
}

if ($needCompileDb) {
    # Absolute path to cl.exe (after vcvars is loaded, it should be resolvable)
    $clPath = (Get-Command cl.exe).Source

    $compileDb = @()
    foreach ($file in $cppFiles) {
        $outputs = Get-TranslationUnitOutputs `
            -CppFile $file `
            -ObjectRoot $ObjDir `
            -DependencyRoot $DepDir

        $objFile = $outputs.ObjFile

        Initialize-ParentDirectory -Path $objFile

        $cmdParts = @(
            ('"{0}"' -f $clPath)
        ) + $commonFlags + $configFlags + @(
            ('/Fd"{0}"' -f $compilerPdb),
            '/c',
            ('/Fo"{0}"' -f $objFile)
        ) + $includeFlags + $defineFlags + @(
            ('"{0}"' -f $file.FullName)
        )

        $compileDb += [PSCustomObject]@{
            directory = $ProjectRoot
            command   = ($cmdParts -join ' ')
            file      = $file.FullName
            output    = $objFile
        }
    }

    # Write JSON as UTF-8 without BOM (cpptools/clangd both handle this well)
    $json = ($compileDb | ConvertTo-Json -Depth 6)
    $utf8NoBom = New-Object System.Text.UTF8Encoding($false)
    [System.IO.File]::WriteAllText($compileCommandsPath, $json, $utf8NoBom)

    # Keep a stable "latest" path for VSCode settings
    Copy-Item -LiteralPath $compileCommandsPath -Destination $compileCommandsLatest -Force

    Set-Content `
        -LiteralPath $compileCommandsSourceList `
        -Value $currentCompileDbSources `
        -Encoding ASCII

    Write-Host "Generated compile_commands.json at: $compileCommandsPath"
    Write-Host "Updated IDE compile_commands.json at: $compileCommandsLatest"
} else {
    Write-Host "compile_commands.json is up-to-date."
}

# ---------------------------------------------------------------------------
# Dependency tracking helpers
# ---------------------------------------------------------------------------

function Test-NeedsRebuild {
    param(
        [System.IO.FileInfo]$CppFile,
        [string]$ObjFile,
        [string]$DepFile
    )

    if (!(Test-Path $ObjFile)) { return $true }

    $objTime = (Get-Item $ObjFile).LastWriteTime
    # Changes to compiler options must invalidate cached object files.
    if ((Get-Item -LiteralPath $PSCommandPath).LastWriteTime -gt $objTime) { return $true }
    if ($CppFile.LastWriteTime -gt $objTime) { return $true }

    # If we don't have deps yet, do one compile to generate them.
    if (!(Test-Path $DepFile)) { return $true }

    $deps = Get-Content -LiteralPath $DepFile -ErrorAction SilentlyContinue
    foreach ($d in $deps) {
        if ($d -and (Test-Path $d)) {
            if ((Get-Item $d).LastWriteTime -gt $objTime) { return $true }
        }
    }

    return $false
}

function Wait-CompileJobs {
    param(
        [array]$Jobs
    )

    $failed = $false

    foreach ($j in $Jobs) {
        Receive-Job -Job $j -Wait

        # Treat abnormal job termination as a build failure.
        # Note: compiler failures are also signaled explicitly with *.failed marker files,
        # because Start-Job may still end with State = Completed after a non-zero tool exit.
        if ($j.State -ne 'Completed') {
            $failed = $true
        }

        Remove-Job -Id $j.Id
    }

    return $failed
}

# Compile only changed .cpp files in parallel
foreach ($file in $cppFiles) {
    $outputs = Get-TranslationUnitOutputs `
        -CppFile $file `
        -ObjectRoot $ObjDir `
        -DependencyRoot $DepDir

    $objFile  = $outputs.ObjFile
    $depFile  = $outputs.DepFile
    $failFile = $outputs.FailFile

    Initialize-ParentDirectory -Path $objFile
    Initialize-ParentDirectory -Path $depFile
    Initialize-ParentDirectory -Path $failFile

    if (Test-NeedsRebuild -CppFile $file -ObjFile $objFile -DepFile $depFile) {

        $compiledAny = $true

        $relativeSource = Get-RelativePathCompat `
            -BasePath $ProjectRoot `
            -TargetPath $file.FullName

        Write-Host "Compiling $relativeSource"

        # Remove stale failure marker for this translation unit.
        Remove-Item -LiteralPath $failFile -ErrorAction SilentlyContinue

        $job = Start-Job -ScriptBlock {
            param ($file, $relativeSource, $objFile, $depFile, $failFile, $compilerPdb, $commonFlags, $configFlags, $includeFlags, $defineFlags, $projectRoot)

            function Test-IsShowIncludesLine {
                param([string]$Line)

                # /showIncludes output is not stable across MSVC versions and localization packs.
                # Different toolset builds may use different wording (even in the same language),
                # so the regex intentionally matches multiple EN/PL variants seen in the wild.
                # Example (EN): "Note: including file:  C:\path\to\header.h"
                # Example (PL): "Uwaga: uwzględniono plik:  C:\path\to\header.h"
                # Example (PL): "Uwaga: w tym pliku:  C:\path\to\header.h"
                return $Line -match '^(?:Note|Uwaga)\s*:\s*(?:including file|uwzględniono plik|w tym pliku)\s*:'
            }

            function Test-IsCompilerSourceBanner {
                param(
                    [string]$Line,
                    [string]$SourceName,
                    [string]$SourceFullName,
                    [string]$RelativeSource
                )

                if (!$Line) {
                    return $false
                }

                $trimmed = $Line.Trim()

                return `
                    ($trimmed -eq $SourceName) -or
                    ($trimmed -eq $RelativeSource) -or
                    ($trimmed -eq $SourceFullName)
            }

            $sourceName = $file.Name
            $sourceFullName = $file.FullName

            # Compile with /showIncludes so we can persist header dependencies for next builds.
            # We intentionally do NOT print the noisy include lines to the console.
            $flags = @(
                $commonFlags + $configFlags + @(
                    ('/Fd"{0}"' -f $compilerPdb),
                    '/showIncludes',
                    '/c',
                    ('/Fo"{0}"' -f $objFile),
                    ('"{0}"' -f $file.FullName)
                ) + $includeFlags + $defineFlags
            ) -join ' '

            $output = cmd.exe /c ("cl.exe " + $flags + " 2>&1")
            $compileExitCode = $LASTEXITCODE

            # If compilation failed, print only meaningful diagnostics.
            # Do not print noisy /showIncludes lines.
            if ($compileExitCode -ne 0) {
                foreach ($line in $output) {
                    if ($line -and
                        ($line.Trim().Length -gt 0) -and
                        !(Test-IsShowIncludesLine -Line $line) -and
                        !(Test-IsCompilerSourceBanner `
                            -Line $line `
                            -SourceName $sourceName `
                            -SourceFullName $sourceFullName `
                            -RelativeSource $relativeSource)) {
                        Write-Host $line
                    }
                }

                Set-Content -LiteralPath $failFile -Value $compileExitCode -Encoding ASCII
                return
            }

            # Parse /showIncludes output and persist dependencies.
            # We store ONLY project-local headers (under $projectRoot). System headers are excluded.
            $deps = New-Object System.Collections.Generic.HashSet[string] ([StringComparer]::OrdinalIgnoreCase)

            foreach ($line in $output) {
                if ($line -match '^(?:Note|Uwaga)\s*:\s*(?:including file|uwzględniono plik|w tym pliku)\s*:\s*(.+)$') {
                    $p = $matches[1].Trim()
                    if ($p) {
                        try {
                            $resolved = (Resolve-Path -LiteralPath $p -ErrorAction Stop).Path
                            if ($resolved.StartsWith($projectRoot, [System.StringComparison]::OrdinalIgnoreCase)) {
                                [void]$deps.Add($resolved)
                            }
                        } catch {
                            # Ignore unresolvable paths; they are almost always system headers.
                        }
                    }
                } else {
                    # Print meaningful compiler output only.
                    # Suppress cl.exe source-file banner; keep warnings and diagnostics.
                    if ($line -and
                        ($line.Trim().Length -gt 0) -and
                        !(Test-IsCompilerSourceBanner `
                            -Line $line `
                            -SourceName $sourceName `
                            -SourceFullName $sourceFullName `
                            -RelativeSource $relativeSource)) {
                        Write-Host $line
                    }
                }
            }

            # Compilation succeeded, so remove any stale failure marker and write deps.
            Remove-Item -LiteralPath $failFile -ErrorAction SilentlyContinue

            # Write one dependency per line (ASCII is enough for Windows paths).
            Set-Content -LiteralPath $depFile -Value ($deps | Sort-Object) -Encoding ASCII

        } -ArgumentList $file, $relativeSource, $objFile, $depFile, $failFile, $compilerPdb, $commonFlags, $configFlags, $includeFlags, $defineFlags, $ProjectRoot

        $jobs += $job
    } else {
        $relativeSource = Get-RelativePathCompat `
            -BasePath $ProjectRoot `
            -TargetPath $file.FullName

        Write-Host "Skipping $relativeSource, up-to-date."
    }

    $objFiles += $objFile

    # Limit the number of concurrent jobs to avoid CPU overload
    if ($jobs.Count -ge $maxParallel) {
        if (Wait-CompileJobs -Jobs $jobs) {
            $compileFailed = $true
        }

        if ((Get-ChildItem -Path $ObjDir -Filter "*.failed" -Recurse -ErrorAction SilentlyContinue).Count -gt 0) {
            $compileFailed = $true
        }

        $jobs = @()

        if ($compileFailed) {
            Write-Error "Compilation failed. Build stopped before linking."
            exit 1
        }
    }
}

# Wait for any remaining compilation jobs to finish
if ($jobs.Count -gt 0) {
    Write-Host "Waiting for compilation jobs to finish..."

    if (Wait-CompileJobs -Jobs $jobs) {
        $compileFailed = $true
    }

    if ((Get-ChildItem -Path $ObjDir -Filter "*.failed" -Recurse -ErrorAction SilentlyContinue).Count -gt 0) {
        $compileFailed = $true
    }

    $jobs = @()
}

if ($compileFailed) {
    Write-Error "Compilation failed. Build stopped before linking."
    exit 1
}

# Linking step (skip if nothing was recompiled)
$exeOut  = Join-Path $ConfigBuildDir "TestsRunner.exe"
if ($compiledAny -or !(Test-Path $exeOut)) {
    Write-Host "Linking executable (via response file)..."

    # Resolve linker path explicitly to avoid accidental PATH collisions
    # (e.g., other toolchains installing their own link.exe).
    $linkPath = (Get-Command link.exe).Source

    $linkRsp = Join-Path $ConfigBuildDir "link.rsp"
    $pdbOut  = Join-Path $ConfigBuildDir "TestsRunner.pdb"
    $ilkOut  = Join-Path $ConfigBuildDir "TestsRunner.ilk"

    # Build RSP contents: each .obj on a separate line + linker options
    $lines = @()
    $lines += ($objFiles | ForEach-Object { '"{0}"' -f $_ })
    $lines += $linkExtraFlags
    $lines += ('/OUT:"{0}"' -f $exeOut)
    $lines += ('/PDB:"{0}"' -f $pdbOut)
    $lines += ('/ILK:"{0}"' -f $ilkOut)
    $lines += '/LTCG:OFF'

    # Important: use ASCII, NOT the default UTF-16
    Set-Content -Path $linkRsp -Value ($lines -join [Environment]::NewLine) -Encoding ASCII

    # Run the linker with the RSP
    cmd.exe /c "`"$linkPath`" /nologo @`"$linkRsp`""

    if ($LASTEXITCODE -ne 0) {
        Write-Error "Linking failed."
        exit $LASTEXITCODE
    }
} else {
    Write-Host "Link step skipped (no compilation, executable already exists)."
}

# Stop timing
$endTime = $startTime.Elapsed
Write-Host "$Config build completed in $($endTime.TotalMilliseconds) ms."
Write-Host "Output: $exeOut"
