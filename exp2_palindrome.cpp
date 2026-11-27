#include <iostream>
#include <string>
#include <vector>
#include <cctype>
#include <iomanip>

using namespace std;

/**
 * 预处理函数：过滤非字母数字字符，并将所有英文字母统一转为小写
 * 时间复杂度：O(n)，空间复杂度：O(n)
 */
string preprocess(const string &raw) {
    string clean;
    clean.reserve(raw.size());
    for (size_t i = 0; i < raw.size(); ++i) {
        unsigned char ch = static_cast<unsigned char>(raw[i]);
        if (isalnum(ch)) {
            clean.push_back(static_cast<char>(tolower(ch)));
        }
    }
    return clean;
}

/**
 * 算法1：递归判定回文字符串（实验要求核心算法）
 * 思路：比较首尾字符 str[left] 与 str[right]，若相等则递归判断子串 str[left+1 .. right-1]
 * 递归边界：left >= right 时返回 true
 * 时间复杂度：O(n)，空间复杂度：O(n)（递归调用栈深度最多为 floor(n/2) + 1）
 */
bool isPalindromeRecursive(const string &s, int left, int right, int &comparisons) {
    if (left >= right) {
        return true;
    }
    comparisons++;
    if (s[left] != s[right]) {
        return false;
    }
    return isPalindromeRecursive(s, left + 1, right - 1, comparisons);
}

/**
 * 算法2：双指针迭代判定（原地跳过非字母数字字符，空间复杂度 O(1)）
 * 用于与递归算法进行空间复杂性对比
 */
bool isPalindromeIterative(const string &raw, int &comparisons) {
    comparisons = 0;
    int left = 0;
    int right = static_cast<int>(raw.size()) - 1;
    while (left < right) {
        while (left < right && !isalnum(static_cast<unsigned char>(raw[left]))) {
            left++;
        }
        while (left < right && !isalnum(static_cast<unsigned char>(raw[right]))) {
            right--;
        }
        if (left < right) {
            comparisons++;
            if (tolower(static_cast<unsigned char>(raw[left])) !=
                tolower(static_cast<unsigned char>(raw[right]))) {
                return false;
            }
            left++;
            right--;
        }
    }
    return true;
}

int main() {
    cout << "========================================================================" << endl;
    cout << "             实验2：回文字符串判定（递归算法与双指针迭代对比）" << endl;
    cout << "========================================================================" << endl;

    vector<pair<string, string>> test_cases = {
        {"A man, a plan, a canal: Panama", "经典英文名句（含空格标点与大小写）"},
        {"race a car", "非回文英文短语"},
        {"Madam, I'm Adam.", "含单引号与句点的回文"},
        {"12321", "奇数长度数字回文"},
        {"123321", "偶数长度数字回文"},
        {"12345", "非回文数字串"},
        {"a", "单字符边界"},
        {"", "空字符串边界"},
        {"   !!!,,,   ", "全非字母数字字符边界"},
        {"0P", "数字与字母混合非回文"},
        {"No 'x' in Nixon", "忽略大小写与标点回文"},
        {"Able was I ere I saw Elba", "长对称英文回文"}
    };

    cout << left << setw(34) << "Input String"
         << setw(8) << "Rec" << setw(10) << "CmpCnt"
         << setw(8) << "Itr" << "说明" << endl;
    cout << string(92, '-') << endl;

    for (size_t i = 0; i < test_cases.size(); ++i) {
        const string &raw = test_cases[i].first;
        const string &desc = test_cases[i].second;

        string clean = preprocess(raw);
        int cmp_rec = 0, cmp_itr = 0;
        bool ans_rec = isPalindromeRecursive(clean, 0, static_cast<int>(clean.size()) - 1, cmp_rec);
        bool ans_itr = isPalindromeIterative(raw, cmp_itr);

        string disp = "\"" + raw + "\"";
        cout << left << setw(34) << disp
             << setw(8) << (ans_rec ? "YES" : "NO")
             << setw(10) << cmp_rec
             << setw(8) << (ans_itr ? "YES" : "NO")
             << desc << (ans_rec == ans_itr ? " [PASS]" : " [FAIL]") << endl;
    }

    cout << "========================================================================" << endl;
    cout << "提示：本程序亦可改为 while(getline(cin, line)) 交互模式读取多行标准输入。" << endl;
    return 0;
}
