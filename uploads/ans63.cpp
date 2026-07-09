#include <bits/stdc++.h>
using namespace std;

class Solution {
private:
    int rows, cols;
    vector<vector<char>> board;
    set<string> wordSet;      // stores full words
    set<string> prefixSet;    // stores all prefixes
    set<string> found;        // to avoid duplicates

    vector<pair<int,int>> directions = {
        {-1,0}, {1,0}, {0,-1}, {0,1}
    };

    void dfs(int i, int j, vector<vector<bool>> &visited, string current) {
        // boundary + visited check
        if (i < 0 || j < 0 || i >= rows || j >= cols || visited[i][j]) {
            return;
        }

        current += board[i][j];

        // ❌ prune if not a valid prefix
        if (prefixSet.find(current) == prefixSet.end()) {
            return;
        }

        // ✅ if it's a valid word
        if (wordSet.find(current) != wordSet.end()) {
            found.insert(current);
        }

        visited[i][j] = true;

        // explore neighbors
        for (auto &dir : directions) {
            dfs(i + dir.first, j + dir.second, visited, current);
        }

        visited[i][j] = false; // backtrack
    }

public:
    vector<string> findWords(vector<vector<char>>& b, vector<string>& words) {
        board = b;
        rows = board.size();
        cols = board[0].size();

        // Step 1: fill word set and prefix set
        for (string &word : words) {
            wordSet.insert(word);
            string prefix = "";
            for (char c : word) {
                prefix += c;
                prefixSet.insert(prefix);
            }
        }

        vector<vector<bool>> visited(rows, vector<bool>(cols, false));

        // Step 2: DFS from each cell
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                dfs(i, j, visited, "");
            }
        }

        // convert result set to vector
        return vector<string>(found.begin(), found.end());
    }
};