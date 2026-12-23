class Solution {
public:
    double findMedianSortedArrays(vector<int>& nums1, vector<int>& nums2) {

        // Always binary search on the smaller array
        if (nums1.size() > nums2.size()) {
            return findMedianSortedArrays(nums2, nums1);
        }

        int m = nums1.size();
        int n = nums2.size();

        int left = 0;
        int right = m;

        while (left <= right) {

            // Partition positions
            int cut1 = left + (right - left) / 2;
            int cut2 = (m + n + 1) / 2 - cut1;

            // Elements immediately around the partitions
            int l1 = (cut1 == 0) ? INT_MIN : nums1[cut1 - 1];
            int r1 = (cut1 == m) ? INT_MAX : nums1[cut1];

            int l2 = (cut2 == 0) ? INT_MIN : nums2[cut2 - 1];
            int r2 = (cut2 == n) ? INT_MAX : nums2[cut2];

            // Check if the partition is correct
            if (l1 <= r2 && l2 <= r1) {

                // Odd total number of elements
                if ((m + n) % 2 == 1) {
                    return max(l1, l2);
                }

                // Even total number of elements
                return (max(l1, l2) + min(r1, r2)) / 2.0;
            }

            // Too many elements from nums1 in the left half
            else if (l1 > r2) {
                right = cut1 - 1;
            }

            // Too few elements from nums1 in the left half
            else {
                left = cut1 + 1;
            }
        }

        return 0.0;
    }
};