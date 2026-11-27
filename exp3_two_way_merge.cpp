#include <iostream>
#include <vector>
#include <iomanip>
#include <chrono>
#include <algorithm>
#include <random>

using namespace std;
using namespace std::chrono;

/**
 * 核心算法：二路归并（Two-Way Merge）
 * 将两个已按升序排列的序列 a[0..m-1] 和 b[0..n-1] 合并为一个升序序列 res[0..m+n-1]
 * 时间复杂度：O(m + n)
 * 空间复杂度：O(m + n)（存放合并结果）
 */
vector<int> twoWayMerge(const vector<int> &a, const vector<int> &b, long long &comparisons) {
    comparisons = 0;
    size_t m = a.size(), n = b.size();
    vector<int> res;
    res.reserve(m + n);

    size_t i = 0, j = 0;
    while (i < m && j < n) {
        comparisons++;
        if (a[i] <= b[j]) { // 使用 <= 保证归并稳定性
            res.push_back(a[i++]);
        } else {
            res.push_back(b[j++]);
        }
    }
    // 将剩余元素依次追加到结果末尾
    while (i < m) res.push_back(a[i++]);
    while (j < n) res.push_back(b[j++]);
    return res;
}

/**
 * 拓展算法：基于二路归并的递归归并排序（Merge Sort）
 * 时间复杂度：O(N log N)，空间复杂度：O(N)
 */
void mergeSortHelper(vector<int> &arr, vector<int> &tmp, int left, int right, long long &cmp) {
    if (left >= right) return;
    int mid = left + (right - left) / 2;
    mergeSortHelper(arr, tmp, left, mid, cmp);
    mergeSortHelper(arr, tmp, mid + 1, right, cmp);

    int i = left, j = mid + 1, k = left;
    while (i <= mid && j <= right) {
        cmp++;
        if (arr[i] <= arr[j]) tmp[k++] = arr[i++];
        else tmp[k++] = arr[j++];
    }
    while (i <= mid) tmp[k++] = arr[i++];
    while (j <= right) tmp[k++] = arr[j++];
    for (int idx = left; idx <= right; ++idx) arr[idx] = tmp[idx];
}

void printVec(const vector<int> &v) {
    for (size_t i = 0; i < v.size(); ++i) {
        if (i) cout << " ";
        cout << v[i];
    }
}

int main() {
    cout << "========================================================================" << endl;
    cout << "               实验3：二路归并算法实现与性能分析实验" << endl;
    cout << "========================================================================" << endl;

    // -------------------------------------------------------------------------
    // 测试1：功能与边界测试
    // -------------------------------------------------------------------------
    cout << "\n【测试1】功能正确性与边界情况测试：" << endl;
    struct MergeCase {
        vector<int> a, b;
        string desc;
    };
    vector<MergeCase> cases = {
        {{1, 3, 5, 7, 9}, {2, 4, 6, 8, 10}, "等长交替序列（最坏比较次数 m+n-1）"},
        {{1, 2, 3, 4}, {10, 20, 30, 40}, "无重叠区间（最好比较次数 min(m,n)）"},
        {{1, 3, 3, 5}, {2, 3, 5, 8}, "含重复元素序列"},
        {{-10, -3, 0, 5}, {-8, -1, 4, 12}, "含负数与0序列"},
        {{42}, {17}, "单元素边界 (m=1, n=1)"},
        {{1, 5, 9}, {}, "空序列边界 (n=0)"}
    };

    for (size_t idx = 0; idx < cases.size(); ++idx) {
        long long cmp = 0;
        vector<int> merged = twoWayMerge(cases[idx].a, cases[idx].b, cmp);
        bool sorted_ok = is_sorted(merged.begin(), merged.end());
        cout << "Case " << (idx + 1) << " [" << cases[idx].desc << "]" << endl;
        cout << "  A = ["; printVec(cases[idx].a);
        cout << "],  B = ["; printVec(cases[idx].b); cout << "]" << endl;
        cout << "  Merged = ["; printVec(merged);
        cout << "] | 比较次数=" << cmp << (sorted_ok ? " [PASS]" : " [FAIL]") << endl;
    }

    // -------------------------------------------------------------------------
    // 测试2：大规模数据性能测试（验证 O(m + n) 线性时间复杂度，规模至 m=n=50000）
    // -------------------------------------------------------------------------
    cout << "\n【测试2】不同规模下的二路归并性能测试（线性复杂度验证）：" << endl;
    cout << left << setw(12) << "m" << setw(12) << "n"
         << setw(14) << "Total(m+n)" << setw(14) << "CmpCnt"
         << setw(16) << "Merge(us)" << "StdSort(us)" << endl;
    cout << string(82, '-') << endl;

    mt19937 rng(42);
    vector<int> sizes = {1000, 5000, 10000, 25000, 50000};
    for (size_t s_idx = 0; s_idx < sizes.size(); ++s_idx) {
        int n = sizes[s_idx];
        vector<int> a(n), b(n);
        for (int i = 0; i < n; ++i) {
            a[i] = static_cast<int>(rng() % 1000000);
            b[i] = static_cast<int>(rng() % 1000000);
        }
        sort(a.begin(), a.end());
        sort(b.begin(), b.end());

        long long cmp = 0;
        int rep = 50;
        auto t1 = high_resolution_clock::now();
        for (int r = 0; r < rep; ++r) {
            vector<int> res = twoWayMerge(a, b, cmp);
            (void)res;
        }
        auto t2 = high_resolution_clock::now();
        double merge_us = duration<double, micro>(t2 - t1).count() / rep;

        // 对比：直接拼接后调用 std::sort (O((m+n)log(m+n)))
        auto t3 = high_resolution_clock::now();
        for (int r = 0; r < 10; ++r) {
            vector<int> combined = a;
            combined.insert(combined.end(), b.begin(), b.end());
            sort(combined.begin(), combined.end());
        }
        auto t4 = high_resolution_clock::now();
        double sort_us = duration<double, micro>(t4 - t3).count() / 10.0;

        cout << left << setw(12) << n << setw(12) << n
             << setw(14) << (2 * n) << setw(14) << cmp
             << fixed << setprecision(2) << setw(16) << merge_us
             << sort_us << endl;
    }

    // -------------------------------------------------------------------------
    // 测试3：拓展验证——基于二路归并的归并排序
    // -------------------------------------------------------------------------
    cout << "\n【测试3】拓展实验：基于二路归并的递归归并排序验证：" << endl;
    vector<int> arr = {38, 27, 43, 3, 9, 82, 10, -5, 19, 0};
    vector<int> tmp(arr.size());
    long long ms_cmp = 0;
    cout << "  排序前："; printVec(arr); cout << endl;
    mergeSortHelper(arr, tmp, 0, static_cast<int>(arr.size()) - 1, ms_cmp);
    cout << "  排序后："; printVec(arr);
    cout << " | 比较次数=" << ms_cmp << (is_sorted(arr.begin(), arr.end()) ? " [PASS]" : " [FAIL]") << endl;

    return 0;
}
