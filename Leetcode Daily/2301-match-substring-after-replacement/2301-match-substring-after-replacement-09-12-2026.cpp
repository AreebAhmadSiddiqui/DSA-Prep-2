class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        // since the constraints are very smalle we can simply run a window os sub size
        // and check for each character if it is mathing
        // if it matching good
        // if not then check if mappings can help
        // each character in mapping can be transformed to multiple characters
        // so we want to maintain a list type ds for it
        // also in this approach we visit each index once in a window (so this is also solved Each character in sub cannot be replaced more than once.)
        
        unordered_map<char,unordered_set<char>> mp;

        for(auto &mapping:mappings){
            char u=mapping[0];
            char v=mapping[1];

            // u->v
            mp[u].insert(v);
        }

        int n=s.size();
        int m=sub.size();

        for(int i=0;i+m<=n;i++){

            
            bool isPossible=true;   
            isPossible=true;
            for(int j=0;j<m;j++){
                char ch1=s[i+j];
                char ch2=sub[j];

                // if(ch1==ch2) continue;
                if(ch1!=ch2){
                    // we are checking can we swap the sub from mapping if not that then this window is not our answer we can break
                    if(mp[ch2].find(ch1)==mp[ch2].end()){
                        isPossible=false;
                        break;
                    }
                }
            }

            if(isPossible) return true; // at any time if it is possible return true
        }

        return false;
    }
};