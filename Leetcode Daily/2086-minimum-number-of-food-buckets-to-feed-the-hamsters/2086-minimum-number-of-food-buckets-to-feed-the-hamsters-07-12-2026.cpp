class Solution {
public:
    int minimumBuckets(string hamsters) {
        // its always the better option to keep the food to right of a hamseter considering a poosibilty of another hamster just right of the food
        // H.H

        int food=0;
        int n=hamsters.size();
        int i=0;
        while(i<n){
            char ch=hamsters[i];
            if(ch=='.'){ // continue
                i++;
            }else{
                // see if there is space at the right
                if(hamsters[i+1]=='.'){
                    food++;
                    i+=3;
                }else if(i>0 && hamsters[i-1]=='.'){
                    food++;
                    i++;
                }else{
                    return -1;
                }
            }
        }
        return food;
    }
};