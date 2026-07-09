class Solution {
public:
    int lengthOfLastWord(string s) {
        int n = s.size();
        int len = 0;

        // Step 1: Skip trailing spaces
        int i = n - 1;
        while (i >= 0 && s[i] == ' ') {
            i--;
        }

        // Step 2: Count characters of last word
        while (i >= 0 && s[i] != ' ') {
            len++;
            i--;
        }

        return len;
    }
};