#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<pair<int,int>> jobs;
        jobs.reserve(n);
        for (int i = 0; i < n; ++i) {
            int s, e;
            cin >> s >> e;
            jobs.emplace_back(e, s); // store as (end, start) to sort by end
        }
        sort(jobs.begin(), jobs.end()); // sorts by end then start

        int count = 0;
        int last_end = INT_MIN; // use normal min
        for (auto &p : jobs) {
            int end = p.first;
            int start = p.second;
            if (start >= last_end) {
                ++count;
                last_end = end;
            }
        }
        cout << count << '\n';
    }

    return 0;
}
