#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Job {
	int start, end;
	long long weight;
};

bool compareEnd(const Job &a, const Job &b) {
	return a.end < b.end;
}

// Binary search for the last job that doesn't overlap with job[index]
int latestNonConflict(const vector<Job> &jobs, int index) {
	int low = 0, high = index - 1;
	while (low <= high) {
		int mid = (low + high) / 2;
		if (jobs[mid].end <= jobs[index].start) {
			if (mid + 1 < index && jobs[mid + 1].end <= jobs[index].start)
				low = mid + 1;
			else
				return mid;
		} else {
			high = mid - 1;
		}
	}
	return -1;
}

long long memo(int i, const vector<Job> &jobs, vector<long long> &dp) {
	if (i < 0) return 0;
	if (dp[i] != -1) return dp[i];
	int l = latestNonConflict(jobs, i);
	long long incl = jobs[i].weight + memo(l, jobs, dp);
	long long excl = memo(i - 1, jobs, dp);
	dp[i] = max(incl, excl);
	return dp[i];
}

long long weightedIntervalScheduling(vector<Job> &jobs) {
	int n = jobs.size();
	sort(jobs.begin(), jobs.end(), compareEnd);
	vector<long long> dp(n, -1);
	return memo(n - 1, jobs, dp);
}

int main() {
	int T;
	cin >> T;
	while (T--) {
		int n;
		cin >> n;
		vector<Job> jobs(n);
		for (int i = 0; i < n; ++i) {
			cin >> jobs[i].start >> jobs[i].end >> jobs[i].weight;
		}
		cout << weightedIntervalScheduling(jobs) << "\n";
	}
	return 0;
}
