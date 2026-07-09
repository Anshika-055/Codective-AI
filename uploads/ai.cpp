class Solution {
public:
    int minK(vector<int>& nums) {
        int lo = 1, hi = *max_element(nums.begin(), nums.end());
        int ans = hi;

        while (lo <= hi) {
            int k = lo + (hi - lo) / 2;
            long long ops = 0;

            for (int x : nums) {
                ops += (x + k - 1) / k; // ceil(x / k)
            }

            if (ops <= 1LL * k * k) {
                ans = k;
                hi = k - 1;
            } else {
                lo = k + 1;
            }
        }
        return ans;
    }
};
