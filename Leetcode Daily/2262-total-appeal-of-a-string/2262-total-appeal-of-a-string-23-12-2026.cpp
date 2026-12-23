class Solution {
public:
    long long appealSum(string s) {
        
        // so in this we want to see for how many substrings a char at i be part of 

        // example

        // abcb

        // a    -> 1
        // ab   -> 2
        // abc  -> 3
        // abcb -> 3
        // b    -> 1
        // bc   -> 2
        // bcb  -> 2
        // c    -> 1
        // cb   -> 1
        // b    -> 1

        // for every character we need to the left how many characters can I include in a substring and similary to the right

        // but one catch

        // take last b as an example

        // right mein to ni hai kuch to left wale hi lene padenge

        // abcb -> lekin to already gin chuke hoge for the first b
        // bcb -> ye bhi
        // cb
        // b

        // so we want left mein kitne character ke last[i] se pehle
        // right mein kitne character hai till the end ( because second b pe pehli baar ae hai na to end tak sare characters le lo)

        // multiply these two

        int n=s.size();
        vector<int> last(26,-1);

        long long ans=0;
        for(int i=0;i<n;i++){
            char ch=s[i];

            ans+=1ll*(i-last[ch-'a'])*(n-i);

            last[ch-'a']=i;
        }

        return ans;
    }
};