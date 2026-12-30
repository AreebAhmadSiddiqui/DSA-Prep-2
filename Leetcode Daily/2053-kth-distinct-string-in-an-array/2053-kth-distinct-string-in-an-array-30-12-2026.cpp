class Solution {
public:
    string kthDistinct(vector<string>& arr, int k) {
        unordered_map<string,int> mp;
        
        for(auto &it:arr){
            mp[it]++;
        }

        string ans="";
        for(int i=0;i<arr.size();i++){

            if(mp[arr[i]]==1) k--;
            
            if(k==0){
                ans=arr[i];
                break;
            }
        }

        return ans;
    }
};