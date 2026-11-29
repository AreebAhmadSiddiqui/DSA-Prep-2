class DisjointSet {
private:
    vector<int> rank;
    vector<int> size;
    vector<int> parent;
    
public:
    DisjointSet(int n) {
        
        rank.resize(n + 1, 0);
        parent.resize(n + 1);
        size.resize(n+1, 1);

        for (int i = 0; i <= n; i++) {
            parent[i] = i;
        }
    }
    int findUPar(int node) {
        if (node == parent[node])
            return node;
        return parent[node] = findUPar(parent[node]);
    }
    
    void unionBySize(int u, int v) {

        int ulp_u = findUPar(u);
        int ulp_v = findUPar(v);

        if (ulp_u == ulp_v) return;

        if (size[ulp_u] < size[ulp_v]) {

            parent[ulp_u] = ulp_v;
            size[ulp_v] += size[ulp_u];
        }
        else {
            parent[ulp_v] = ulp_u;
            size[ulp_u] += size[ulp_v];
        }
    }
};
class Solution {
public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        
        // ye to classic DSU problem hai
        // agar do bande kisi bhi restriction ko violate karenge to wo ek group ka hissa ni ho sakte
        // agar ni violate karenge to ho sakte hai
        // jo bhi restricted pairs unmein yahi to hai to ki wo directly aur indirectly same parent pe ni ane chahiye
        
        // Quick example
        // Suppose you have two existing friend groups:

        // Group 0: {0, 1} (parent = 0)

        // Group 2: {2, 3} (parent = 2)

        // Now suppose:

        // Restriction: [3, 1] → resU(3) = 2, resV(1) = 0

        // Request: [0, 2] → uPar = 0, vPar = 2

        // This means that 2 and 0 can never be merged ( so any pair (0,2) or (2,0) in request will not be entertained)


        vector<bool> ans;
        DisjointSet dsu(n);

        for(auto &it:requests){
            int u=it[0];
            int v=it[1];

            int uPar=dsu.findUPar(u);
            int vPar=dsu.findUPar(v);

            // If there are already in the same group so they can be friends
            if(uPar==vPar) ans.push_back(true);
            else{
                // you need to check if they are in the restricted pair
                bool friendPossible=true;
                for(auto &rest:restrictions){
                    int resU=dsu.findUPar(rest[0]);
                    int resV=dsu.findUPar(rest[1]);


                    if((uPar==resU && vPar==resV) || (uPar==resV && vPar==resU)) {
                        friendPossible=false;
                        break;
                    }
                }

                if(friendPossible){
                    dsu.unionBySize(u,v);
                }
                ans.push_back(friendPossible);
            }
        }

        return ans;
    }
};