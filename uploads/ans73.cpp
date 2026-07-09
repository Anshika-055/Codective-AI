class Solution {
public:
    bool isInterleave(string s1, string s2, string s3) {
        int n = s1.size(), m = s2.size();
        if (n + m != s3.size()) return false;

        queue<pair<int,int>> q;
        set<pair<int,int>> vis;

        q.push({0,0});

        while (!q.empty()) {
            auto [i, j] = q.front();
            q.pop();

            if (vis.count({i,j})) continue;
            vis.insert({i,j});

            if (i == n && j == m) return true;

            if (i < n && s1[i] == s3[i + j])
                q.push({i + 1, j});

            if (j < m && s2[j] == s3[i + j])
                q.push({i, j + 1});
        }

        return false;
    }
};