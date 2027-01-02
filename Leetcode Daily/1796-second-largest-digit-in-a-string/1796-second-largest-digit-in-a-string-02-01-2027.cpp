class Solution {
public:
    int secondHighest(string s) {
        int maxi=-1;
        int secondMaxi=-1;

        for(auto &ch:s){
            if(ch>='0' && ch<='9'){
                int num= ch -'0';

                if(maxi< num){
                    secondMaxi=maxi;
                    maxi=num;
                }else if(num!=maxi && num > secondMaxi){
                    secondMaxi=num;
                }
            }
        }

        return secondMaxi;
    }
};