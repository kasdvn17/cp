#include <bits/stdc++.h>
#define int long long
#define tiii pair<int, int>
#define MAXX 200005
using namespace std;

struct E {
    int u, v, w;
};

int n, m, d[MAXX], ts[MAXX], indeg[MAXX];
vector<pair<int, int>> path[MAXX], adj[MAXX];
priority_queue<tiii, vector<tiii>, greater<tiii>> pq;

void solve() {
    for(int i = 1; i <= n; i++)
        d[i] = ts[i] = 1e18;
    d[1] = ts[1] = 0;
    pq.push({0, 1});
    while(pq.size()) {
        auto [sbnn, dinh] = pq.top();
        pq.pop();
        if(d[dinh] != sbnn)
            continue;
        for(auto [v, w] : path[dinh]) {
            int sb = sbnn + (int)(dinh < v);
            if(d[v] <= sb)
                continue;
            d[v] = sb;
            pq.push({sb, v});
        }
    }
    cout << d[n] << " ";
    for(int i = 1; i <= n; i++) {
        for(auto [v, w] : path[i]) {
            int zz = d[i] + (int)(v > i);
            if(zz != d[v])
                continue;
            adj[i].push_back({v, w});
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
            ts[v] = min(ts[v], ts[z] + w);
        }
    }
    cout << ts[n] << "\n";
}

void read() {
    cin >> n >> m;
    for(int i = 1; i <= n; i++) {
        path[i].clear();
        adj[i].clear();
        indeg[i] = 0;
    }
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