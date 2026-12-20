class Solution {
public:
    void nseToLeft(vector<int> &nums,vector<int> &left){
        int n=nums.size();

        stack<int> st;

        for(int i=0;i<n;i++){
            while(!st.empty() && nums[i]<=nums[st.top()]){
                st.pop();
            }
            if(!st.empty()) left[i]=st.top();

            st.push(i);
        }
    }
    void nseToRight(vector<int> &nums,vector<int> &right){
        int n=nums.size();

        stack<int> st;

        for(int i=n-1;i>=0;i--){
            while(!st.empty() && nums[i]<nums[st.top()]){
                st.pop();
            }
            if(!st.empty()) right[i]=st.top();

            st.push(i);
        }
    }
    int sumSubarrayMins(vector<int>& nums) {
        
        // so this is a classic stack problem

        // take example

        // [3,1,2,4]

        // Now lets frame all subarrays
    // Subaray Elements    Min
    //     3           ->  3    
    //     3 1         ->  1
    //     3 1 2       ->  1
    //     3 1 2 4     ->  1
    //     1           ->  1
    //     1 2         ->  1
    //     1 2 4       ->  1
    //     2           ->  2
    //     2 4         ->  2
    //     4           ->  4

        // if we see closely for how many subarrays 1 is the min???  6
        // when will 1 be the minimum of any subarray ( if that subarray doesn't have anyone smaller than 1 right?? yes)

        // so doesn't it ring a bell?? ( nse??? YESSSSSS)

        // [3,1,2,4]

        // for left we have [3,1] ( all subarrays including 1 will be having 1 as min)
        // for right till [1,2,4] (all subarrays including 1 will be having 1 as min)

        // count would be 3*2 => 6 ( it means 6 subarrays will have 1 as min see above)

        // no of elements > = nums[i] to its left => A
        // no of elements > = nums[i] to its right => B

        // A*B would be the answer

        int n=nums.size();

        vector<int> left(n,-1),right(n,n);

        nseToLeft(nums,left);
        nseToRight(nums,right);


        long long sum = 0;
        const int mod = 1e9 + 7;

        for (int i = 0; i < n; i++) {
            long long cntLeft = i - left[i];
            long long cntRight = right[i] - i;
            long long contrib = (cntLeft * cntRight) % mod;
            contrib = (contrib * (nums[i] % mod)) % mod;
            sum = (sum + contrib) % mod;
        }

        return sum;
    }
};