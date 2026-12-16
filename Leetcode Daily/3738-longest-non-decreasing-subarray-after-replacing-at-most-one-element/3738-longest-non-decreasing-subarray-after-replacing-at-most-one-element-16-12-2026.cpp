class Solution {
public:
    int longestSubarray(vector<int>& nums) {

        // So took help from CWM
        // So for sure we can increase the len of any increasing subarray by 1 ( this is for sure)
        // Second option is that can we merge which I was doing
        // But here we have two choices to merge

        // 1 2 4 3 6  -> ( either change 4 or 3 because here only the dip is there)
        // But what are the options

        // let's say we change 3 to something (x)
        // to merge we need

        // the change should be in the range 4 to 6 ( that is nums[i-1] <= x <= nums[i+1] ( it means -> ) nums[i-1] <= nums[i+1])

        // Second way
        // change 4 to something (x)

        // then the new number should be between 2 to 3 ( that is nums[i-2] <= x <= nums[i] ( it means -> ) nums[i-2] <= nums[i] )
        // that's it

        // so we need currLen and prevLen to check total len if we merge


        int n=nums.size();
        int prevLen=0;

        int maxLen=0;
        int i=0;
        while(i<n){
            int j=i;
            while(j+1<n && nums[j]<=nums[j+1]) j++;

            int currLen=j-i+1;
            cout<<currLen<<' ';
            // Case 1

            // We can add one for sure
            maxLen=max(maxLen,min(currLen+1,n)); // why this min(currLen,n) lets say we had {1,2,3} ( it will increase the len to 4)

            // Case 2
            // Let's merge

            // nums[i-1] <= x <= nums[i+1]
            // nums[i-2] <= x <= nums[i]


            bool op1=i-1>=0 && i+1<n ? nums[i-1] <= nums[i+1] : false;
            bool op2=i-2>=0 ? nums[i-2] <=nums[i] : false;

            if(op1 || op2){
                // we can merge
                maxLen=max(maxLen,currLen+prevLen);
            }

            prevLen=currLen;
            i=j+1;
        }

        return maxLen;
        
    }
};