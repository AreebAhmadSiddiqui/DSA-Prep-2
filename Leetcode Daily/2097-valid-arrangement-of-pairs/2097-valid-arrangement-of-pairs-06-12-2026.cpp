class Solution {
public:
    void dfs(int node, unordered_map<int, vector<int>> &adj, stack<int> &path) {
        while (!adj[node].empty()) {
            int child = adj[node].back();
            adj[node].pop_back(); // Mark this edge as visited by removing it
            dfs(child, adj, path);
        }
        path.push(node);
    }
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        // Ye ek concept pe based
        // Euler Path pe

        // which says 

        //  An Eulerian Path is a path that visits every edge exactly once but starts and ends at different vertices, it is called Semi-Eulerian.

        // Euler Path − A graph will have an Euler path if it has exactly two vertices with an odd degree. So the path will start at one of these vertices and end at the other.

        // Start and End Vertices: An Eulerian path exists only if at most one vertex has outdegree = indegree + 1 (the start) and at most one has indegree = outdegree + 1 (the end). ⁠


        // all edges are visited 
        // all edges are visited only once

        // Since ismien bhi hame pairs ko aise visit karna hai taki sare pairs visit ho ek baar aur ek certain path main follow karunga tabhi to poora graph travel kar paoge


        // Jaise take examlple

        // [[5,1],[4,5],[11,9],[9,4]]

        // lets say Istart from 9

        // 9 -> 4 -> 5 -> 1  ( but I missed 11)
        // so somehow I need to get the starting point right and since it is gauranteed that the answer exist so if I do dfs/bfs from there I would be able to follow the answer path

        // So what is 11???
        // the starting point -> yes
        // ansything special ( no incoming edge that is ??? )

        // Since in this we want a specifi pathor specific ordering to be followed so we can convert this into a directed graph

        unordered_map<int,vector<int>> adj;

        unordered_map<int,int> indegree,outdegree;
        for(auto &pair:pairs){
            int u=pair[0];
            int v=pair[1];

            adj[u].push_back(v);
            indegree[v]++;
            outdegree[u]++;
        }

        // Find start index

        int startNode=pairs[0][0];

        for(auto &pair:pairs){
            int u=pair[0];

            int uIndegree=indegree[u];
            int uOutdegree=outdegree[u];

            if(uOutdegree-1==uIndegree){ // only outgoing edge
                startNode=u;
            }
        }

        // a stack to store the path of nodes visited

        stack<int> path;
        dfs(startNode,adj,path);

        // path= {11,9,5,4,1}
        vector<vector<int>> ans;
        vector<int> ansPath;
        while(!path.empty()){
            ansPath.push_back(path.top());
            path.pop();
        }

        for(int i=0;i<ansPath.size()-1;i++){
            int u=ansPath[i];
            int v=ansPath[i+1];
            ans.push_back({u,v});
        }

        return ans;
        
    }
};