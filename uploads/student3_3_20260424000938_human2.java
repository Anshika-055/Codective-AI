class Solution {
    public int minCost(int[] nums1, int[] nums2) {
        int n = nums1.length;

        int[] xy = new int[n * 2];
        int i = 0;

        while (i < n) {
            xy[i] = nums1[i];
            xy[i + n] = nums2[i];
            i++;
        }

        int[] a = new int[80005];
        int[] b = new int[80005];

        i = 0;
        while (i < n) {
            a[nums1[i]]++;
            b[nums2[i]]++;
            i++;
        }

        long d = 0;

        i = 1;
        while (i < 80004) {
            int s = a[i] + b[i];
            if ((s & 1) == 1)
                return -1;
            d += Math.abs(a[i] - b[i]);
            i++;
        }

        return (int) (d / 4);

    }
}