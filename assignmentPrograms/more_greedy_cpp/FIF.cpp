#include <iostream>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <set>
#include <limits>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    if (!(cin >> T)) return 0;
    const int INF = numeric_limits<int>::max() / 2;
    while (T--) {
        int k, n;
        cin >> k >> n;
        vector<int> a(n);
        for (int i = 0; i < n; ++i) cin >> a[i];

        unordered_map<int, vector<int>> pos;
        pos.reserve(n * 2);
        for (int i = 0; i < n; ++i) pos[a[i]].push_back(i);

        unordered_map<int,int> ptr;
        ptr.reserve(pos.size()*2);
        for (auto &p : pos) ptr[p.first] = 0;

        unordered_set<int> inCache;
        inCache.reserve(k*2);
        unordered_map<int,int> curNext;
        curNext.reserve(k*2);
        // set of (nextIndex, page) ordered ascending by nextIndex; evict the largest nextIndex (rbegin)
        set<pair<int,int>> S;

        long long faults = 0;
        for (int i = 0; i < n; ++i) {
            int page = a[i];
            // advance pointer for this occurrence and compute next occurrence
            ptr[page]++;
            int nextIdx = (ptr[page] < static_cast<int>(pos[page].size())) ? pos[page][ptr[page]] : INF;

            if (inCache.find(page) != inCache.end()) {
                // update its next occurrence in the set
                int oldNext = curNext[page];
                S.erase({oldNext, page});
                curNext[page] = nextIdx;
                S.insert({nextIdx, page});
            } else {
                // page fault
                faults++;
                if ((int)inCache.size() < k) {
                    // simply insert
                    inCache.insert(page);
                    curNext[page] = nextIdx;
                    S.insert({nextIdx, page});
                } else {
                    if (k > 0) {
                        // evict the page with furthest next occurrence
                        auto it = prev(S.end());
                        int evictPage = it->second;
                        S.erase(it);
                        inCache.erase(evictPage);
                        curNext.erase(evictPage);
                        // insert new page
                        inCache.insert(page);
                        curNext[page] = nextIdx;
                        S.insert({nextIdx, page});
                    }
                }
            }
        }

        cout << faults << '\n';
    }
    return 0;
}
