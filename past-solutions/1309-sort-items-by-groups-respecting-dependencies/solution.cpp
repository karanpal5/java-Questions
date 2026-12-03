
class Solution {
public:
    vector<int> sortItems(int n, int m, vector<int>& group,
                          vector<vector<int>>& beforeItems) {

        // Assign a unique group to every ungrouped item
        for (int i = 0; i < n; i++) {
            if (group[i] == -1) {
                group[i] = m++;
            }
        }

        int totalGroups = m;

        // Graphs and indegrees
        vector<vector<int>> itemGraph(n);
        vector<int> itemIndegree(n, 0);

        vector<vector<int>> groupGraph(totalGroups);
        vector<int> groupIndegree(totalGroups, 0);

        for (int i = 0; i < n; i++) {
            for (int prev : beforeItems[i]) {

                // Item dependency
                itemGraph[prev].push_back(i);
                itemIndegree[i]++;

                // Group dependency (only between different groups)
                if (group[prev] != group[i]) {
                    groupGraph[group[prev]].push_back(group[i]);
                    groupIndegree[group[i]]++;
                }
            }
        }

        // Topological sort function
        auto topoSort = [](vector<vector<int>>& graph,
                           vector<int>& indegree) {

            vector<int> result;
            queue<int> q;

            for (int i = 0; i < indegree.size(); i++) {
                if (indegree[i] == 0) {
                    q.push(i);
                }
            }

            while (!q.empty()) {
                int node = q.front();
                q.pop();

                result.push_back(node);

                for (int next : graph[node]) {
                    indegree[next]--;

                    if (indegree[next] == 0) {
                        q.push(next);
                    }
                }
            }

            if (result.size() != graph.size()) {
                return vector<int>();
            }

            return result;
        };

        // Sort groups
        vector<int> sortedGroups =
            topoSort(groupGraph, groupIndegree);

        if (sortedGroups.empty()) {
            return {};
        }

        // Sort all items
        vector<int> sortedItems =
            topoSort(itemGraph, itemIndegree);

        if (sortedItems.size() != n) {
            return {};
        }

        // Group items according to topological order
        vector<vector<int>> groupItems(totalGroups);

        for (int item : sortedItems) {
            groupItems[group[item]].push_back(item);
        }

        // Build final answer using group order
        vector<int> ans;

        for (int g : sortedGroups) {
            for (int item : groupItems[g]) {
                ans.push_back(item);
            }
        }

        return ans;
    }
};


