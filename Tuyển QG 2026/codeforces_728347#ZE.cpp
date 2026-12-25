#include <bits/stdc++.h>
#define int long long
#define MAXX 200005
#define MOD 998244353
using namespace std;

int n, m, k, vis[MAXX], ans[MAXX];
vector<pair<int, int>> path[MAXX];

void solve() {
    for (int i = 1; i <= n; i++)
        vis[i] = 0, ans[i] = -1;
    vector<int> init;
    queue<int> q;
    q.push(1);
    vis[1] = 1;
    ans[1] = 0;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        init.push_back(u);
        for (auto [v, w] : path[u]) {
            if (w == 0 && !vis[v]) {
                vis[v] = 1;
                ans[v] = 0;
                q.push(v);
            }
        }
    }
    queue<vector<int>> q2;
    q2.push(init);
    while (!q2.empty()) {
        vector<int> gr = q2.front();
        q2.pop();
        vector<pair<int, int>> edges;
        for (auto u : gr)
            for (auto [v, w] : path[u])
                if (!vis[v])
                    edges.push_back({w, v});
        sort(edges.begin(), edges.end());
        int i = 0;
        while(i < edges.size()) {
            int w = edges[i].first;
            vector<int> cur;
            while (i < edges.size() && edges[i].first == w) {
                int v = edges[i].second;
                if (!vis[v]) {
                    vis[v] = 1;
                    ans[v] = (ans[gr[0]] * (k % MOD) + (w % MOD)) % MOD;
                    cur.push_back(v);
                }
                i++;
            }
            if (!cur.empty())
                q2.push(cur);
        }
    }
    for (int i = 1; i <= n; i++)
        cout << ans[i] << " ";
    cout << "\n";
}

void read() {
    cin >> n >> m >> k;
    for (int i = 1; i <= n; i++)
        path[i].clear();
    for (int i = 1; i <= m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        path[u].push_back({v, w});
        path[v].push_back({u, w});
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);

    int t;
    cin >> t;
    while (t--) {
        read();
        solve();
    }
}