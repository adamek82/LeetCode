# LeetCode — Quick Review (C++20 + SQL)

31 solved problems • recall the invariant and reconstruct the code from memory.

## 1. Hash tables, frequencies & C++ idioms

**Remember these API patterns first — especially the two meanings of `.second`.**

```cpp
// #217 Contains Duplicate
unordered_set<int> seen;
seen.reserve(nums.size());
for (int x : nums)
    if (!seen.insert(x).second) return true;
return false;
```

- `insert(x)` on a unique-key set returns `pair<iterator, bool>`: `.first` points to the element; `.second` is **true if newly inserted**. No separate lookup needed. Single-element `emplace` returns the same kind of pair.
- For a map iterator, `it->first` is the key and **`it->second` is the mapped value**, NOT the insertion flag.
- `reserve(n)` on a hash container reduces rehashing; on a vector it reserves capacity, not size.

**#1 Two Sum — lookup before insertion.** Store value → index, find the complement among earlier elements; never match an element with itself.

```cpp
if (auto it = seen.find(target - x); it != seen.end())
    return {it->second, i};
seen.emplace(x, i);
```

C++17 if-initializer limits the iterator's scope. `emplace` inserts only if the key is absent; it does NOT overwrite an existing value.

**#359 Logger Rate Limiter — two designs.**

```cpp
auto [it, inserted] = lastPrinted.try_emplace(move(message), timestamp);
if (inserted || timestamp - it->second >= 10) {
    it->second = timestamp;
    return true;
}
return false;
```

- C++17 structured binding: iterator + insertion flag. Unlike `emplace`, `try_emplace` does not construct the mapped object or move from key/value arguments when the key already exists. Neither overwrites; `insert_or_assign` does.
- `message` is passed by value: moving it transfers the local copy, not the caller's lvalue. An rvalue can avoid the initial copy too.
- Memory-saving alternative: queue of `pair<int,string>` + active set. Evict front entries with age >= 10 using `active.erase(printed.front().second); printed.pop();`. Reject if `!active.insert(message).second`; otherwise `printed.emplace(timestamp, move(message))`. Requires nondecreasing timestamps. Amortized expected O(1); space depends on active messages rather than all historical keys.

**#387 First Unique Character / #242 Valid Anagram.** Use `array<int,26> count{};` (zero-initialized). Index with `c - 'a'` only for lowercase ASCII. #387: count, then scan original order for frequency 1. #242: equal lengths, count up for first string, then reject if `--count[c - 'a'] < 0`. Map alternative: `++count[c]` inserts missing integer values as zero before incrementing.

Unicode follow-up: decode to `u32string` and count `char32_t` in an unordered_map. This compares code points, not user-perceived characters. UTF-8 bytes are not code points; canonical equivalence (é vs e + combining accent) requires normalization before comparison.

**#169 Majority Element — Boyer–Moore voting.**

```cpp
int candidate = nums.front(), count = 0;
for (int x : nums) {
    if (count == 0) candidate = x;
    count += x == candidate ? 1 : -1;
}
return candidate;
```

Cancel different pairs; a strict majority survives. O(n) / O(1). If majority is not guaranteed, verify with a second pass. Alternatives: hashmap (`++frequencies[x] > n/2`); bit counting (each majority bit occurs > n/2 times). For signed values, use `uint32_t{1} << bit`, accumulate bits with OR, then `bit_cast<int32_t>(result)` (C++20, `<bit>`).

## 2. Arrays, pointers, sums & search

| Problem | Recall the algorithm |
|---|---|
| #121 Best Time to Buy and Sell Stock | Maintain minimum price seen; maximize `price - minPrice`. Initialize minimum with `numeric_limits<int>::max()`, profit with 0. |
| #26 Remove Duplicates | Sorted array; handle empty input, start write=read=1. If `nums[read] != nums[write-1]`, assign `nums[write++] = nums[read]`. Return write (logical size). |
| #283 Move Zeroes | Stable compaction: copy nonzeros to `nums[pos++]`, then fill tail with zeros. Alternative: swap nonzero with position pos only if i != pos; advance pos. Skip unchanged assignments to minimize writes (not necessarily runtime). |
| #448 Disappeared Numbers | Values in [1,n]: mark `nums[abs(num)-1] = -abs(nums[abs(num)-1])`. Both abs operations matter: recover original value, never undo a mark. Remaining positive positions i correspond to missing i+1. Mutates input. |
| #1929 Concatenation | `ans.reserve(2 * nums.size());` then twice `ans.insert(ans.end(), nums.begin(), nums.end());`. Return ans: NRVO if performed, otherwise implicit move. |
| #1480 Running Sum | Running accumulator, push each prefix. Reserve result capacity; can also use `partial_sum` (in-place if mutation permitted). |
| #724 Pivot Index | Initialize left=0, right=total. For each i: subtract nums[i] from right, compare left==right, then add nums[i] to left. Pivot excluded from both sums. Return first match or -1. |
| #643 Maximum Average Subarray I | Fixed window width k: sum first k, initialize maximum to that sum (possibly negative); slide with `sum += nums[i] - nums[i-k]`. Maximize sum, divide once: `static_cast<double>(best) / k`. |

All above: O(n) time / O(1) auxiliary space excluding output. #303 trades O(n) stored space for constant-time queries:

```cpp
// #303 Range Sum Query - Immutable
vector<int> prefix(nums.size() + 1);
partial_sum(nums.begin(), nums.end(), prefix.begin() + 1);
// prefix[0] = 0; prefix[i] is the sum of the first i elements.
return prefix[right + 1] - prefix[left]; // inclusive [left, right]
```

**#704 Binary Search / #35 Search Insert Position.** Closed interval [left,right]; when empty, left is the insertion position (for #35's distinct values).

```cpp
int left = 0, right = static_cast<int>(nums.size()) - 1;
while (left <= right) {
    int mid = left + (right - left) / 2;
    if (nums[mid] == target) return mid;
    if (nums[mid] < target) left = mid + 1;
    else right = mid - 1;
}
return -1; // #704; return left for #35
```

O(log n) / O(1). STL alternative for #35: `lower_bound(begin, end, target) - begin` (first element >= target).

**C++ boundary reminders:** `size()` is unsigned; `ssize(c)` (C++20, `<iterator>`) is signed, not necessarily int. Avoid unsigned subtraction before casting. `accumulate(first,last,0LL)` uses long long accumulation; use 0 for int only when bounds allow. Widen sliding-window subtraction too if arbitrary int values are possible. Use `<numeric>` for accumulate/partial_sum.

## 3. Strings, stack, math, DP & SQL

| Problem | Recall the key trick |
|---|---|
| #125 Valid Palindrome | Half-open range [left,right), right=s.size(). Skip punctuation at both ends; compare lowercase s[left] and s[right-1]. Check boundaries after skipping. ASCII-only helpers; for `<cctype>`, cast char to unsigned char before isalnum/tolower. |
| #20 Valid Parentheses | Push the **expected closing** bracket. On closing: reject if empty or top != ch; otherwise pop. End must be empty. O(n) space worst case. |
| #14 Longest Common Prefix | Vertical: compare base[j] to each string, first short string/mismatch ends prefix. Horizontal: shrink prefix length. Sort alternative: compare lexicographically first and last strings; sorting is unnecessary overhead. |
| #28 First Occurrence in String | Test i <= ssize(haystack)-ssize(needle). Naive O(nm); your substr creates a temporary; `haystack.compare(i, needle.size(), needle) == 0` avoids it. STL alternative: find (returns npos on failure). |
| #13 Roman to Integer | Scan backwards with rbegin/rend; subtract current if smaller than previous, else add. Update previous every iteration. Valid Roman input assumed. |
| #9 Palindrome Number | Reject negative or nonzero ending in 0. Reverse only half the digits: while x > reversed, append x%10; x/=10. Test `x == reversed \|\| x == reversed/10` (odd middle digit). Avoids full reversal overflow. |
| #231 Power of Two | `n > 0 && (n & (n-1)) == 0` — clears lowest set bit; positivity also protects INT_MIN-1 via short-circuit. C++20 alternative: has_single_bit on unsigned input after positivity check. |
| #70 Climbing Stairs | Fibonacci recurrence f(n)=f(n-1)+f(n-2), f(1)=1, f(2)=2. Keep only the last two values. O(n)/O(1). |
| #1791 Center of Star Graph | Center is the common endpoint of any two edges. Compare edges[0][0] with both endpoints of edges[1]; otherwise return edges[0][1]. O(1). |
| #3360 Stone Removal Game | Simulate required moves 10,9,...; `n -= stones--` subtracts old stones then decrements. Alice wins after odd moves, so remaining stones counter is odd. O(1) under task bounds; if generalized, explicitly stop at zero. |
| #2235 Add Two Integers | Just return num1 + num2; constraints guarantee no overflow. |

**Small C++ reminders:** anonymous namespace gives helpers internal linkage; `constexpr` allows compile-time evaluation when possible; `noexcept` promises no exception escapes (otherwise terminate), not that throw syntax is forbidden. Prefer const references for read-only nontrivial inputs; a const member function promises not to mutate ordinary object state.

### SQL — reconstruct these three queries

```sql
-- #175 Combine Two Tables: keep even people without addresses (NULLs).
SELECT p.firstName, p.lastName, a.city, a.state
FROM Person p LEFT JOIN Address a ON p.personId = a.personId;

-- #181 Employees Earning More Than Their Managers: self-join.
SELECT w.name AS Employee
FROM Employee w JOIN Employee m ON w.managerId = m.id
WHERE w.salary > m.salary;

-- #1148 Article Views I: same author/viewer; unique sorted IDs.
SELECT DISTINCT author_id AS id
FROM Views WHERE author_id = viewer_id ORDER BY id ASC;
```

LEFT JOIN preserves unmatched left rows; INNER JOIN keeps matches only. DISTINCT deduplicates selected columns; ORDER BY defines result order.

**Before coding:** identify the invariant, check mutation permissions, empty/single-element input, duplicates, negative values, index bounds and overflow. State time/auxiliary space complexity. Hash-table bounds are expected, not worst-case.

*Scope: 28 C++ and 3 SQL solutions from the supplied archive. Extra STL alternatives are explicitly marked; #2667 (Hello World) is not in the archive.*
