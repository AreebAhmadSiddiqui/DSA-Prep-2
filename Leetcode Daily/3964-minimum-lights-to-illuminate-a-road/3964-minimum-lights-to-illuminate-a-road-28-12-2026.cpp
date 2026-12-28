class Solution {
public:
    int minLights(vector<int>& lights) {
        int n=lights.size();
        vector<int> temp(n+1,0);

        for(int i=0;i<n;i++){
            if(lights[i]!=0){ 
                int radius=lights[i];
                temp[max(0,i-radius)]+=1; // light can reach till here
                temp[min(n,i+radius+1)]-=1;// light can reach till here
            }
        }

     
        for(int i=1;i<n;i++){
            temp[i]+=temp[i-1];
        }

        int ans=0;
        int cntZero=0;
        for(int i=0;i<n;i++){
            if(temp[i]==0) cntZero++;
            else {
                ans+=ceil(cntZero/3.0);
                cntZero=0;
            }
        }
        if(cntZero!=0) ans+=ceil(cntZero/3.0);
        return ans;
    }
};