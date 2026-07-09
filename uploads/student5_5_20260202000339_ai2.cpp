class Solution {
public:
    int minK(vector<int>& nums) {

        // Search space for k:
        // Minimum possible k = 1
        // Maximum possible k = max element in nums
        int lo = 1, hi = *max_element(nums.begin(), nums.end());
        int ans = hi;

        // Binary search on k
        while (lo <= hi) {
            int k = lo + (hi - lo) / 2;

            // ops will store nonPositive(nums, k)
            // i.e., total operations needed to make all elements <= 0
            long long ops = 0;

            // For each element x:
            // Minimum operations required = ceil(x / k)
            for (int x : nums) {
                ops += (x + k - 1) / k;   // ceil division
            }

            // Check if condition is satisfied
            // nonPositive(nums, k) <= k^2
            if (ops <= 1LL * k * k) {
                ans = k;        // current k is valid
                hi = k - 1;     // try to find a smaller valid k
            } else {
                lo = k + 1;     // k is too small, increase it
            }
        }

        // Minimum k satisfying the condition
        return ans;
    }
};
