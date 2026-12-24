class Solution {
public:
    int bulbSwitch(int n) {
        // take n=20 as an example and see what happens
        // so odd number of toggle will leave it open
        // even number of toggle will leabe it close
        // so when you run through n-20 example
        // you will see only perfect square numbers will be left open

        // take bulb 24

        // 1*24  after 1st round on
        // 2*12  after 2nd round off
        // 3*8   after 3nd round on
        // 4*6   after 4th round off

        // 6*4   after 6th round off
        // 8*3   after 8th round off
        // 12*2  after 12th round off
        // 24*1  after 24h round off

        // take 16 example

        // 1*16  after 1st round on
        // 2*8   after 2nd round off
        // 4*4   after 4th round on
        // 8*2   after 8th round off
        // 16*1  after 16th round on


        return sqrt(n);
    }
};