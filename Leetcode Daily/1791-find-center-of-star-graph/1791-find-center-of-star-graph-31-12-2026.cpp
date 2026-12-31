class Solution {
public:
    int findCenter(vector<vector<int>>& edges) {

        // one node will be common throughout

        int commonNode=-1;
        if(edges[0][0] == edges[1][0] || edges[0][0]== edges[1][1]){
            commonNode=edges[0][0];
        }else{
            commonNode=edges[0][1];
        }

        return commonNode;
    }
};