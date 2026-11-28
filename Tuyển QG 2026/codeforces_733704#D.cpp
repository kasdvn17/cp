#include <bits/stdc++.h>
#define int long long
#define MAXX 200005
using namespace std;

struct E {
	int v, c, a;
};

int n, m, d[MAXX];
int summ[MAXX], mn[MAXX];
vector<E> path[MAXX];
priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

bool cmp(E x, E y) { return x.c < y.c; }

void solve() {
	for (int i = 1; i <= n; i++)
		d[i] = 1e18;
	d[1] = 0;
	pq.push({d[1], 1});
	while (pq.size()) {
		int kc = pq.top().first, dinh = pq.top().second;
		pq.pop();
		if (kc > d[dinh])
			continue;
        for(auto [v, c, a] : path[dinh])
            summ[c] = 0, mn[c] = 1e18;
        for(auto [v, c, a] : path[dinh])
            summ[c] += a;
        for(auto [v, c, a] : path[dinh])
            mn[c] = min(mn[c], d[v] + summ[c]);
		for (auto [v, c, a] : path[dinh]) {
            int kcc = min({mn[c] - a, d[dinh] + a, d[dinh] + summ[c] - a});
            if(d[v] > kcc) {
                d[v] = kcc;
                pq.push({d[v], v});
            }
		}
	}
	if (d[n] >= 1e18)
		cout << -1;
	else
		cout << d[n];
}

void read() {
	cin >> n >> m;
	for (int i = 1; i <= m; i++) {
		int u, v, c, a;
		cin >> u >> v >> c >> a;
		path[u].push_back({v, c, a});
		path[v].push_back({u, c, a});
	}
}

void file() {
	if (fopen("CAR.INP", "r")) {
		freopen("CAR.INP", "r", stdin);
		freopen("CAR.OUT", "w", stdout);
	}
}

signed main() {
	ios_base::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);

	file();
	read();
	solve();
}
