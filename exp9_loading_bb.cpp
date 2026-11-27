#include <iostream>
#include <vector>
#include <queue>
#include <string>
#include <iomanip>

using namespace std;

struct LoadNode {
    int level;      // 当前决策到第 level 个集装箱（0..n）
    int cw;         // 第一艘船当前已装载重量
    int upper;      // 上界：cw + 剩余集装箱总重量
    string choice;  // 0-1 装载方案字符串

    // 优先队列比较规则：upper 大者优先；若 upper 相同，cw 大者优先；
    // 若仍相同，choice 字典序大者优先（满足实验题目字典序最大约定）
    bool operator<(const LoadNode &other) const {
        if (upper != other.upper) return upper < other.upper;
        if (cw != other.cw) return cw < other.cw;
        return choice < other.choice;
    }
};

struct LoadResult {
    bool feasible;
    int bestw;
    string bestx;
    long long expanded_nodes;
};

/**
 * 优先队列式分支限界法求解两船最优装载问题
 * 问题转化：先尽可能装满第一艘船（最大载重量 bestw <= c1），
 *           再检查剩余集装箱总重量 (total_w - bestw) 是否 <= c2。
 * 剪枝优化：
 *   1. 左孩子可行性约束：cw + w[level] <= c1
 *   2. 右孩子上界剪枝：cw + suffix[level + 1] >= bestw（保留等号以支持字典序比较）
 */
LoadResult solveLoadingBB(int n, const vector<int> &w, int c1, int c2) {
    int total_w = 0;
    for (int i = 0; i < n; ++i) total_w += w[i];

    // 计算后缀和 suffix[i] = w[i] + ... + w[n-1]，用于 O(1) 计算上界
    vector<int> suffix(n + 1, 0);
    for (int i = n - 1; i >= 0; --i) {
        suffix[i] = suffix[i + 1] + w[i];
    }

    priority_queue<LoadNode> pq;
    pq.push({0, 0, total_w, ""});

    int bestw = -1;
    string bestx = "";
    long long expanded = 0;

    while (!pq.empty()) {
        LoadNode cur = pq.top();
        pq.pop();

        // 若当前活节点上界已严格小于已知最优解，直接剪枝（且堆中剩余节点上界更小，可提前终止）
        if (cur.upper < bestw) {
            break;
        }
        expanded++;

        if (cur.level == n) {
            if (cur.cw > bestw || (cur.cw == bestw && cur.choice > bestx)) {
                bestw = cur.cw;
                bestx = cur.choice;
            }
            continue;
        }

        int i = cur.level;
        // 左分支：将第 i 个集装箱装入第一艘船（xi = 1）
        if (cur.cw + w[i] <= c1) {
            int ncw = cur.cw + w[i];
            int nup = ncw + suffix[i + 1];
            if (nup >= bestw) {
                pq.push({i + 1, ncw, nup, cur.choice + "1"});
            }
        }
        // 右分支：不将第 i 个集装箱装入第一艘船（xi = 0）
        int rup = cur.cw + suffix[i + 1];
        if (rup >= bestw) {
            pq.push({i + 1, cur.cw, rup, cur.choice + "0"});
        }
    }

    LoadResult res;
    res.expanded_nodes = expanded;
    if (bestw != -1 && (total_w - bestw) <= c2) {
        res.feasible = true;
        res.bestw = bestw;
        res.bestx = bestx;
    } else {
        res.feasible = false;
        res.bestw = 0;
        res.bestx = "";
    }
    return res;
}

int main() {
    cout << "========================================================================" << endl;
    cout << "          实验9：最优装载问题（优先队列分支限界法与剪枝优化）" << endl;
    cout << "========================================================================" << endl;

    struct Case {
        vector<int> w;
        int c1, c2;
        string desc;
    };

    vector<Case> cases = {
        {{10, 40, 40}, 50, 50, "题目约定样例（多解取字典序最大 110）"},
        {{20, 40, 40}, 50, 50, "总重100但无法装入（输出 No）"},
        {{10, 20, 30, 40, 50}, 70, 80, "5件集装箱恰好满载"},
        {{15, 25, 35, 20, 10, 30}, 65, 70, "6件集装箱最优装载"},
        {{100}, 50, 120, "单件超c1但可全装入第二艘船 (bestw=0, 0)"},
        {{30, 40, 50}, 60, 50, "两船总载重不足 (120 > 110，输出 No)"},
        {{12, 18, 25, 14, 22, 19, 11, 16, 27, 13, 21, 15}, 100, 120, "中等规模性能测试 (n=12)"}
    };

    for (size_t i = 0; i < cases.size(); ++i) {
        const auto &tc = cases[i];
        int n = static_cast<int>(tc.w.size());
        LoadResult r = solveLoadingBB(n, tc.w, tc.c1, tc.c2);
        cout << "\nCase " << (i + 1) << "  [" << tc.desc << "]" << endl;
        if (r.feasible) {
            cout << r.bestw << " " << r.bestx
                 << "   (扩展节点数=" << r.expanded_nodes
                 << " / 满子集树=" << ((1LL << (n + 1)) - 1) << ")" << endl;
        } else {
            cout << "No"
                 << "   (扩展节点数=" << r.expanded_nodes << ")" << endl;
        }
    }

    cout << "\n========================================================================" << endl;
    cout << "                         全部最优装载测试完成！" << endl;
    return 0;
}
