class Solution {
public:
    int cntSetBit(int n){
        int cnt=0;
        while(n!=0){
            cnt+=n&1;
            n >>= 1;
        }
        return cnt;
    }
    int help(int mask,int n,vector<int> adj[],vector<int> &indegree,vector<int> &score,vector<int> &dp){

        // base case would be??? all visited
        
        if(cntSetBit(mask)==n) return 0;

        if(dp[mask]!=-1) return dp[mask];


        int maxProfit=0;

        for(int node=0;node<n;node++){

            if(mask & (1<<node)) continue; // i'th bit in mask is already set so don't visit

            if(indegree[node]) continue; // indegree is not zero so don't visit


            // let's visit it and
            // decrease the child's indegree 

            for(auto &child:adj[node]) indegree[child]--;

            int currPos=cntSetBit(mask)+1;
            maxProfit=max(maxProfit,score[node]*currPos+help((mask | 1<<node),n,adj,indegree,score,dp));

            //  backtrack

            for(auto &child:adj[node]) indegree[child]++;
        }

        return dp[mask]=maxProfit;

    }
    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        
        // took help (CWK) because here dp with bit mask is being used
        // so I was going in the right direction thought of following kahn's algo
        // thought of memoizing it
        // but ran into a problem that I would maintain states like (node,pos)
        // but here we also need to maintain vis[] and it will also change for all the states

        // so how to fix this

        // so whenever we want to maintain how which nodes we have visited we can use a mask

        // lets say n=3

        // a mask like a = 0 0 0 can represent all visited nodes

        // 001 means 1 is visited
        // 010 means 2 is visited
        // 101 means 1 and 3 are visited

        // Since there are max 22 nodes so we need our number would be max 2^22 => 4194304 less than 10^7

        // and for position to see which position it is currently we can count the number of nodes already set + 1


        vector<int> adj[n];

        vector<int> indegree(n,0);
        for(auto &it:edges){
            int u=it[0];
            int v=it[1];

            adj[u].push_back(v);
            indegree[v]++;
        }

        vector<int> dp(1<<n,-1);
        return help(0,n,adj,indegree,score,dp);
    }
};