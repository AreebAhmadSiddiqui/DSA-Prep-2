class Solution {
public:
    vector<int> topoSort(vector<int> adj[], vector<int>& indegree)  {
	    queue<int> q;

        int n=indegree.size();
	    //1. Fill que, indegree with 0
	    for(int i = 0; i < n; i++) {
	        if(indegree[i] == 0) {
	            q.push(i);
	        }
	    }
	    
	    //2. Simple BFS
	    vector<int> result;
	    while(!q.empty()) {
	        int u = q.front();
	        result.push_back(u);
	        q.pop();
	        
	        for(int &v : adj[u]) {
	            indegree[v]--;
	            
	            if(indegree[v] == 0) {
	                q.push(v);
	            }
	            
	        }
	    }
	    
	    return result.size() == n ? result : vector<int>();
	}
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        // Bhai ye question simple to hai but thori help leni padi mujhe
        // toposort nikalna hai ye to pakka pata hoga
        
        // nikala bhi tha

        // Example 1 ka
        // {5,2,0,7,6,1,3,4};
        // Ye second rule to follow kar rha hai lekin
        // first rule ni jismein wo kah rha tha ki groups ke bande saath hone chahiye ( dekho 6,3,4 saath ni hai )
        // to hame groups ka bhi order maintain karna hoga
        // i.e we have to topoSort groups as well

        // ab group ka graph kaise banega
        // simple hai groups diye to hai 
        // jo bande kisi group mein ni hai unhe ek extra group mein dal do

        // Ab basically we sort the groups via toposrt jisse first rule follow ho jaega
        // doosra we sort the items inside the groups jisse second rule follow 

        // For more info watch code with miks video



        //Step-1 (assign group numbers to all)
        for (int i = 0; i < n; i++) {
            if (group[i] == -1) {
                group[i] = m++; // extra groups assing kar diye
            }
        }
        
        //Step-2 (Make itemGraph and itemIndegree) - For Topological Sorting
        vector<int> adjItemGraph[n];
        vector<int> itemIndegree(n, 0);
        
        
        //Step-3 (Make groupGraph and groupIndegree) - For Topological Sorting
        vector<int> adjGroupGraph[m]; // Yahan m badh gaya hoga
        vector<int> groupIndegree(m, 0);
        
        
        //Step-4 (Fill itemGraph, itemIndegree, groupGraph, groupIndegree)
        
        for (int i = 0; i < n; i++) {
            
            for (int prev : beforeItems[i]) {
                
                adjItemGraph[prev].push_back(i);
                itemIndegree[i]++;
                
                if (group[i] != group[prev]) {
                    int prevItemGroup = group[prev];
                    int currItemGroup = group[i];
                    
                    adjGroupGraph[prevItemGroup].push_back(currItemGroup);
                    groupIndegree[currItemGroup]++;
                }
            }
        }
        
        //Step-5 (Call TopoSort for both Graphs)
        vector<int> itemOrder  = topoSort(adjItemGraph, itemIndegree);
        vector<int> groupOrder = topoSort(adjGroupGraph, groupIndegree);
        
        // cycle thi
        if (itemOrder.empty() || groupOrder.empty()) {
            return vector<int>();
        }
        

        // now sort according to groups

        // you have items order
        // you have groups order

        // for each topoSorted item put them in their respective topoSorted groups


        unordered_map<int, vector<int>> groupToItemsInOrder;
        for (int item : itemOrder) {
            int itemGroup = group[item];
            groupToItemsInOrder[itemGroup].push_back(item);
        }
        
        vector<int> result;
        for (int group : groupOrder) {
            result.insert(result.end(), groupToItemsInOrder[group].begin(), groupToItemsInOrder[group].end());
        }
        
        return result;
    }
};