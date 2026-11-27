class Solution {
public:
    int help(int i,int budget,int n,vector<vector<int>> &items,vector<int> &freeCopies,vector<vector<int>> &dp,int mini){

        if(i==n){
            // if budget is still left take all quanities of minimum cost item
            return budget/mini;
        }

        if(dp[i][budget]!=-1) return dp[i][budget];
        int pick=0;
        if(items[i][1]<=budget){
            pick=1+freeCopies[i]+help(i+1,budget-items[i][1],n,items,freeCopies,dp,mini);
        }
        int notPick=help(i+1,budget,n,items,freeCopies,dp,mini);

        return dp[i][budget]=max(pick,notPick);
    }
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        // explore all paths using pick not pick

        int mini=INT_MAX;
        int n=items.size();
        vector<int> freeCopies(n,0); // to get the ans in O(1)
        
        for(int i=0;i<n;i++){
            mini=min(mini,items[i][1]);
            for(int j=0;j<n;j++){
                if(i!=j && items[j][0]%items[i][0]==0) freeCopies[i]++;
            }
        }

        vector<vector<int>> dp(n+1,vector<int> (budget+1,-1));

        bool minEleCopiesTaken=false;
        return help(0,budget,n,items,freeCopies,dp,mini);
    }
};