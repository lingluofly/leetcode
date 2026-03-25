#include "../includes.h"
//https://leetcode.cn/problems/find-all-anagrams-in-a-string/
class Solution1 {//第一次写的，超时了
public:
    vector<int> findAnagrams(string s, string p) {
        vector<int> result;
        int p_len = p.size();
        int s_len = s.size();
        
        if (s_len < p_len) return result;
        
        // 用 multiset 代替 set，可以处理重复字符
        for (int position = 0; position <= s_len - p_len; position++) {
            // 1. 创建当前窗口的 multiset
            multiset<char> window;
            for (int i = 0; i < p_len; i++) {
                window.insert(s[position + i]);
            }
            
            // 2. 从窗口中删除 p 的所有字符
            bool isAnagram = true;
            for (int i = 0; i < p_len; i++) {
                auto it = window.find(p[i]);
                if (it != window.end()) {
                    window.erase(it);  // 删除一个实例
                } else {
                    isAnagram = false;  // 找不到匹配字符
                    break;
                }
            }
            
            // 3. 如果窗口为空，说明完全匹配
            if (isAnagram && window.empty()) {
                result.push_back(position);
            }
        }
        return result;
    }
};

class Solution2 {//ai优化后：
public:
    vector<int> findAnagrams(string s, string p) {
        vector<int> result;
        int p_len = p.size();
        int s_len = s.size();
        
        if (s_len < p_len) return result;
        
        // 用数组记录需要匹配的字符频次（更高效）
        for (int position = 0; position <= s_len - p_len; position++) {
            // 1. 创建频次表（相当于你的窗口集合）
            vector<int> need(26, 0);
            for (char ch : p) {
                need[ch - 'a']++;
            }
            
            // 2. 用窗口中的字符去匹配
            bool match = true;
            for (int i = 0; i < p_len; i++) {
                char ch = s[position + i];
                if (need[ch - 'a'] > 0) {
                    need[ch - 'a']--;  // 找到了，减少需求
                } else {
                    match = false;  // 有多余字符或字符不匹配
                    break;
                }
            }
            
            // 3. 如果所有需求都满足（need 全部为 0）
            if (match) {
                // 检查是否所有 need 都为 0
                bool allZero = true;
                for (int count : need) {
                    if (count != 0) {
                        allZero = false;
                        break;
                    }
                }
                if (allZero) {
                    result.push_back(position);
                }
            }
        }
        return result;
    }
};

class Solution {//官方解
public:
    vector<int> findAnagrams(string s, string p) {
        int sLen = s.size(), pLen = p.size();

        if (sLen < pLen) {
            return vector<int>();
        }

        vector<int> ans;
        vector<int> sCount(26);
        vector<int> pCount(26);
        for (int i = 0; i < pLen; ++i) {
            ++sCount[s[i] - 'a'];
            ++pCount[p[i] - 'a'];
        }

        if (sCount == pCount) {
            ans.emplace_back(0);
        }

        for (int i = 0; i < sLen - pLen; ++i) {
            --sCount[s[i] - 'a'];
            ++sCount[s[i + pLen] - 'a'];

            if (sCount == pCount) {
                ans.emplace_back(i + 1);
            }
        }

        return ans;
    }
};

int main() {
    string s = "cbaebabacd";
    string p = "abc";
    vector<int> result = Solution().findAnagrams(s, p);
    for (int i : result) {
        cout << i << " ";
    }
    cout << endl;
    return 0;
}