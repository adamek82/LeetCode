#include "FindIfPathExistsInGraph_1971.h"

#include "common/UnionFind.h"

#include <queue>
#include <stack>
#include <unordered_map>
#include <unordered_set>
#include <vector>

using namespace std;

bool FindIfPathExistsInGraph_1971::validPathRecursiveDFS(
    int n,
    const vector<vector<int>>& edges,
    int source,
    int destination)
{
    if (source == destination) {
        return true;
    }

    vector<vector<int>> graph(n);
    for (const auto& edge : edges) {
        graph[edge[0]].push_back(edge[1]);
        graph[edge[1]].push_back(edge[0]);
    }

    vector<bool> visited(n, false);

    return recursive_dfs(source, destination, graph, visited);
}

bool FindIfPathExistsInGraph_1971::validPathIterativeDFS(
    [[maybe_unused]] int n,
    const vector<vector<int>>& edges,
    int source,
    int destination)
{
    if (source == destination) {
        return true;
    }

    unordered_map<int, vector<int>> graph;
    for (const auto& edge : edges) {
        graph[edge[0]].push_back(edge[1]);
        graph[edge[1]].push_back(edge[0]);
    }

    unordered_set<int> visited;
    stack<int> st;

    st.push(source);
    visited.insert(source);

    while (!st.empty()) {
        int node = st.top();
        st.pop();

        if (node == destination) {
            return true;
        }

        for (int neighbor : graph[node]) {
            if (visited.insert(neighbor).second) {
                st.push(neighbor);
            }
        }
    }

    return false;
}

bool FindIfPathExistsInGraph_1971::validPathBFS(
    [[maybe_unused]] int n,
    const vector<vector<int>>& edges,
    int source,
    int destination)
{
    if (source == destination) {
        return true;
    }

    unordered_map<int, vector<int>> graph;
    for (const auto& edge : edges) {
        graph[edge[0]].push_back(edge[1]);
        graph[edge[1]].push_back(edge[0]);
    }

    unordered_set<int> visited;
    queue<int> q;

    q.push(source);
    visited.insert(source);

    while (!q.empty()) {
        int node = q.front();
        q.pop();

        if (node == destination) {
            return true;
        }

        for (int neighbor : graph[node]) {
            if (visited.insert(neighbor).second) {
                q.push(neighbor);
            }
        }
    }

    return false;
}

bool FindIfPathExistsInGraph_1971::validPathUnionFind(
    int n,
    const vector<vector<int>>& edges,
    int source,
    int destination)
{
    UnionFind uf(n);

    for (const auto& edge : edges) {
        uf.unionSets(edge[0], edge[1]);
    }

    return uf.find(source) == uf.find(destination);
}

bool FindIfPathExistsInGraph_1971::recursive_dfs(
    int node,
    int destination,
    const vector<vector<int>>& graph,
    vector<bool>& visited)
{
    if (node == destination) {
        return true;
    }

    visited[node] = true;

    for (int neighbor : graph[node]) {
        if (!visited[neighbor] &&
            recursive_dfs(neighbor, destination, graph, visited)) {
            return true;
        }
    }

    return false;
}
