class Solution {
public:
    string resultingString(string s) {
        // stack ka operations hai simple

        string ans="";
        for(int i=0;i<s.size();i++){
            // consecutive and az and za case
            if(!ans.empty() && (abs(s[i]-ans.back())==1 || abs(s[i]-ans.back())==25)){
                ans.pop_back();
            }else{
                ans.push_back(s[i]);
            }
        }

        return ans;
    }
};