#include <bits/stdc++.h>
#define int long long
#define MAXX 200005
using namespace std;

int n, m, indeg[MAXX];
vector<tuple<int, int, int>> path[MAXX];
vector<pair<int, int>> adj[MAXX];
int d[MAXX], ts[MAXX];
priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

void solve() {
    for(int i = 1; i <= n; i++)
        d[i] = 1e18;
    d[1] = 0;
    pq.push({0, 1});
    while(pq.size()) {
        auto [kc, dinh] = pq.top();
        pq.pop();
        if(kc != d[dinh]) continue;
        for(auto [v, l, c] : path[dinh]) {
            if(kc + l >= d[v])
                continue;
            d[v] = kc + l;
            pq.push({d[v], v});
        }
    }
    if(d[n] >= 1e18) {
        cout << -1;
        return;
    }
    for(int i = 1; i <= n; i++) {
        for(auto [v, l, c] : path[i]) {
            int zz = d[i] + l;
            if(zz != d[v])
                continue;
            adj[i].push_back({v, c});
            indeg[v]++;
        }
    }
    queue<int> q;
    for(int i = 1; i <= n; i++)
        if(indeg[i] == 0)
            q.push(i);
    while(q.size()) {
        int z = q.front();
        q.pop();
        for(auto [v, w] : adj[z]) {
            indeg[v]--;
            if(indeg[v] == 0)
                q.push(v);
            ts[v] = max(ts[v], ts[z] + w);
        }
    }
    cout << d[n] << " " << ts[n] << "\n";
}

void read() {
    cin >> n >> m;
    for(int i = 1; i <= m; i++) {
        int u, v, l, c;
        cin >> u >> v >> l >> c;
        path[u].push_back({v, l, c});
        path[v].push_back({u, l, c});
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}