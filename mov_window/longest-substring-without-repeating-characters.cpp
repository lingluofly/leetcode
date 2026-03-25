#include "../includes.h"
//https://leetcode.cn/problems/longest-substring-without-repeating-characters/
class Solution {
public:
    int lengthOfLongestSubstring(string s) {
        if (s.empty()) return 0;
        
        vector<char> window;        // 当前窗口内的字符
        int left = 0;               // 左指针（你原来叫p）
        int max_len = 0;            // 记录历史最大长度（你原来没记录）
        
        for (int right = 0; right < s.size(); right++) {
            char ch = s[right];
            
            // 查找当前字符是否在窗口中（用find）
            auto it = find(window.begin(), window.end(), ch);
            
            if (it == window.end()) {
                // 没找到，加入窗口
                window.push_back(ch);
            } else {
                // 找到了，需要移除重复字符及之前的所有字符
                int pos = it - window.begin();  // 重复字符在窗口中的位置
                // 移除从开头到重复字符（包括重复字符）的所有字符
                window.erase(window.begin(), window.begin() + pos + 1);
                // 加入当前字符
                window.push_back(ch);
                // 更新左指针位置
                left = left + pos + 1;
            }
            // 更新最大长度
            int current_len = window.size();
            if (current_len > max_len) {
                max_len = current_len;
            }
        }
        return max_len;
    }
};

int main() {
    string s = "abcabcbb";
    cout << Solution().lengthOfLongestSubstring(s) << endl;
    return 0;
}