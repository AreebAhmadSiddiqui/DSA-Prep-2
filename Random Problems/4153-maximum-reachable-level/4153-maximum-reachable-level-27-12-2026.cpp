class Solution {
public:
    int maxLevel(int x, int fastRate, int slowRate, int t) {
        int currLvl=x;

        while(true){
            if(currLvl<70 && t-fastRate>=0){
                currLvl+=1;
                t=t-fastRate;
            }
            else if(currLvl>=70 && t-slowRate>=0){
                currLvl+=1;
                t=t-slowRate;
            }
            else{
                break;
            }
        }
        return min(100,currLvl);
    }
};