// Problem: 88. Merge Sorted Array (LeetCode - forward merge)
// Edge case: Copy remaining elements from whichever array is left; assign nums1 = res
// Time: O(m + n) | Space: O(m + n)
    void merge(vector<int>& nums1, int m, vector<int>& nums2, int n) {
        vector<int> res(m + n);
        int i = 0; // nums1
        int j = 0; // nums2
        int k = 0; // res

        while (i <= m - 1 && j <= n - 1) {
            if (nums1[i] < nums2[j]) {
                res[k] = nums1[i];
                i++;
            } else {
                res[k] = nums2[j];
                j++;
            }
            k++;
        }

        // remaining elements
        while (j <= n - 1) {
            res[k] = nums2[j];
            k++;
            j++;
        }
        while (i <= m - 1) {
            res[k] = nums1[i];
            k++;
            i++;
        }

        nums1 = res; 
    }
