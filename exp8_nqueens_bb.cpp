#include <iostream>
#include <vector>
#include <queue>
#include <cmath>
#include <iomanip>
#include <chrono>

using namespace std;
using namespace std::chrono;

struct QueenNode {
    int row;          // 当前已放置的行数（即下一待放置行号 0..n-1）
    int colMask;      // 列占用位掩码（排列树剪枝）
    int diag1Mask;    // 主对角线 (row - col + n) 占用位掩码
    int diag2Mask;    // 副对角线 (row + col) 占用位掩码
};

/**
 * 核心算法：分支限界法（FIFO 队列 BFS）求解 n 皇后问题
 * 思路：基于排列树框架，每层为第 row 行选择合法列 col；
 *       使用列掩码与双对角线掩码实现 O(1) 冲突判定与可行性剪枝，
 *       仅将满足约束的活节点入队。
 */
long long nQueensBranchAndBound(int n, long long &expanded_nodes, size_t &max_queue_size) {
    expanded_nodes = 0;
    max_queue_size = 0;
    if (n <= 0) return 0;

    long long solutions = 0;
    queue<QueenNode> q;
    q.push({0, 0, 0, 0});

    while (!q.empty()) {
        if (q.size() > max_queue_size) max_queue_size = q.size();
        QueenNode cur = q.front();
        q.pop();
        expanded_nodes++;

        if (cur.row == n) {
            solutions++;
            continue;
        }

        int r = cur.row;
        for (int c = 0; c < n; ++c) {
            int cBit = 1 << c;
            int d1Bit = 1 << (r - c + n - 1);
            int d2Bit = 1 << (r + c);
            // 可行性剪枝：检查列、主对角线、副对角线是否冲突
            if ((cur.colMask & cBit) || (cur.diag1Mask & d1Bit) || (cur.diag2Mask & d2Bit)) {
                continue;
            }
            q.push({r + 1, cur.colMask | cBit, cur.diag1Mask | d1Bit, cur.diag2Mask | d2Bit});
        }
    }
    return solutions;
}

/**
 * 拓展算法：位运算优化 DFS（用于大 n 如 n=12~14 的高效率求解与内存对比）
 */
void nQueensBitDFS(int row, int n, int cols, int diag1, int diag2, long long &ans) {
    if (row == n) {
        ans++;
        return;
    }
    int avail = ((1 << n) - 1) & ~(cols | diag1 | diag2);
    while (avail) {
        int bit = avail & (-avail); // 提取最低位 1
        avail &= (avail - 1);
        nQueensBitDFS(row + 1, n, cols | bit, (diag1 | bit) << 1, (diag2 | bit) >> 1, ans);
    }
}

int main() {
    cout << "========================================================================" << endl;
    cout << "             实验8：n 皇后问题（分支限界法 BFS 与剪枝分析）" << endl;
    cout << "========================================================================" << endl;

    cout << "\n【测试1】分支限界法求解 n = 1 ~ 10 的解数、扩展节点数、队列峰值与耗时：" << endl;
    cout << left << setw(6) << "n" << setw(10) << "Solutions"
         << setw(14) << "Expanded" << setw(14) << "MaxQueue"
         << setw(14) << "BFS(ms)" << "BitDFS" << endl;
    cout << string(72, '-') << endl;

    for (int n = 1; n <= 10; ++n) {
        long long expanded = 0;
        size_t max_q = 0;
        auto t1 = high_resolution_clock::now();
        long long ans_bb = nQueensBranchAndBound(n, expanded, max_q);
        auto t2 = high_resolution_clock::now();
        double ms = duration<double, milli>(t2 - t1).count();

        long long ans_dfs = 0;
        nQueensBitDFS(0, n, 0, 0, 0, ans_dfs);

        cout << left << setw(6) << n << setw(10) << ans_bb
             << setw(14) << expanded << setw(14) << max_q
             << fixed << setprecision(3) << setw(14) << ms
             << ans_dfs << (ans_bb == ans_dfs ? " [PASS]" : " [FAIL]") << endl;
    }

    cout << "\n【测试2】拓展实验：位运算优化算法求解更大规模 n = 11 ~ 13：" << endl;
    for (int n = 11; n <= 13; ++n) {
        long long ans = 0;
        auto t1 = high_resolution_clock::now();
        nQueensBitDFS(0, n, 0, 0, 0, ans);
        auto t2 = high_resolution_clock::now();
        double ms = duration<double, milli>(t2 - t1).count();
        cout << "  n = " << setw(2) << n << " => 解数 = " << setw(8) << ans
             << " | 耗时 = " << fixed << setprecision(3) << ms << " ms" << endl;
    }

    return 0;
}
