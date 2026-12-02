
class Solution {
public:
    vector<int> parent, sz;

    int find(int x) {
        if (parent[x] != x)
            parent[x] = find(parent[x]);
        return parent[x];
    }

    void unite(int a, int b) {
        a = find(a);
        b = find(b);

        if (a == b) return;

        if (sz[a] < sz[b])
            swap(a, b);

        parent[b] = a;
        sz[a] += sz[b];
    }

    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();

        parent.resize(n);
        sz.assign(n, 1);

        for (int i = 0; i < n; i++)
            parent[i] = i;

        // Build connected components
        for (auto &p : pairs)
            unite(p[0], p[1]);

        unordered_map<int, vector<char>> groups;

        // Group characters by component
        for (int i = 0; i < n; i++)
            groups[find(i)].push_back(s[i]);

        // Sort in descending order
        for (auto &g : groups)
            sort(g.second.begin(), g.second.end(), greater<char>());

        // Rebuild from LEFT to RIGHT
        for (int i = 0; i < n; i++) {
            int root = find(i);

            s[i] = groups[root].back();
            groups[root].pop_back();
        }

        return s;
    }
};


