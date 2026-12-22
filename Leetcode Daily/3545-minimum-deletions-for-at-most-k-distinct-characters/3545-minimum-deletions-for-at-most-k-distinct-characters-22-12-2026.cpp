class Solution {
public:
    int minDeletion(string s, int k) {
        
        vector<int> freqMap(26,0);

        for(int i=0;i<s.size();i++){
            char ch=s[i];
            freqMap[ch-'a']++;
        }

        int cntDistEle=0;
        
        for(auto &it:freqMap) cntDistEle+=it!=0;

        // remove from smaller freq till distinct elements are <=k
        if(cntDistEle<=k) return 0;

        sort(freqMap.begin(),freqMap.end());

        int i=0;
        int removalsNeeded=0;
        while(cntDistEle>k && i<26){
           if(freqMap[i]!=0){ // skip zeros ( or char which are not there in the word)
            removalsNeeded+=freqMap[i];
            cntDistEle--;
           }
           i++;
        }

        return removalsNeeded;
    }
};