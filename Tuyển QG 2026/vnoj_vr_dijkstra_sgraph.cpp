#include <bits/stdc++.h>
#define int long long
#define MAXX 200005
using namespace std;

int n, m;
int dp[MAXX], dr[MAXX];
vector<pair<int, int>> path[MAXX], rev[MAXX];
priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

void dijkstra(int x, int d[MAXX], vector<pair<int, int>> path2[MAXX]) {
    for(int i = 1; i <= n; i++)
        d[i] = 1e18;
    d[x] = 0;
    pq.push({d[x], x});
    while(pq.size()) {
        auto [kc, dinh] = pq.top();
        pq.pop();
        if(kc != d[dinh])
            continue;
        for(auto [v, w] : path2[dinh])
            if(kc + w < d[v]) {
                d[v] = kc + w;
                pq.push({d[v], v});
            }
    }
}

void solve() {
    dijkstra(1, dp, path);
    dijkstra(1, dr, rev);
    for(int i = 2; i <= n; i++) {
        if(dp[i] + dr[i] >= 1e18) cout << "-1\n";
        else cout << dp[i] + dr[i] << "\n";
    }
}

void read() {
    cin >> n >> m;
    for(int i = 1; i <= m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        path[u].push_back({v, w});
        rev[v].push_back({u, w});
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}