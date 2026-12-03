# Kosaraju's Algorithm and Tarjan's Algorithm are two important graph algorithms used to find Strongly Connected Components (SCCs) in a Directed Graph.

  
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:

    void dfs1(int node, vector<vector<int>>& adj,
              vector<int>& vis, stack<int>& st) {

        vis[node] = 1;

        for (int v : adj[node]) {
            if (!vis[v]) {
                dfs1(v, adj, vis, st);
            }
        }

        st.push(node);
    }

    void dfs2(int node, vector<vector<int>>& rev,
              vector<int>& vis) {

        vis[node] = 1;

        for (int v : rev[node]) {
            if (!vis[v]) {
                dfs2(v, rev, vis);
            }
        }
    }

    int kosaraju(int V, vector<vector<int>>& adj) {

        vector<int> vis(V, 0);
        stack<int> st;

        // Step 1: DFS and stack ordering
        for (int i = 0; i < V; i++) {
            if (!vis[i]) {
                dfs1(i, adj, vis, st);
            }
        }

        // Step 2: Reverse the graph
        vector<vector<int>> rev(V);

        for (int i = 0; i < V; i++) {
            for (int v : adj[i]) {
                rev[v].push_back(i);
            }
        }

        // Step 3: DFS on reversed graph
        fill(vis.begin(), vis.end(), 0);

        int scc = 0;

        while (!st.empty()) {

            int node = st.top();
            st.pop();

            if (!vis[node]) {
                scc++;
                dfs2(node, rev, vis);
            }
        }

        return scc;
    }
};
