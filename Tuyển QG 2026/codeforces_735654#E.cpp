#include <bits/stdc++.h>
#define MAXX 300002
#define MAX1 1002
#define MAX2 10002
using namespace std;

struct E {
    int u, v, w, idx;
};

struct DSU {
    int par[MAX1], sz[MAX1];

    int find_set(int u) {
        if(u == par[u])
            return u;
        return par[u] = find_set(par[u]);
    }

    void init(int n) {
        for(int i = 1; i <= n; i++)
            par[i] = i, sz[i] = 1;
    }

    bool connected(int u, int v) {
        return find_set(u) == find_set(v);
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
} dsu[MAX2];

int n, m, k, res[MAXX];
E edges[MAXX];

bool cmp(E x, E y) {
    return x.w > y.w;
}

void solve() {
    for(int i = 1; i <= k; i++)
        dsu[i].init(n);
    sort(edges + 1, edges + m + 1, cmp);
    for(int i = 1; i <= m; i++) {
        auto [u, v, w, idx] = edges[i];
        int l = 1, r = k, ans = 0;
        while(l <= r) {
            int mid = (l + r) >> 1;
            if(!dsu[mid].connected(u, v))
                ans = mid, r = mid - 1;
            else
                l = mid + 1;
        }
        if(ans)
            dsu[ans].join(u, v);
        res[idx] = ans;
    }
    for(int i = 1; i <= m; i++)
        cout << res[i] << "\n";
}

void read() {
    cin >> n >> m >> k;
    for(int i = 1; i <= m; i++)
        cin >> edges[i].u >> edges[i].v >> edges[i].w, edges[i].idx = i;
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}