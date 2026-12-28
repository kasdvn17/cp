#include <bits/stdc++.h>
#define int long long
#define MAXX 1002
using namespace std;

struct E {
    int u, v, w;
};

bool cmp(E x, E y) {
    return x.w < y.w;
}

int n, m, k;
vector<pair<int, int>> path[MAXX];
E edges[MAXX];

namespace sub2 {
    int ans[MAXX];
    int par[MAXX], sz[MAXX];
    bool chosen[MAXX];

    int find_set(int u) {
        if(u == par[u])
            return u;
        return par[u] = find_set(par[u]);
    }

    void join(int u, int v) {
        u = find_set(u);
        v = find_set(v);
        if(u == v)
            return;
        if(sz[u] > sz[v])
            swap(u, v);
        par[u] = v;
        sz[v] += sz[u];
    }

    void process() {
        for(int i = 1; i <= n; i++)
            par[i] = i, sz[i] = 1;
        int cost = 0;
        for(int i = 1; i <= m; i++) {
            if(edges[i].u >= k && !chosen[edges[i].u]) continue;
            if(edges[i].v >= k && !chosen[edges[i].v]) continue;
            if(find_set(edges[i].u) == find_set(edges[i].v)) continue;
            join(edges[i].u, edges[i].v);
            cost += edges[i].w;
        }
        for(int i = 1; i < k; i++)
            if(find_set(i) != find_set(1)) return;
        for(int j = k; j <= n; j++)
            if(chosen[j] && find_set(j) == find_set(1)) ans[j] = min(ans[j], cost);
    }

    void bt(int idx) {
        if(idx == n + 1) {
            process();
            return;
        }

        chosen[idx] = false;
        bt(idx + 1);
        chosen[idx] = true;
        bt(idx + 1);
    }

    bool check() {
        return n - k <= 10;
    }

    void solve() {
        sort(edges + 1, edges + m + 1, cmp);
        for(int i = 1; i <= n; i++)
            ans[i] = 1e18;
        bt(k);
        for(int i = k; i <= n; i++)
            cout << ans[i] << "\n";
    }
}

namespace sub1 {
    int dp[MAXX][2 * MAXX];

    bool check() {
        return k <= 10;
    }

    void solve() {
        int T = k - 1;
        for(int i = 1; i <= n; i++)
            for(int j = 0; j < (1 << T); j++)
                dp[i][j] = 1e18;
        for(int i = 1; i < k; i++)
            dp[i][1 << (i - 1)] = 0;
        for(int mask = 1; mask < (1 << T); mask++) {
            for(int v = 1; v <= n; v++)
                for(int sub = (mask - 1) & mask; sub > 0; sub = (sub - 1) & mask)
                    if (sub < (mask ^ sub))
                        if (dp[v][sub] < 1e18 && dp[v][mask ^ sub] < 1e18)
                            dp[v][mask] = min(dp[v][mask], dp[v][sub] + dp[v][mask ^ sub]);
            priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
            for(int v = 1; v <= n; v++)
                if(dp[v][mask] < 1e18) pq.push({dp[v][mask], v});
            while(pq.size()) {
                auto [kc, dinh] = pq.top();
                pq.pop();
                if(kc > dp[dinh][mask])
                    continue;
                for(auto [v, w] : path[dinh]) {
                    if(dp[v][mask] > kc + w) {
                        dp[v][mask] = kc + w;
                        pq.push({dp[v][mask], v});
                    }
                }
            }
        }
        for(int i = k; i <= n; i++)
            cout << dp[i][(1 << T) - 1] << "\n";
    }
}

void solve() {
    if(sub1::check()) sub1::solve();
    else if(sub2::check()) sub2::solve();
}

void read() {
    cin >> n >> m >> k;
    for(int i = 1; i <= m; i++) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
        path[edges[i].u].push_back({edges[i].v, edges[i].w});
        path[edges[i].v].push_back({edges[i].u, edges[i].w});
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}