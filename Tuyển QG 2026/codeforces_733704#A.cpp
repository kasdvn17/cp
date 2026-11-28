#include <bits/stdc++.h>
#define int long long
#define MAXX 200005
using namespace std;

struct E {
    int u, v, w;
};

int n, m, cauu[MAXX], ans[MAXX], d1[MAXX], dn[MAXX];
int tim, low[MAXX], num[MAXX];
E edges[MAXX];
vector<pair<int, int>> path[MAXX];
vector<pair<int, int>> path2[MAXX];
priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

void dfs(int x, int p) {
    int child = 0;
    low[x] = num[x] = ++tim;
    for(auto [v, idx] : path2[x]) {
        if(v == p)
            continue;
        if(!num[v]) {
            dfs(v, x);
            low[x] = min(low[x], low[v]);
            if(low[v] == num[v])
                cauu[idx] = true;
        } else
            low[x] = min(low[x], num[v]);
    }
}

void dijkstra(int x, int d[MAXX]) {
    for(int i = 1; i <= n; i++)
        d[i] = 1e18;
    d[x] = 0;
    pq.push({d[x], x});
    while(pq.size()) {
        auto [kc, dinh] = pq.top();
        pq.pop();
        if(kc > d[dinh])
            continue;
        for(auto [v, idx] : path[dinh])
            if(kc + edges[idx].w < d[v]) {
                d[v] = kc + edges[idx].w;
                pq.push({d[v], v});
            }
    }
}

void solve() {
    dijkstra(1, d1);
    dijkstra(n, dn);
    for(int i = 1; i <= m; i++) {
        auto [u, v, w] = edges[i];
        if(d1[u] + dn[v] + w == dn[1] || d1[v] + dn[u] + w == dn[1]) {
            path2[u].push_back({v, i});
            path2[v].push_back({u, i});
        }
        // if(d1[u] + w == d1[v] || d1[v] + w == d1[u]) {
        //     path2[u].push_back({v, i});
        //     path2[v].push_back({u, i});
        //     // cout << u << " " << v << "\n";
        // }
    }
    for(int i = 1; i <= n; i++)
        if(!num[i])
            dfs(i, 0);
    for(int i = 1; i <= m; i++) {
        auto [u, v, w] = edges[i];
        if(cauu[i])
            ans[i] = 1;
    }
    for(int i = 1; i <= m; i++)
        if(ans[i]) cout << "Yes\n";
        else cout << "No\n";
}

void read() {
    cin >> n >> m;
    for(int i = 1; i <= m; i++) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
        path[edges[i].u].push_back({edges[i].v, i});
        path[edges[i].v].push_back({edges[i].u, i});
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}