#include <bits/stdc++.h>
#define int long long
#define MAXX 200005
#define MOD 998244353
using namespace std;

int n, m, k;
int d[MAXX];
vector<pair<int, int>> path[MAXX];

void solve() {
    for(int i = 1; i <= n; i++)
        d[i] = 1e18;
    d[1] = 0;
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
}

void read() {
    cin >> n >> m >> k;
    for(int i = 1; i <= n; i++)
        path[i].clear();
    for(int i = 1; i <= m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        path[u].push_back({v, w});
        path[v].push_back({u, w});
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    int t;
    cin >> t;
    while(t--) {
        read();
        solve();
    }
}