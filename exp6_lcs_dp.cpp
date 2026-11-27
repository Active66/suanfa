#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <iomanip>

using namespace std;

/**
 * 动态规划求最长公共子序列（LCS）长度，并还原一个具体 LCS 序列
 * 状态定义：dp[i][j] 表示 X[0..i-1] 与 Y[0..j-1] 的最长公共子序列长度
 * 状态转移：
 *   若 X[i-1] == Y[j-1]: dp[i][j] = dp[i-1][j-1] + 1
 *   否则:                dp[i][j] = max(dp[i-1][j], dp[i][j-1])
 * 时间复杂度：O(m * n)，空间复杂度：O(m * n)
 */
int lcsDP(const vector<string> &X, const vector<string> &Y, vector<string> &lcs_seq) {
    int m = static_cast<int>(X.size());
    int n = static_cast<int>(Y.size());
    vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));

    for (int i = 1; i <= m; ++i) {
        for (int j = 1; j <= n; ++j) {
            if (X[i - 1] == Y[j - 1]) {
                dp[i][j] = dp[i - 1][j - 1] + 1;
            } else {
                dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
            }
        }
    }

    // 反向回溯构造具体的 LCS 序列
    lcs_seq.clear();
    int i = m, j = n;
    while (i > 0 && j > 0) {
        if (X[i - 1] == Y[j - 1]) {
            lcs_seq.push_back(X[i - 1]);
            i--;
            j--;
        } else if (dp[i - 1][j] >= dp[i][j - 1]) {
            i--;
        } else {
            j--;
        }
    }
    reverse(lcs_seq.begin(), lcs_seq.end());
    return dp[m][n];
}

/**
 * 拓展优化：一维滚动数组求 LCS 长度
 * 时间复杂度：O(m * n)，空间复杂度：O(min(m, n))
 */
int lcsRollingSpace(const vector<string> &X, const vector<string> &Y) {
    const vector<string> &A = (X.size() >= Y.size()) ? X : Y;
    const vector<string> &B = (X.size() >= Y.size()) ? Y : X;
    int m = static_cast<int>(A.size()), n = static_cast<int>(B.size());

    vector<int> dp(n + 1, 0);
    for (int i = 1; i <= m; ++i) {
        int prev_diag = 0;
        for (int j = 1; j <= n; ++j) {
            int temp = dp[j];
            if (A[i - 1] == B[j - 1]) {
                dp[j] = prev_diag + 1;
            } else {
                dp[j] = max(dp[j], dp[j - 1]);
            }
            prev_diag = temp;
        }
    }
    return dp[n];
}

void printSeq(const vector<string> &seq) {
    for (size_t i = 0; i < seq.size(); ++i) {
        if (i) cout << " ";
        cout << seq[i];
    }
}

int main() {
    cout << "========================================================================" << endl;
    cout << "           实验6：最长公共子序列问题（动态规划 DP 与空间优化）" << endl;
    cout << "========================================================================" << endl;

    struct LCSCase {
        vector<string> X, Y;
        int expected;
        string desc;
    };

    vector<LCSCase> cases = {
        {{"A","B","C","B","D","A","B"}, {"B","D","C","A","B","A"}, 4, "实验模板样例1"},
        {{"b","a","a","b","a","b","a","b"}, {"a","b","a","b","b","a","b","b","a"}, 6, "实验模板样例2"},
        {{"1","2","3","4","5"}, {"6","7","8","9"}, 0, "无公共子序列边界"},
        {{"X","Y","Z"}, {"X","Y","Z"}, 3, "两序列完全相同边界"},
        {{"A"}, {"B","C","A","D"}, 1, "单元素序列边界"},
        {{"A","G","G","T","A","B"}, {"G","X","T","X","A","Y","B"}, 4, "DNA碱基序列比对样例"}
    };

    for (size_t i = 0; i < cases.size(); ++i) {
        vector<string> seq;
        int len_dp = lcsDP(cases[i].X, cases[i].Y, seq);
        int len_opt = lcsRollingSpace(cases[i].X, cases[i].Y);
        bool ok = (len_dp == cases[i].expected && len_dp == len_opt);

        cout << "\nCase " << (i + 1) << "  [" << cases[i].desc << "]" << endl;
        cout << "  X = "; printSeq(cases[i].X); cout << endl;
        cout << "  Y = "; printSeq(cases[i].Y); cout << endl;
        cout << "  LCS 长度 = " << len_dp << " (滚动数组验证=" << len_opt << ")"
             << " | 具体 LCS = <"; printSeq(seq); cout << ">"
             << (ok ? " [PASS]" : " [FAIL]") << endl;
    }

    cout << "\n========================================================================" << endl;
    cout << "                          全部 LCS 测试完成！" << endl;
    return 0;
}
