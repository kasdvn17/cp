#include <bits/stdc++.h>
#define MAXX 100005
#define MBSIZE 320
using namespace std;

struct E {
    int u, v, c;
};

int n, m, q, BSIZE = 320, ans[MAXX];
int par[MAXX], sz[MAXX];
int rev[MBSIZE][MAXX];
E edges[MAXX];
pair<int, int> queries[MAXX];
vector<int> hev;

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

bool cmp(E x, E y) {
    return x.c < y.c;
}

void solve() {
    sort(edges + 1, edges + m + 1, cmp);
    // for(int i = 1; i <= m; i++)
        // cout << "c: " << edges[i].u << " " << edges[i].v << " " << edges[i].c << "\n";
    int l = 1;
    while(l <= m) {
        int r = l;
        while(r <= m && edges[r].c == edges[l].c)
            r++;
        r--;
        for(int j = l; j <= r; j++) {
            auto [u, v, _] = edges[j];
            if(!par[u]) par[u] = u, sz[u] = 1;
            if(!par[v]) par[v] = v, sz[v] = 1;
            join(u, v);
        }
        if(r - l + 1 <= BSIZE) {
            for(int i = 1; i <= q; i++)
                if(par[queries[i].first] != 0 && par[queries[i].second] != 0 && find_set(queries[i].first) == find_set(queries[i].second))
                    ans[i]++;
        } else {
            for(int j = l; j <= r; j++) {
                auto [u, v, c] = edges[j];
                rev[c][u] = find_set(u);
                rev[c][v] = find_set(v);
            }
            hev.push_back(edges[l].c);
        }
        // reset
        for(int j = l; j <= r; j++) {
            auto [u, v, _] = edges[j];
            par[u] = 0;
            par[v] = 0;
            sz[u] = sz[v] = 1;
        }
        l = r + 1;
    }
    for(int i = 1; i <= q; i++) {
        auto [u, v] = queries[i];
        for(auto xx : hev)
            if(rev[xx][u] != 0 && rev[xx][u] == rev[xx][v])
                ans[i]++;
        cout << ans[i] << "\n";
    }
}

void read() {
    cin >> n >> m;
    for(int i = 1; i <= m; i++)
        cin >> edges[i].u >> edges[i].v >> edges[i].c;
    cin >> q;
    for(int i = 1; i <= q; i++)
        cin >> queries[i].first >> queries[i].second;
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}