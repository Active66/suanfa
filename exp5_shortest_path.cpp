#include <iostream>
#include <vector>
#include <iomanip>
#include <algorithm>
#include <limits>

using namespace std;

const int INF = 1e9;

struct PathResult {
    int dist;           // 最短距离（不可达时为 -1）
    int edges;          // 最短路径包含的路段数
    vector<int> path;   // 具体路径节点序列（1-based）
};

/**
 * 贪心算法：Dijkstra 求单源最短路径（邻接矩阵表示）
 * 拓展决胜规则：当存在多条相同最短距离的路径时，优先选择路段数最少者；
 * 若路段数也相同，则选择顶点编号序列字典序最小的路径。
 * 时间复杂度：O(n^2)，空间复杂度：O(n^2)（邻接矩阵）
 */
PathResult dijkstra(int n, const vector<vector<int>> &adj, int s, int t) {
    vector<int> dist(n + 1, INF);
    vector<int> edgeCnt(n + 1, INF);
    vector<int> parent(n + 1, -1);
    vector<bool> vis(n + 1, false);

    dist[s] = 0;
    edgeCnt[s] = 0;

    for (int iter = 1; iter <= n; ++iter) {
        // 贪心选择：从未确定集合中选取当前 dist 最小的顶点 u
        int u = -1;
        for (int i = 1; i <= n; ++i) {
            if (!vis[i] && (u == -1 || dist[i] < dist[u] ||
                (dist[i] == dist[u] && edgeCnt[i] < edgeCnt[u]))) {
                u = i;
            }
        }
        if (u == -1 || dist[u] == INF) break;
        vis[u] = true;

        // 松弛操作：尝试通过 u 更新相邻顶点 v
        for (int v = 1; v <= n; ++v) {
            if (!vis[v] && adj[u][v] != -1) {
                int nd = dist[u] + adj[u][v];
                int ne = edgeCnt[u] + 1;
                if (nd < dist[v] ||
                    (nd == dist[v] && ne < edgeCnt[v]) ||
                    (nd == dist[v] && ne == edgeCnt[v] && u < parent[v])) {
                    dist[v] = nd;
                    edgeCnt[v] = ne;
                    parent[v] = u;
                }
            }
        }
    }

    PathResult res;
    if (dist[t] == INF) {
        res.dist = -1;
        res.edges = -1;
        return res;
    }
    res.dist = dist[t];
    res.edges = edgeCnt[t];
    for (int cur = t; cur != -1; cur = parent[cur]) {
        res.path.push_back(cur);
    }
    reverse(res.path.begin(), res.path.end());
    return res;
}

int main() {
    cout << "========================================================================" << endl;
    cout << "          实验5：最短路径问题（Dijkstra 贪心算法与多路径决胜）" << endl;
    cout << "========================================================================" << endl;

    struct GraphCase {
        string desc;
        int n, s, t;
        vector<vector<int>> adj; // 1-based (n+1)x(n+1), -1 表示无边
    };

    vector<GraphCase> cases;

    // Case 1：教材经典 5 节点无向带权图
    {
        int n = 5;
        vector<vector<int>> g = {
            {0,0,0,0,0,0},
            {0,-1, 10, -1, 30, 100},
            {0,10, -1, 50, -1, -1},
            {0,-1, 50, -1, 20, 10},
            {0,30, -1, 20, -1, 60},
            {0,100,-1, 10, 60, -1}
        };
        cases.push_back({"教材经典 5 顶点无向图 (1 -> 5)", n, 1, 5, g});
    }

    // Case 2：存在多条等长最短路径（验证最少路段数与字典序决胜）
    // 1->2->5 (长10, 2段), 1->3->4->5 (长10, 3段), 1->6->5 (长10, 2段)
    // 应选择 1 -> 2 -> 5（距离10，仅2段且字典序小于 1->6->5）
    {
        int n = 6;
        vector<vector<int>> g(n + 1, vector<int>(n + 1, -1));
        auto addEdge = [&](int u, int v, int w) { g[u][v] = g[v][u] = w; };
        addEdge(1, 2, 4); addEdge(2, 5, 6);
        addEdge(1, 3, 3); addEdge(3, 4, 3); addEdge(4, 5, 4);
        addEdge(1, 6, 5); addEdge(6, 5, 5);
        cases.push_back({"多条等长最短路决胜测试 (1 -> 5)", n, 1, 5, g});
    }

    // Case 3：起点等于终点边界 (s == t)
    {
        int n = 4;
        vector<vector<int>> g(n + 1, vector<int>(n + 1, -1));
        g[1][2] = g[2][1] = 5;
        g[2][3] = g[3][2] = 7;
        cases.push_back({"起点与终点重合边界 (2 -> 2)", n, 2, 2, g});
    }

    // Case 4：非连通图（不可达边界）
    {
        int n = 4;
        vector<vector<int>> g(n + 1, vector<int>(n + 1, -1));
        g[1][2] = g[2][1] = 8;
        g[3][4] = g[4][3] = 6;
        cases.push_back({"非连通图不可达边界 (1 -> 4)", n, 1, 4, g});
    }

    // Case 5：模拟城市公交站点网络（7 个站点）
    {
        int n = 7;
        vector<vector<int>> g(n + 1, vector<int>(n + 1, -1));
        auto addEdge = [&](int u, int v, int w) { g[u][v] = g[v][u] = w; };
        addEdge(1, 2, 4); addEdge(1, 3, 2);
        addEdge(2, 3, 1); addEdge(2, 4, 5);
        addEdge(3, 4, 8); addEdge(3, 5, 10);
        addEdge(4, 5, 2); addEdge(4, 6, 6);
        addEdge(5, 6, 3); addEdge(6, 7, 4); addEdge(5, 7, 9);
        cases.push_back({"城市公交网络模拟 7 站点 (1 -> 7)", n, 1, 7, g});
    }

    for (size_t i = 0; i < cases.size(); ++i) {
        const auto &c = cases[i];
        PathResult r = dijkstra(c.n, c.adj, c.s, c.t);
        cout << "\nCase " << (i + 1) << "  [" << c.desc << "]" << endl;
        if (r.dist == -1) {
            cout << "最短距离：不可达 (-1)" << endl;
        } else {
            cout << "最短距离：" << r.dist << "  | 路段数：" << r.edges << "  | 最优路径：";
            for (size_t k = 0; k < r.path.size(); ++k) {
                if (k) cout << " -> ";
                cout << r.path[k];
            }
            cout << endl;
        }
    }

    cout << "\n========================================================================" << endl;
    cout << "                          全部最短路径测试完成！" << endl;
    return 0;
}
