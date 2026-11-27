class Solution {
public:
    // int help(int i,int budget,int n,vector<vector<int>> &items,vector<int> &freeCopies,vector<vector<int>> &dp,int mini){

    //     if(i==n){
    //         // if budget is still left take all quanities of minimum cost item
    //         return budget/mini;
    //     }

    //     if(dp[i][budget]!=-1) return dp[i][budget];

    //     int pick=0;
    //     if(items[i][1]<=budget){
    //         pick=1+freeCopies[i]+help(i+1,budget-items[i][1],n,items,freeCopies,dp,mini);
    //     }
    //     int notPick=help(i+1,budget,n,items,freeCopies,dp,mini);

    //     return dp[i][budget]=max(pick,notPick);
    // }
    int tabulation(vector<vector<int>>& items, int budget){


        // Ismien ek doubt ho sakta hai ki kyun in base case seedhe minimum se divide kar diya
        // ho skata ho ki maine minimum wali free copies uthai hi na ho??
        // Ha bilkul ho sakta hai too????
        // to fir ye wala path max mein aega hi ni
        // wo wala path jismein minimum ki copies uthayi ho aur fir base case mein ae ho to minimum utha lega 
        // Han ye zaruri ni hai ki minimum + copies wala path guranteed max answer dega but haan recursion ki madad se sare raaste explore ho aenge

        // Agar base case mein budget >= mini bacha hai: Toh jis path ne minimum item ko skip kiya tha, wo freeCopies miss karne ki wajah se hamesha under-count karega. Uske mukable wo parallel path (jismein baaki saare items same hain, bas minimum item ko pehle hi pick kar liya tha) hamesha bada ya barabar answer dega—isliye max() automatically uss skip wale path ko reject kar dega.

        // Agar base case mein budget < mini bacha hai: Toh budget / mini waise bhi 0 dega, matlab minimum item khareeda hi nahi gaya—chahe pehle pick kiya ho ya na kiya ho.

        
        int mini=INT_MAX;
        int n=items.size();
        vector<int> freeCopies(n,0); // to get the ans in O(1)
        
        for(int i=0;i<n;i++){
            mini=min(mini,items[i][1]);
            for(int j=0;j<n;j++){
                if(i!=j && items[j][0]%items[i][0]==0) freeCopies[i]++;
            }
        }

        vector<vector<int>> dp(n+2,vector<int> (budget+1,0));

        for(int i=0;i<=budget;i++) dp[n][i]=i/mini;

        for(int i=n-1;i>=0;i--){
            for(int bud=0;bud<=budget;bud++){
                int pick=0;
                if(items[i][1]<=bud){
                    pick=1+freeCopies[i]+dp[i+1][bud-items[i][1]];
                }
                int notPick=dp[i+1][bud];

                dp[i][bud]=max(pick,notPick);
            }
        }

        return dp[0][budget];
    }

    int spaceOptimized(vector<vector<int>>& items, int budget) {
        int mini=INT_MAX;
        int n=items.size();
        vector<int> freeCopies(n,0); // to get the ans in O(1)
        
        for(int i=0;i<n;i++){
            mini=min(mini,items[i][1]);
            for(int j=0;j<n;j++){
                if(i!=j && items[j][0]%items[i][0]==0) freeCopies[i]++;
            }
        }

        vector<int> curr(budget+1,0),next(budget+1,0);

        for(int i=0;i<=budget;i++) next[i]=i/mini;

        for(int i=n-1;i>=0;i--){
            for(int bud=0;bud<=budget;bud++){
                int pick=0;
                if(items[i][1]<=bud){
                    pick=1+freeCopies[i]+next[bud-items[i][1]];
                }
                int notPick=next[bud];

                curr[bud]=max(pick,notPick);
            }
            next=curr;
        }

        return next[budget];
    }
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        // explore all paths using pick not pick

        // int mini=INT_MAX;
        // int n=items.size();
        // vector<int> freeCopies(n,0); // to get the ans in O(1)
        
        // for(int i=0;i<n;i++){
        //     mini=min(mini,items[i][1]);
        //     for(int j=0;j<n;j++){
        //         if(i!=j && items[j][0]%items[i][0]==0) freeCopies[i]++;
        //     }
        // }

        // vector<vector<int>> dp(n+1,vector<int> (budget+1,-1));

        // bool minEleCopiesTaken=false;
        // return help(0,budget,n,items,freeCopies,dp,mini);


        // return tabulation(items,budget);
        return spaceOptimized(items,budget);
    }
};