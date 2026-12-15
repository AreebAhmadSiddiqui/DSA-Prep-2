class Solution {
public:
    void bfs(int i,int j,vector<vector<int>> &land,vector<vector<int>> &vis,vector<vector<int>> &ans){

        queue<pair<int,int>> q;
        q.push({i,j});
        vis[i][j]=1;

        int dx[2]={0,1};
        int dy[2]={1,0};

        int r1=INT_MAX,c1=INT_MAX;
        int r2=INT_MIN,c2=INT_MIN;

        while(!q.empty()){
            auto cood=q.front();
            q.pop();

            int row=cood.first;
            int col=cood.second;

            r1=min(r1,row);
            c1=min(c1,col);
            r2=max(r2,row);
            c2=max(c2,col);

            for(int i=0;i<2;i++){
                int newRow=row+dx[i];
                int newCol=col+dy[i];

                if(newRow<land.size() && newCol<land[0].size() && !vis[newRow][newCol] && land[newRow][newCol]==1){
                    q.push({newRow,newCol});
                    vis[newRow][newCol]=1;
                }
            }
        }

        ans.push_back({r1,c1,r2,c2});
    }
    vector<vector<int>> findFarmland(vector<vector<int>>& land) {

        vector<vector<int>> ans;

        
        int n=land.size();
        int m=land[0].size();

        vector<vector<int>> vis(n,vector<int> (m,0));

        for(int i=0;i<n;i++){
            for(int j=0;j<m;j++){
                if(land[i][j]==1 && !vis[i][j]){
                    bfs(i,j,land,vis,ans);
                }
            }
        }

        return ans;
    }
};