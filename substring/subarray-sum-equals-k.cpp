#include "../includes.h"
//https://leetcode.cn/problems/subarray-sum-equals-k/
class Solution1 {//暴力解法,会超时
public:
    int subarraySum(vector<int>& nums, int k) {
        int count=0;
        for(int i=0;i<nums.size();i++){
            int now_sum=0;
            for(int j=i;j<nums.size();j++){
                now_sum+=nums[j];
                if(now_sum==k){
                    count++;
                }
            }
        }
        return count;
    }
};

class Solution {//使用前缀和+哈希表优化
public:
    int subarraySum(vector<int>& nums, int k) {
        unordered_map<int, int> prefixSumCount;
        prefixSumCount[0] = 1;
        int sum = 0, count = 0;
        
        for (int num : nums) {
            sum += num;
            // 查找是否存在前缀和 = sum - k
            if (prefixSumCount.count(sum - k)) {
                count += prefixSumCount[sum - k];
            }
            prefixSumCount[sum]++;
        }
        return count;
    }
};

int main(){
    vector<int> nums={1,1,1};
    int k=2;
    cout<<Solution().subarraySum(nums,k)<<endl;
}
