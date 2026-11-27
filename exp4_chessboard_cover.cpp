#include <iostream>
#include <vector>
#include <iomanip>
#include <chrono>

using namespace std;
using namespace std::chrono;

int tile_id = 0; // L型骨牌全局编号（从 1 开始，特殊方格记为 0）

/**
 * 分治递归求解棋盘覆盖问题
 * @param board 棋盘二维矩阵
 * @param tr    当前子棋盘左上角行号
 * @param tc    当前子棋盘左上角列号
 * @param dr    特殊方格所在行号
 * @param dc    特殊方格所在列号
 * @param size  当前子棋盘边长（2^k）
 * 时间复杂度：T(n) = 4T(n/2) + O(1) => O(n^2) = O(4^k)
 * 空间复杂度：O(n^2)（存储棋盘）+ O(log n)（递归栈深度）
 */
void chessBoardCover(vector<vector<int>> &board, int tr, int tc, int dr, int dc, int size) {
    if (size == 1) return;

    int t = ++tile_id; // 分配一块新的 L 型骨牌编号
    int s = size / 2;  // 将棋盘四等分

    // 1. 覆盖左上角子棋盘
    if (dr < tr + s && dc < tc + s) {
        chessBoardCover(board, tr, tc, dr, dc, s);
    } else {
        board[tr + s - 1][tc + s - 1] = t;
        chessBoardCover(board, tr, tc, tr + s - 1, tc + s - 1, s);
    }

    // 2. 覆盖右上角子棋盘
    if (dr < tr + s && dc >= tc + s) {
        chessBoardCover(board, tr, tc + s, dr, dc, s);
    } else {
        board[tr + s - 1][tc + s] = t;
        chessBoardCover(board, tr, tc + s, tr + s - 1, tc + s, s);
    }

    // 3. 覆盖左下角子棋盘
    if (dr >= tr + s && dc < tc + s) {
        chessBoardCover(board, tr + s, tc, dr, dc, s);
    } else {
        board[tr + s][tc + s - 1] = t;
        chessBoardCover(board, tr + s, tc, tr + s, tc + s - 1, s);
    }

    // 4. 覆盖右下角子棋盘
    if (dr >= tr + s && dc >= tc + s) {
        chessBoardCover(board, tr + s, tc + s, dr, dc, s);
    } else {
        board[tr + s][tc + s] = t;
        chessBoardCover(board, tr + s, tc + s, tr + s, tc + s, s);
    }
}

void printBoard(const vector<vector<int>> &board) {
    int n = static_cast<int>(board.size());
    for (int i = 0; i < n; ++i) {
        cout << "  ";
        for (int j = 0; j < n; ++j) {
            if (board[i][j] == 0) cout << setw(4) << "*";
            else cout << setw(4) << board[i][j];
        }
        cout << endl;
    }
}

// 校验覆盖结果：特殊方格为0，每种骨牌编号恰好出现3次，且无未覆盖方格
bool verifyBoard(const vector<vector<int>> &board, int dr, int dc) {
    int n = static_cast<int>(board.size());
    int total_tiles = (n * n - 1) / 3;
    vector<int> cnt(total_tiles + 1, 0);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            int v = board[i][j];
            if (v < 0 || v > total_tiles) return false;
            cnt[v]++;
        }
    }
    if (board[dr][dc] != 0 || cnt[0] != 1) return false;
    for (int t = 1; t <= total_tiles; ++t) {
        if (cnt[t] != 3) return false;
    }
    return true;
}

int main() {
    cout << "========================================================================" << endl;
    cout << "                 实验4：棋盘覆盖问题（分治法递归实现）" << endl;
    cout << "========================================================================" << endl;

    // 样例1：4x4 棋盘（m=2），特殊方格位于 (0, 1)
    cout << "\n【测试1】4x4 棋盘 (m=2)，特殊方格位于 (0, 1)（* 表示特殊方格）：" << endl;
    {
        int n = 4, dr = 0, dc = 1;
        tile_id = 0;
        vector<vector<int>> board(n, vector<int>(n, 0));
        chessBoardCover(board, 0, 0, dr, dc, n);
        printBoard(board);
        cout << "  骨牌总数=" << tile_id << "，理论值 (4^2-1)/3 = 5 | 校验: "
             << (verifyBoard(board, dr, dc) ? "[PASS]" : "[FAIL]") << endl;
    }

    // 样例2：8x8 棋盘（m=3），特殊方格位于 (2, 3)
    cout << "\n【测试2】8x8 棋盘 (m=3)，特殊方格位于 (2, 3)（* 表示特殊方格）：" << endl;
    {
        int n = 8, dr = 2, dc = 3;
        tile_id = 0;
        vector<vector<int>> board(n, vector<int>(n, 0));
        chessBoardCover(board, 0, 0, dr, dc, n);
        printBoard(board);
        cout << "  骨牌总数=" << tile_id << "，理论值 (8^2-1)/3 = 21 | 校验: "
             << (verifyBoard(board, dr, dc) ? "[PASS]" : "[FAIL]") << endl;
    }

    // 样例3：多规模性能与复杂度验证（m = 1 ~ 10, n = 2 ~ 1024）
    cout << "\n【测试3】不同棋盘规模 (n = 2^m) 下的骨牌数与耗时验证：" << endl;
    cout << left << setw(6) << "m" << setw(10) << "Size(n)"
         << setw(14) << "Cells(n^2)" << setw(14) << "L-Tiles"
         << setw(14) << "Time(us)" << "Verify" << endl;
    cout << string(68, '-') << endl;

    for (int m = 1; m <= 10; ++m) {
        int n = 1 << m;
        int dr = n / 3, dc = n / 2;
        vector<vector<int>> board(n, vector<int>(n, 0));
        tile_id = 0;
        auto t1 = high_resolution_clock::now();
        chessBoardCover(board, 0, 0, dr, dc, n);
        auto t2 = high_resolution_clock::now();
        double us = duration<double, micro>(t2 - t1).count();
        bool ok = verifyBoard(board, dr, dc);
        cout << left << setw(6) << m << setw(10) << n
             << setw(14) << (n * n) << setw(14) << tile_id
             << fixed << setprecision(2) << setw(14) << us
             << (ok ? "[PASS]" : "[FAIL]") << endl;
    }

    return 0;
}
