#include <iostream>
#include <iomanip>
#include <cmath>
#include <cstdlib>
#include <chrono>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;
using namespace std::chrono;

/**
 * 算法1：蛮力法（暴力枚举法）求最大公约数
 * 思想：从 min(|a|, |b|) 向下枚举到 1，第一个同时整除 |a| 和 |b| 的数即为最大公约数
 * 时间复杂度：O(min(|a|, |b|))
 * 空间复杂度：O(1)
 */
long long gcd_brute_force(long long a, long long b, long long &steps) {
    steps = 0;
    a = llabs(a);
    b = llabs(b);
    if (a == 0) return b;
    if (b == 0) return a;

    long long limit = min(a, b);
    for (long long d = limit; d >= 1; --d) {
        steps++;
        if (a % d == 0 && b % d == 0) {
            return d;
        }
    }
    return 1;
}

/**
 * 算法2：欧几里得算法（辗转相除法）——递归实现
 * 思想：gcd(a, b) = gcd(b, a % b)，递归边界为 b == 0 时返回 a
 * 时间复杂度：O(log(min(|a|, |b|)))
 * 空间复杂度：O(log(min(|a|, |b|)))（递归调用栈）
 */
long long gcd_euclid_recursive_helper(long long a, long long b, long long &steps) {
    if (b == 0) {
        return a;
    }
    steps++;
    return gcd_euclid_recursive_helper(b, a % b, steps);
}

long long gcd_euclid_recursive(long long a, long long b, long long &steps) {
    steps = 0;
    a = llabs(a);
    b = llabs(b);
    return gcd_euclid_recursive_helper(a, b, steps);
}

/**
 * 算法3：欧几里得算法（辗转相除法）——迭代实现
 * 思想：使用 while 循环替代尾递归，消除函数调用栈开销
 * 时间复杂度：O(log(min(|a|, |b|)))
 * 空间复杂度：O(1)
 */
long long gcd_euclid_iterative(long long a, long long b, long long &steps) {
    steps = 0;
    a = llabs(a);
    b = llabs(b);
    while (b != 0) {
        steps++;
        long long r = a % b;
        a = b;
        b = r;
    }
    return a;
}

/**
 * 拓展算法：Stein 算法（二进制 GCD 算法）
 * 思想：仅使用移位、比较与减法，避免大整数除法/取模运算
 * 时间复杂度：O(log(max(|a|, |b|)))
 * 空间复杂度：O(1)
 */
long long gcd_stein(long long a, long long b, long long &steps) {
    steps = 0;
    a = llabs(a);
    b = llabs(b);
    if (a == 0) return b;
    if (b == 0) return a;

    int shift = 0;
    // 提取公因子 2
    while (((a | b) & 1LL) == 0) {
        a >>= 1;
        b >>= 1;
        shift++;
        steps++;
    }
    // 消除 a 中的因子 2
    while ((a & 1LL) == 0) {
        a >>= 1;
        steps++;
    }
    do {
        // 消除 b 中的因子 2
        while ((b & 1LL) == 0) {
            b >>= 1;
            steps++;
        }
        if (a > b) {
            swap(a, b);
        }
        b -= a;
        steps++;
    } while (b != 0);

    return a << shift;
}

/**
 * 拓展算法：扩展欧几里得算法（Extended Euclidean Algorithm）
 * 功能：求 gcd(a, b)，同时求出满足 a*x + b*y = gcd(a, b) 的整数解 (x, y)
 */
long long ext_gcd(long long a, long long b, long long &x, long long &y) {
    if (b == 0) {
        x = 1;
        y = 0;
        return a;
    }
    long long x1, y1;
    long long d = ext_gcd(b, a % b, x1, y1);
    x = y1;
    y = x1 - (a / b) * y1;
    return d;
}

// 测量快速算法平均耗时（单位：微秒 us），通过重复执行提高计时精度
template <typename Func>
double measure_us(Func f, long long a, long long b, int repeat) {
    long long steps = 0;
    volatile long long sink = 0;
    auto start = high_resolution_clock::now();
    for (int i = 0; i < repeat; ++i) {
        sink += f(a, b, steps);
    }
    auto end = high_resolution_clock::now();
    (void)sink;
    return duration<double, micro>(end - start).count() / repeat;
}

int main() {
    cout << "========================================================================" << endl;
    cout << "              实验1：最大公约数（GCD）算法设计与性能对比实验" << endl;
    cout << "========================================================================" << endl;

    // -------------------------------------------------------------------------
    // 测试1：功能正确性与边界情况测试
    // -------------------------------------------------------------------------
    cout << "\n【测试1】功能正确性与边界情况测试：" << endl;
    struct TestCase {
        long long a, b;
        string desc;
    };
    vector<TestCase> cases = {
        {48, 18, "常规合数"},
        {1071, 462, "教材经典样例"},
        {17, 13, "互质素数"},
        {100, 25, "倍数关系"},
        {36, 36, "两数相等"},
        {1, 9999, "含1边界"},
        {0, 24, "a=0边界"},
        {35, 0, "b=0边界"},
        {0, 0, "双0边界"},
        {-48, 18, "含负数"},
        {-60, -45, "双负数"},
        {123456, 789012, "较大整数"}
    };

    cout << left << setw(10) << "a" << setw(10) << "b"
         << setw(10) << "BF_Res" << setw(10) << "BF_Step"
         << setw(10) << "Rec_Res" << setw(10) << "Rec_Step"
         << setw(10) << "Itr_Res" << setw(10) << "Stein"
         << "说明" << endl;
    cout << string(96, '-') << endl;

    for (const auto &tc : cases) {
        long long s1, s2, s3, s4;
        long long r1 = gcd_brute_force(tc.a, tc.b, s1);
        long long r2 = gcd_euclid_recursive(tc.a, tc.b, s2);
        long long r3 = gcd_euclid_iterative(tc.a, tc.b, s3);
        long long r4 = gcd_stein(tc.a, tc.b, s4);
        bool ok = (r1 == r2 && r2 == r3 && r3 == r4);
        cout << left << setw(10) << tc.a << setw(10) << tc.b
             << setw(10) << r1 << setw(10) << s1
             << setw(10) << r2 << setw(10) << s2
             << setw(10) << r3 << setw(10) << r4
             << tc.desc << (ok ? " [PASS]" : " [FAIL]") << endl;
    }

    // -------------------------------------------------------------------------
    // 测试2：不同数据规模下的时间与步数性能对比（互质/近最坏情况）
    // -------------------------------------------------------------------------
    cout << "\n【测试2】不同规模下的性能对比（互质数对，体现蛮力法最坏情况）：" << endl;
    vector<pair<long long, long long>> scale_tests = {
        {1009, 1013},               // ~10^3
        {10007, 10009},             // ~10^4
        {100003, 100019},           // ~10^5
        {1000003, 1000033},         // ~10^6
        {10000019, 10000079},       // ~10^7
        {100000007, 100000037}      // ~10^8
    };

    cout << left << setw(24) << "Input (a, b)"
         << setw(12) << "BF_Step" << setw(14) << "BF_Time(us)"
         << setw(10) << "Euc_Step" << setw(13) << "Rec_Time(us)"
         << setw(13) << "Itr_Time(us)" << setw(10) << "Stn_Step"
         << setw(12) << "Stn_Time(us)" << endl;
    cout << string(108, '-') << endl;

    for (const auto &p : scale_tests) {
        long long a = p.first, b = p.second;
        long long s_bf, s_rec, s_itr, s_st;
        gcd_brute_force(a, b, s_bf);
        gcd_euclid_recursive(a, b, s_rec);
        gcd_euclid_iterative(a, b, s_itr);
        gcd_stein(a, b, s_st);

        int bf_rep = (a <= 100000) ? 100 : (a <= 1000000 ? 10 : 3);
        int fast_rep = 100000;

        double t_bf = measure_us(gcd_brute_force, a, b, bf_rep);
        double t_rec = measure_us(gcd_euclid_recursive, a, b, fast_rep);
        double t_itr = measure_us(gcd_euclid_iterative, a, b, fast_rep);
        double t_st = measure_us(gcd_stein, a, b, fast_rep);

        string pair_str = "(" + to_string(a) + ", " + to_string(b) + ")";
        cout << left << setw(24) << pair_str
             << setw(12) << s_bf << fixed << setprecision(3) << setw(14) << t_bf
             << setw(10) << s_rec << setw(13) << t_rec
             << setw(13) << t_itr << setw(10) << s_st
             << setw(12) << t_st << endl;
    }

    // -------------------------------------------------------------------------
    // 测试3：拓展实验1——拉梅定理验证（连续斐波那契数为欧几里得算法最坏情况）
    // -------------------------------------------------------------------------
    cout << "\n【测试3】拓展实验1：连续斐波那契数 (F_{k+1}, F_k) 下的欧几里得递归步数验证：" << endl;
    vector<long long> fib = {0, 1};
    for (int i = 2; i <= 46; ++i) {
        fib.push_back(fib[i - 1] + fib[i - 2]);
    }
    cout << left << setw(6) << "k" << setw(16) << "F_{k+1}" << setw(16) << "F_k"
         << setw(10) << "GCD" << setw(12) << "Euc_Steps" << setw(12) << "Theory(k-1)" << endl;
    cout << string(72, '-') << endl;
    for (int k : {5, 10, 15, 20, 30, 40, 45}) {
        long long s_rec = 0;
        long long g = gcd_euclid_recursive(fib[k + 1], fib[k], s_rec);
        cout << left << setw(6) << k << setw(16) << fib[k + 1] << setw(16) << fib[k]
             << setw(10) << g << setw(12) << s_rec << setw(12) << (k - 1) << endl;
    }

    // -------------------------------------------------------------------------
    // 测试4：拓展实验2——扩展欧几里得算法验证裴蜀等式 a*x + b*y = gcd(a, b)
    // -------------------------------------------------------------------------
    cout << "\n【测试4】拓展实验2：扩展欧几里得算法验证 a*x + b*y = gcd(a, b)：" << endl;
    vector<pair<long long, long long>> ext_cases = {
        {48, 18}, {1071, 462}, {99, 78}, {35, 15}, {252, 198}
    };
    for (const auto &p : ext_cases) {
        long long x = 0, y = 0;
        long long d = ext_gcd(p.first, p.second, x, y);
        long long check = p.first * x + p.second * y;
        cout << "  a=" << setw(5) << p.first << " b=" << setw(5) << p.second
             << " => gcd=" << setw(4) << d
             << ", x=" << setw(4) << x << ", y=" << setw(4) << y
             << " | 验证: " << p.first << "*(" << x << ") + " << p.second << "*(" << y << ") = "
             << check << (check == d ? " [OK]" : " [ERR]") << endl;
    }

    cout << "\n========================================================================" << endl;
    cout << "                            全部实验测试完成！" << endl;
    cout << "========================================================================" << endl;
    return 0;
}
