#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdint>
#include <cstdlib>
using namespace std;

static long long merge_count(vector<long long> &a, vector<long long> &tmp, int left, int mid, int right) {
    int i = left;
    int j = mid + 1;
    int k = left;
    long long inv_count = 0;

    while (i <= mid && j <= right) {
        if (a[i] <= a[j]) {
            tmp[k++] = a[i++];
        } else {
            tmp[k++] = a[j++];
            inv_count += (long long)(mid - i + 1);
        }
    }
    while (i <= mid) tmp[k++] = a[i++];
    while (j <= right) tmp[k++] = a[j++];

    for (int idx = left; idx <= right; ++idx) a[idx] = tmp[idx];
    return inv_count;
}

static long long sort_count(vector<long long> &a, vector<long long> &tmp, int left, int right) {
    if (left >= right) return 0;
    int mid = left + (right - left) / 2;
    long long cnt = 0;
    cnt += sort_count(a, tmp, left, mid);
    cnt += sort_count(a, tmp, mid+1, right);
    cnt += merge_count(a, tmp, left, mid, right);
    return cnt;
}

long long count_inversions(vector<long long> &a) {
    int n = (int)a.size();
    if (n <= 1) return 0;
    vector<long long> tmp(n);
    return sort_count(a, tmp, 0, n-1);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int k;
    if (!(cin >> k)) return 0;
    while(k--) {
        int j;
        cin >> j;
        vector<long long> arr;
        arr.reserve(j);
        for (int i = 0; i < j; ++i) {
            long long x;
            cin >> x;
            arr.push_back(x);
        }
        long long inv = count_inversions(arr);
        cout << inv << '\n';
    }
    return 0;
}
