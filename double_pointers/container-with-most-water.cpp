#include "../includes.h"
//https://leetcode.cn/problems/container-with-most-water/
class Solution {
public:
    int maxArea(vector<int>& height) {
        int left = 0, right = height.size() - 1,
            maxV = coculationForV(left, right, height);
        while (left + 1 < right) {
            maxV = max(maxV, coculationForV(left + 1, right, height) <
                                     coculationForV(left, right - 1, height)
                                 ? coculationForV(left, right - 1, height)
                                 : coculationForV(left + 1, right, height));
            if (height[left] > height[right])
                right--;
            else
                left++;
        }
        return maxV;
    }
    int coculationForV(int l, int r, vector<int>& h) {
        return (r - l) * min(h[r], h[l]);
    }
};

int main() {
    vector<int> height = {1, 8, 6, 2, 5, 4, 8, 3, 7};
    cout << Solution().maxArea(height) << endl;
    return 0;
}