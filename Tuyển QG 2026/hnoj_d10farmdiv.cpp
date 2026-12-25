#include <bits/stdc++.h>
#define MAXX 300005
using namespace std;

int n, m, cnt;
int par[MAXX], sz[MAXX];

int find_set(int x) {
    if(x == par[x])
        return x;
    return par[x] = find_set(par[x]);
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

void solve() {

}

void read() {
    cin >> n >> m;
    for(int i = 1; i <= n; i++)
        par[i] = i, sz[i] = 1;
    for(int i = 1; i <= m; i++) {
        int u, v;
        cin >> u >> v;
        if(find_set(u) == find_set(v))
            cnt++;
        else
            join(u, v);
        cout << cnt << "\n";
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}