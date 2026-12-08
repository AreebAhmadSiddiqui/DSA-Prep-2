class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        int n=nums.size();
        long long sum=0;

        for(int i=0;i<n;i++){
            sum+=nums[i];
        }

        int ans=-1;
        int mini=INT_MAX;
        long long leftPartSum=0,rightPartSum=0;

        for(int i=0;i<n;i++){
            leftPartSum+=nums[i];
            rightPartSum=sum-leftPartSum;
            int diff1=leftPartSum/(i+1);
            int diff2=n-i-1==0 ? 0 : rightPartSum/(n-i-1);
            int diff=abs(diff1-diff2);
            if(diff<mini){
                mini=diff;
                ans=i;
            }
        }
        return ans;
    }
};