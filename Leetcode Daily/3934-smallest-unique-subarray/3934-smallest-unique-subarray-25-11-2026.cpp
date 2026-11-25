class Solution {
public:
    using ll = long long;

    const ll MOD = 1e9 + 7;

    bool uniqueSubarr(int size, vector<int> &nums, ll hash, int n) {
        unordered_map<ll,int> mp; // {hashedVal, cnt}

        ll power = 1;

        // Calculate hash^(size-1) % MOD
        for(int i = 1; i < size; i++) {
            power = (power * hash) % MOD;
        }

        ll sum = 0;

        for(int i = 0; i < size; i++) {
            sum = (sum * hash + nums[i]) % MOD;
        }

        mp[sum]++;

        for(int i = size; i < n; i++) {

            // Remove the first element
            sum = (sum - (nums[i-size] * power) % MOD + MOD) % MOD;

            // Add the new element
            sum = (sum * hash + nums[i]) % MOD;

            mp[sum]++;
        }

        for(auto &it : mp) {
            if(it.second == 1) return true;
        }

        return false;
    }
    int smallestUniqueSubarray(vector<int>& nums) {
        // Help hi liya tha maine lekin samjh mein a gya tha
        // so basically ham kar kya rahe hai ki hame minimum size ka chahiye subarray jo ki unique ho to brute kya hoga

        // for(every size 1 -> n) {
        //     get all generate all subarray
        //     store them in a map 
        //     if uniqu return that size
        // }

        // But this is clearly more than O(n2)

        // So notice one thing

        // size is sorted so cna we apply bs??
        // can we discard certain search space??? Yes we can
//         A window that appears once still appears once after it grows: a second copy of the longer window would contain a second copy of the shorter one. So the lengths answer "no, …, no, yes, …, yes", and the first "yes" can be binary searched.

// length    1  2  3  4  5  6  7  8
// unique?   ✗  ✗  ✓  ✓  ✓  ✓  ✓  ✓

// Agar tumne ek size ki window ko mana ki wo sirf ek baar ayi hai to usmein kuch bhi jodo wo fir bhi ek hi baar aegi
// agar tumne mana

// Consider:
// nums = [5, 1, 2, 3, 4, 1, 2, 3, 7]


// Suppose we pick the subarray:
// [2, 3, 4]


// Assume it occurs exactly once in the entire array.

// Now, let's extend it to the right by one element:
// [2, 3, 4, 1]


// Can this new subarray occur somewhere else?

// Let's assume it does.

// For example:
// Original occurrence:  [2, 3, 4, 1]
// Another occurrence:   [2, 3, 4, 1]


// Notice something interesting.

// If [2, 3, 4, 1] occurs twice, then its first three elements [2, 3, 4] must also occur twice!

// But we already assumed [2, 3, 4] occurs exactly once.

// That's a contradiction.

// Therefore, [2, 3, 4, 1] must also be unique.


// So this helps us to get to the BS solution
// Ab baaki bacha uniqueness in subarray nikalna, ye to pattern matching hai with rolling hash you just have to check if the hash of any subarray repeats if it does then this size is not possible

// Lekin hash kya lein???

// 10??

// Ex -> [1,2,3]  and [12,3]  inka rolling hash nikalo to 123 aega are they same subarray?? niii

// So take something big for hash or you can take the max value in the array ( max + 1 for safety)


        int n=nums.size();
        int maxi=INT_MIN;
        for(auto &it:nums) maxi=max(maxi,it);

        int low=1;
        int high=n;
        int ans=-1;
        while(low<=high){
            int mid=low+(high-low)/2;
            if(uniqueSubarr(mid,nums,maxi,n)){
                ans=mid;
                high=mid-1; // get smaller ones
            }else{
                low=mid+1;
            }
        }

        return ans;
    }
};