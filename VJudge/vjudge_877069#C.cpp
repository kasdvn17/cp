#include <bits/stdc++.h>
#define int long long
#define MAXX 100005
using namespace std;

// white 0 black 1
int n, q, col[MAXX], cmau[MAXX];
int par[MAXX];
vector<int> path[MAXX];

void dfs(int u, int p) {
    cmau[u] = 1;
    par[u] = p;
    for(auto v : path[u])
        if(v != p)
            dfs(v, u), cmau[u] += cmau[v];
}

void solve() {
    for(int i = 1; i <= n; i++)
        col[i] = 1;
    dfs(1, 0);
    cin >> q;
    while(q--) {
        int t, u;
        cin >> t >> u;
        if(t == 0) {
            int ini = col[u];
            while(par[u] != 0 && col[par[u]] == ini)
                u = par[u];
            cout << cmau[u] << "\n";
        } else {
            int ini = col[u], tmp = u, vv = cmau[u];
            while(tmp != 0 && col[tmp] == ini)
                cmau[tmp] -= vv, tmp = par[tmp];
            col[u] = !col[u];
            cmau[u] = 1;
            for(auto v : path[u])
                if(v != par[u] && col[v] == col[u]) cmau[u] += cmau[v];
            tmp = par[u];
            while(tmp != 0 && col[tmp] == col[u])
                cmau[tmp] += cmau[u], tmp = par[tmp];
        }
    }
    // while(q--) {
        
    // }
}

void read() {
    cin >> n;
    for(int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        path[u].push_back(v);
        path[v].push_back(u);
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}