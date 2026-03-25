#include "../includes.h"
//https://leetcode.cn/problems/two-sum/
class Solution {
public:
    std::vector<int> twoSum(std::vector<int>& nums, int target) {
        unordered_map<int, int> hashtable;
        for (int i = 0; i < nums.size(); ++i) {
            auto it = hashtable.find(target - nums[i]);//先查找避免索引重复
            if (it != hashtable.end()) {
                return {it->second, i};
            }
            hashtable[nums[i]] = i;//不存在索引则加入哈希表
        }
        return {};
    }
};

int main() {
    std::vector<int> nums = {2, 7, 11, 15};
    int target = 9;
    std::vector<int> res = Solution().twoSum(nums, target);
    for (auto i : res) {
        cout << i << " ";
    }
    cout << endl;
    return 0;
}