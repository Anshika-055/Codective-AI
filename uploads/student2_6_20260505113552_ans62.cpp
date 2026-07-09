#include <bits/stdc++.h>
using namespace std;

class Solution {
private:
    // Trie Node structure
    struct TrieNode {
        TrieNode* children[26];
        string word;  // stores complete word at end node

        TrieNode() {
            for (int i = 0; i < 26; i++) {
                children[i] = NULL;
            }
            word = "";
        }
    };

    TrieNode* root;

    // Directions: up, down, left, right
    vector<pair<int,int>> directions = {
        {-1, 0}, {1, 0}, {0, -1}, {0, 1}
    };

    // Build Trie from word list
    void insertWord(string &word) {
        TrieNode* node = root;
        for (char c : word) {
            int idx = c - 'a';
            if (node->children[idx] == NULL) {
                node->children[idx] = new TrieNode();
            }
            node = node->children[idx];
        }
        node->word = word; // mark end of word
    }

    // DFS search
    void dfs(vector<vector<char>>& board, int i, int j, TrieNode* node, vector<string>& result) {
        char c = board[i][j];

        // If no matching child in Trie → stop
        if (c == '#' || node->children[c - 'a'] == NULL) {
            return;
        }

        node = node->children[c - 'a'];

        // Found a word
        if (node->word != "") {
            result.push_back(node->word);
            node->word = ""; // avoid duplicates
        }

        // Mark visited
        board[i][j] = '#';

        // Explore all 4 directions
        for (auto &dir : directions) {
            int ni = i + dir.first;
            int nj = j + dir.second;

            if (ni >= 0 && nj >= 0 && ni < board.size() && nj < board[0].size()) {
                dfs(board, ni, nj, node, result);
            }
        }

        // Restore original character
        board[i][j] = c;
    }

public:
    vector<string> findWords(vector<vector<char>>& board, vector<string>& words) {
        root = new TrieNode();

        // Step 1: Build Trie
        for (string &word : words) {
            insertWord(word);
        }

        vector<string> result;

        int rows = board.size();
        int cols = board[0].size();

        // Step 2: Traverse board
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                dfs(board, i, j, root, result);
            }
        }

        return result;
    }
};