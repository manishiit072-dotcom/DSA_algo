# Kahn's Algorithm is used to find the Topological Sorting of a Directed Acyclic Graph (DAG) using BFS (Breadth-First Search).
class Solution {
  public:
    vector<int> topoSort(int V, vector<vector<int>>& edges) {
      vector<vector<int>> adj(V);
      queue<int> q;
      vector<int> ans;
      vector<int> indegree(V,0);
      for(int i=0;i<edges.size();i++)
      {
          int u=edges[i][0];
          int v=edges[i][1];
          adj[u].push_back(v);
      }
      
      for(int i=0;i<V;i++)
      {
          for(int adjnode:adj[i])
          {
              indegree[adjnode]++;
          }
      }
      
      for(int i=0;i<V;i++)
      {
          if(indegree[i]==0)
          {
              q.push(i);
          }
      }
      
      while(!q.empty())
      {
          int node=q.front();
          q.pop();
          ans.push_back(node);
          for(int adjnode:adj[node])
          {
              indegree[adjnode]--;
              if(indegree[adjnode]==0)
              {
                  q.push(adjnode);
              }
          }
          
      }
      
      return ans;
    }
};
