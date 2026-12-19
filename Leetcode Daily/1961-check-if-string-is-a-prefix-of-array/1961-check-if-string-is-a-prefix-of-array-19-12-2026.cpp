class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {
        int i=0;
        int j=0;

        int n=s.size();
        int m=words.size();
        while(i<n && j<m){
            string word=words[j];

            for(int k=0;k<word.size();k++){
                if(word[k]!=s[i]) return false;
                i++;
            }

            j++;
        }

        return i==n;
    }
};