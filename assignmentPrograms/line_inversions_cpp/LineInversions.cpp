#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdint>
#include <utility>

using std::cin;
using std::cout;
using std::vector;

static long long merge_count(vector<long long> &a, vector<long long> &tmp, int left, int right) {
    if (right - left <= 1) return 0;
    int mid = left + (right - left) / 2;
    long long cnt = 0;
    cnt += merge_count(a, tmp, left, mid);
    cnt += merge_count(a, tmp, mid, right);

    int i = left, j = mid, k = left;
    while (i < mid && j < right) {
        if (a[i] <= a[j]) {
            tmp[k++] = a[i++];
        } else {
            // a[i] > a[j], every element a[i..mid-1] is > a[j]
            tmp[k++] = a[j++];
            cnt += (mid - i);
        }
    }
    while (i < mid) tmp[k++] = a[i++];
    while (j < right) tmp[k++] = a[j++];
    for (int p = left; p < right; ++p) a[p] = tmp[p];
    return cnt;
}

int main() {
    std::ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int instances;
    if (!(cin >> instances)) return 0;
    while (instances--) {
        int n;
        cin >> n;
        vector<int> top(n);
        vector<int> bottom(n);
        for (int i = 0; i < n; ++i) cin >> top[i];
        for (int i = 0; i < n; ++i) cin >> bottom[i];

        vector<std::pair<int,int>> tpair;
        tpair.reserve(n);
        for (int i = 0; i < n; ++i) tpair.emplace_back(top[i], i);
        std::sort(tpair.begin(), tpair.end(), [](const std::pair<int,int> &a, const std::pair<int,int> &b){
            return a.first < b.first;
        });

        vector<long long> seq;
        seq.reserve(n);
        for (int i = 0; i < n; ++i) seq.push_back(static_cast<long long>(bottom[tpair[i].second]));

        vector<long long> tmp(n);
        long long inversions = merge_count(seq, tmp, 0, n);
        cout << inversions << '\n';
    }
    return 0;
}
