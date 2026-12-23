// Problem: 189. Rotate Array (LeetCode)
// Edge case: k = k % n (handles k >= n)
// Time: O(n) | Space: O(1)

class Solution {
public:
    void reversePart(int i, int j, vector<int>& nums) {
        while (i < j) {
            swap(nums[i], nums[j]);
            i++;
            j--;
        }
    }

    void rotate(vector<int>& nums, int k) {
        int n = nums.size();
        k = k % n;
        if (k == 0) return;

        reversePart(0, n - k - 1, nums);
        reversePart(n - k, n - 1, nums);
        reversePart(0, n - 1, nums);
    }
};
