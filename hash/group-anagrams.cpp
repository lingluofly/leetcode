#include "../includes.h"
//https://leetcode.cn/problems/group-anagrams/
class Solution {
public:
    vector<vector<string>> groupAnagrams(vector<string>& strs) {
        unordered_map<string, vector<string>> mp;
        //key为排序后字符串 value为字符串换序组合
        for (string& str: strs) {
            string key = str;          // 复制原字符串
            sort(key.begin(), key.end()); // 排序得到标准化键
            mp[key].emplace_back(str);   // 将原字符串加入对应分组
        }
        vector<vector<string>> ans;
        for (auto it = mp.begin(); it != mp.end(); ++it) {
            ans.emplace_back(it->second);
        }
        return ans;
    }
};

int main() {
    Solution s;
    vector<string> strs = {"eat", "tea", "tan", "ate", "nat", "bat"};
    vector<vector<string>> ans = s.groupAnagrams(strs);
    for (auto& v: ans) {
        for (auto& str: v) {
            cout << str << " ";
        }
        cout << endl;
    }
}