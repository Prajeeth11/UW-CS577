#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <limits>
using namespace std;

struct Edge {
	int to;
	int rev;
	int cap;
	Edge(int _to, int _rev, int _cap) : to(_to), rev(_rev), cap(_cap) {}
};

struct Dinic {
	int N;
	vector<vector<Edge>> G;
	vector<int> level, it;

	Dinic(int n=0) { init(n); }
	void init(int n) {
		N = n;
		G.assign(N, {});
		level.assign(N, -1);
		it.assign(N, 0);
	}

	void addEdge(int u, int v, int c) {
		G[u].emplace_back(v, (int)G[v].size(), c);
		G[v].emplace_back(u, (int)G[u].size()-1, 0);
	}

	bool bfs(int s, int t) {
		fill(level.begin(), level.end(), -1);
		queue<int> q;
		level[s] = 0;
		q.push(s);
		while(!q.empty()) {
			int u = q.front(); q.pop();
			for(const Edge &e : G[u]) {
				if(e.cap > 0 && level[e.to] < 0) {
					level[e.to] = level[u] + 1;
					q.push(e.to);
				}
			}
		}
		return level[t] >= 0;
	}

	int dfs(int u, int t, int f) {
		if(u == t) return f;
		for(int &i = it[u]; i < (int)G[u].size(); ++i) {
			Edge &e = G[u][i];
			if(e.cap > 0 && level[e.to] == level[u] + 1) {
				int got = dfs(e.to, t, min(f, e.cap));
				if(got > 0) {
					e.cap -= got;
					G[e.to][e.rev].cap += got;
					return got;
				}
			}
		}
		return 0;
	}

	int maxflow(int s, int t) {
		int flow = 0;
		const int INF = 1e9;
		while(bfs(s,t)) {
			fill(it.begin(), it.end(), 0);
			while(true) {
				int f = dfs(s,t,INF);
				if(f == 0) break;
				flow += f;
			}
		}
		return flow;
	}
};

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	int T;
	if(!(cin >> T)) return 0;
	while(T--) {
		int m, n, q;
		cin >> m >> n >> q;
		// node layout: 0 = source, 1..m = A, m+1..m+n = B, m+n+1 = sink
		int S = 0;
		int Aoff = 1;
		int Boff = Aoff + m;
		int Tnode = Boff + n;
		int N = Tnode + 1;

		Dinic dinic(N);

		for(int i = 0; i < m; ++i) dinic.addEdge(S, Aoff + i, 1);
		for(int j = 0; j < n; ++j) dinic.addEdge(Boff + j, Tnode, 1);

		for(int e = 0; e < q; ++e) {
			int i, j; // 1-based
			cin >> i >> j;
			if(i < 1 || i > m || j < 1 || j > n) continue;
			dinic.addEdge(Aoff + (i-1), Boff + (j-1), 1);
		}

		int flow = dinic.maxflow(S, Tnode);
		bool perfect = (m == n && flow == m);
		cout << flow << ' ' << (perfect ? 'Y' : 'N') << '\n';
	}

	return 0;
}

