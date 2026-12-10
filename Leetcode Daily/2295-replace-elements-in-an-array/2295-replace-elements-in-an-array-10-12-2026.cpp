class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        unordered_map<int,int> mp;

        for(int i=0;i<nums.size();i++){
            mp[nums[i]]=i;
        }

        for(auto &op: operations){
            int prevNum=op[0];
            int nextNum=op[1];

            int idx=mp[prevNum];
            mp.erase(prevNum);

            mp[nextNum]=idx;
        }

        vector<int> ans(nums.size(),0);

        for(auto &it:mp){
            int val=it.first;
            int idx=it.second;

            ans[idx]=val;
        }

        return ans;
    }
};