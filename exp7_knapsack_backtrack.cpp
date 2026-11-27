#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <iomanip>

using namespace std;

struct Item {
    int id;     // 原始下标（0-based）
    int v, w;   // 价值与重量
    double ratio; // 单位重量价值 v/w
};

class KnapsackBacktrack {
public:
    int n, c;
    vector<Item> items;
    int bestv;
    vector<int> curx, bestx;
    long long visited_nodes;
    bool use_bound;

    KnapsackBacktrack(int n_, int c_, const vector<int> &v, const vector<int> &w, bool prune)
        : n(n_), c(c_), bestv(0), curx(n_, 0), bestx(n_, 0), visited_nodes(0), use_bound(prune) {
        for (int i = 0; i < n; ++i) {
            items.push_back({i, v[i], w[i], static_cast<double>(v[i]) / w[i]});
        }
        // 按单位重量价值降序排列，以便计算更紧凑的分数背包上界
        if (use_bound) {
            sort(items.begin(), items.end(), [](const Item &a, const Item &b) {
                if (a.ratio != b.ratio) return a.ratio > b.ratio;
                return a.id < b.id;
            });
        }
    }

    // 计算当前节点 (i, cw, cv) 的最大可能价值上界（分数背包松弛）
    double bound(int i, int cw, int cv) const {
        int cleft = c - cw;
        double b = cv;
        while (i < n && items[i].w <= cleft) {
            cleft -= items[i].w;
            b += items[i].v;
            i++;
        }
        if (i < n) {
            b += items[i].ratio * cleft;
        }
        return b;
    }

    // 子集树回溯框架
    void dfs(int i, int cw, int cv) {
        visited_nodes++;
        if (i == n) {
            if (cv > bestv) {
                bestv = cv;
                bestx = curx;
            }
            return;
        }
        // 左子树：选择第 i 个物品（约束函数：cw + w[i] <= c）
        if (cw + items[i].w <= c) {
            curx[i] = 1;
            dfs(i + 1, cw + items[i].w, cv + items[i].v);
            curx[i] = 0;
        }
        // 右子树：不选第 i 个物品（限界函数：bound(i+1, cw, cv) > bestv）
        if (!use_bound || bound(i + 1, cw, cv) > bestv) {
            curx[i] = 0;
            dfs(i + 1, cw, cv);
        }
    }

    // 将排序后的解映射回原始物品顺序的 0-1 字符串
    string getSolutionString() const {
        string s(n, '0');
        for (int i = 0; i < n; ++i) {
            if (bestx[i] == 1) {
                s[items[i].id] = '1';
            }
        }
        return s;
    }
};

int main() {
    cout << "========================================================================" << endl;
    cout << "           实验7：0-1 背包问题（回溯法子集树与上界剪枝对比）" << endl;
    cout << "========================================================================" << endl;

    struct Case {
        int n, c;
        vector<int> v, w;
        int exp_v;
        string desc;
    };

    vector<Case> cases = {
        {3, 4, {1, 3, 4}, {3, 1, 4}, 4, "实验模板样例1"},
        {5, 10, {6, 3, 5, 4, 6}, {2, 2, 6, 5, 4}, 15, "实验模板样例2"},
        {4, 7, {9, 10, 7, 4}, {3, 5, 2, 1}, 20, "经典教材样例"},
        {3, 2, {10, 20, 30}, {5, 6, 7}, 0, "容量不足全不选边界"},
        {4, 100, {5, 8, 12, 6}, {10, 20, 30, 15}, 31, "容量充裕全选边界"},
        {15, 50,
         {10, 40, 30, 50, 35, 40, 30, 25, 45, 20, 60, 15, 55, 28, 36},
         {5, 12, 8, 15, 10, 11, 7, 6, 13, 4, 16, 3, 14, 7, 9},
         209, "中等规模剪枝效率测试 (n=15)"}
    };

    for (size_t i = 0; i < cases.size(); ++i) {
        const auto &tc = cases[i];
        KnapsackBacktrack solver_prune(tc.n, tc.c, tc.v, tc.w, true);
        solver_prune.dfs(0, 0, 0);

        KnapsackBacktrack solver_raw(tc.n, tc.c, tc.v, tc.w, false);
        solver_raw.dfs(0, 0, 0);

        double reduce_pct = (1.0 - static_cast<double>(solver_prune.visited_nodes) /
                             solver_raw.visited_nodes) * 100.0;
        bool ok = (solver_prune.bestv == solver_raw.bestv) &&
                  (tc.exp_v == -1 || solver_prune.bestv == tc.exp_v);

        cout << "\nCase " << (i + 1) << "  [" << tc.desc << "]" << endl;
        cout << "  输出：" << solver_prune.bestv << " " << solver_prune.getSolutionString()
             << (ok ? " [PASS]" : " [FAIL]") << endl;
        cout << "  搜索节点数对比：无上界剪枝=" << solver_raw.visited_nodes
             << "，上界剪枝后=" << solver_prune.visited_nodes
             << "（剪枝减少 " << fixed << setprecision(1) << reduce_pct << "%）" << endl;
    }

    return 0;
}
