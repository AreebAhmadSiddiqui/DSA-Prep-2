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
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        // took help from youtube video but got the idea of the problem
        // So basically

        // s = "cba", pairs = [[0,1],[1,2]]

        // what does this mean 

        // 0 <-> 1 can be swapped with each other
        // 1 <-> 2 can be swapped with each other

        // but transitively 0 <-> 2 can be swapped with each other

        // that means these three can be swapped among themselves


        // s = "dcab", pairs = [[0,3],[1,2],[0,2]]

        // similaryly here

        // 0 - 3 
        // 0 - 2 => 2 - 3
        // 1 - 2 => 3 - 1 and 0 - 1 ( here also they all can be swapped among themselves)

        // s = "dcab", pairs = [[0,3],[1,2]]

        // here 0 <-> 3 and 1 <-> 2 that means 0 and 3 can be swapped with each other and 1 -> 2 can be swapped with each other

        // so if we want lexicographically smallest then what are the options

        // Sort each element in a component and put it in its respective indices

        // 0,3 ( d,b) after sorting (b,d)
        // 1,2 (c,a) after sorting (a,c)

        // that means bdac??? nooo

        // it means

        // b will go to 0 index and d on 3 index
        // c to 2 and a - 1

        // bacd this will be the final answer

        // So get DSU to form components 
        // in each componenet maintain a track of indices and the letters attached to them
        // sort these letters 
        // and place them in their respective indices

        int n=s.size();
        int m=pairs.size();

        DisjointSet dsu(n);
        for(int i=0;i<m;i++){
            int u=pairs[i][0];
            int v=pairs[i][1];

            dsu.unionBySize(u,v);
        }

        unordered_map<int,vector<int>> mp; // ( to store ultimateParIdx -> indices associated in its component (beause here all the indices can be swapped with each other))

        for(int i=0;i<n;i++){
            int uPar=dsu.findUPar(i);
            mp[uPar].push_back(i);
        }


        // now we have to sort and place them in their respective indices

        string ans(n,'#');

        for(auto &it:mp){
            vector<int> indices=it.second;

            string temp="";
            for(auto &idx:indices){
                temp+=s[idx];
            }

            sort(temp.begin(),temp.end());

            for(int i=0;i<indices.size();i++){
                int correctIdx=indices[i];
                char ch=temp[i];
                ans[correctIdx]=ch;
            }
        }


        return ans;
    }
};