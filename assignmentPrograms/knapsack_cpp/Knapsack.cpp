#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	int instances;
	if (!(cin >> instances)) return 0;

	while (instances--) {
		int n, W;
		cin >> n >> W;

		vector<int> wt(n);
		vector<long long> val(n);
		for (int i = 0; i < n; ++i) {
			cin >> wt[i] >> val[i];
		}

		vector<long long> dp(W + 1, 0);

		for (int i = 0; i < n; ++i) {
			int w = wt[i];
			long long v = val[i];
			if (w > W) continue; // can't take this item
			for (int j = W; j >= w; --j) {
				dp[j] = max(dp[j], dp[j - w] + v);
			}
		}

		cout << dp[W] << '\n';
	}

	return 0;
}

