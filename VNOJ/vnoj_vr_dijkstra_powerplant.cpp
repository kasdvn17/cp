#include <bits/stdc++.h>
#define int long long
#define MAXX 200005
using namespace std;

int n, m, k;
int d[MAXX];
vector<int> path[MAXX];
priority_queue<pair<int, int>> pq;

void solve() {
    for(int i = 1; i <= n; i++)
        if(d[i] > 0) pq.push({d[i], i});
    while(pq.size()) {
        auto [kc, dinh] = pq.top();
        pq.pop();
        if(kc < d[dinh])
            continue;
        for(auto v : path[dinh])
            if(kc - 1 > d[v]) {
                d[v] = kc - 1;
                if(d[v] > 0)
                    pq.push({d[v], v});
            }
    }
    for(int i = 1; i <= n; i++)
        if(d[i] != -1) cout << 1;
        else cout << 0;
}

void read() {
    cin >> n >> m >> k;
    for(int i = 1; i <= n; i++)
        d[i] = -1;
    for(int i = 1; i <= m; i++) {
        int u, v;
        cin >> u >> v;
        path[u].push_back(v);
        path[v].push_back(u);
    }
    for(int i = 1; i <= k; i++) {
        int p, r;
        cin >> p >> r;
        d[p] = max(d[p], r);
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}