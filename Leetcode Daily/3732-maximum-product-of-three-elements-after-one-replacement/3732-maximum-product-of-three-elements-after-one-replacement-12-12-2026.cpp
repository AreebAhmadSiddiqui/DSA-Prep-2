class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        

        // sort the number 

        // first two min and one max 
        // last three

        // if we replace negative then replace with -10^5
        // if positive then replace with 10^5 ( to attain max product )

        // so lets say we multiply

        // p*q

        // so two cases

        // i)  p*q > 0 -> replace 3rd with 10^5  ( only possible when both positive/negative)
        // ii) p*q < 0 -> replace 3rd with -10^5 ( only possible if one negative)

        // so if we think properly, we dont care about p and q ( we just want two max values irrespective of the sign )


        long long maxi=INT_MIN,smaxi=INT_MIN;

        for(int i=0;i<nums.size();i++){
            int absNum=abs(nums[i]);
            if(absNum>maxi){
                smaxi=maxi;
                maxi=absNum;
            }else if(absNum<=maxi && absNum>smaxi){
                smaxi=absNum;
            }
        }

        return maxi*smaxi*100000LL;

    }
};