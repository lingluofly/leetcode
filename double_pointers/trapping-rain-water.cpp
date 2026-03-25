#include "../includes.h"
//https://leetcode.cn/problems/trapping-rain-water/
class Solution {
public:
    int trap(vector<int>& height) {
        int n = height.size();
        if (n == 0) return 0;
        
        int left = 0;              // 左指针
        int right = n - 1;         // 右指针
        int left_max = 0;          // 左侧扫描过的最大高度
        int right_max = 0;         // 右侧扫描过的最大高度
        int ans = 0;               // 总积水量
        
        while (left < right) {
            if (height[left] < height[right]) {
                // 左侧高度较小，处理左侧
                if (height[left] >= left_max) {
                    // 当前高度大于等于左侧最大值，更新左侧最大值，无法积水
                    left_max = height[left];
                } else {
                    // 当前高度小于左侧最大值，可以积水
                    ans += left_max - height[left];
                }
                left++;  // 左指针右移
            } else {
                // 右侧高度较小或相等，处理右侧
                if (height[right] >= right_max) {
                    // 当前高度大于等于右侧最大值，更新右侧最大值
                    right_max = height[right];
                } else {
                    // 当前高度小于右侧最大值，可以积水
                    ans += right_max - height[right];
                }
                right--;  // 右指针左移
            }
        }
        return ans;
    }
};

int main() {
    vector<int> height = {0,1,0,2,1,0,1,3,2,1,2,1};
    cout << Solution().trap(height) << endl;
    return 0;
}