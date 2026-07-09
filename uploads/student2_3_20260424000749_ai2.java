import java.util.*;

class Solution {
    public int minCost(int[] nums1, int[] nums2) {
        int n = nums1.length;

        HashMap<Integer, Integer> freq = new HashMap<>();

        // Count total frequencies
        for (int x : nums1) {
            freq.put(x, freq.getOrDefault(x, 0) + 1);
        }

        for (int x : nums2) {
            freq.put(x, freq.getOrDefault(x, 0) + 1);
        }

        // Check if every frequency is even
        for (int count : freq.values()) {
            if (count % 2 != 0) {
                return -1;
            }
        }

        // Count mismatches
        int mismatch = 0;

        for (int i = 0; i < n; i++) {
            if (nums1[i] != nums2[i]) {
                mismatch++;
            }
        }

        // Each swap fixes 2 mismatches
        return mismatch / 2;
    }
}