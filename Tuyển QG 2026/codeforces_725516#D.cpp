#include <bits/stdc++.h>
#define MAXX 300005
using namespace std;

struct E {
    int u, v, w;
};

int n, m, k;
int nom[MAXX], mon[MAXX], curcntdb, choosen[MAXX];
int vis[MAXX], num[MAXX], low[MAXX], scc[MAXX], cntscc, timdfs;
vector<int> path[MAXX];
E edges[MAXX];
stack<int> st;

int get(int idx, int kk) { return kk == 0 ? idx : idx + curcntdb; }

void dfs(int x) {
    num[x] = low[x] = ++timdfs;
    st.push(x);
    for (int v : path[x]) {
        if (vis[v]) continue;
        if (!num[v]) { dfs(v); low[x] = min(low[x], low[v]); }
        else low[x] = min(low[x], num[v]);
    }
    if (num[x] == low[x]) {
        cntscc++;
        int z;
        do {
            z = st.top(); st.pop();
            scc[z] = cntscc; vis[z] = 1;
        } while (z != x);
    }
}

bool check(int X) {
    int V = 2 * curcntdb;
    for (int i = 1; i <= V; i++) {
        path[i].clear();
        choosen[i] = vis[i] = num[i] = low[i] = scc[i] = 0;
    }
    while (!st.empty()) st.pop();
    cntscc = timdfs = 0;
    for (int i = 1; i <= m; i++) {
        int u = edges[i].u, v = edges[i].v, w = edges[i].w;
        if (w == -1) {
            if (u == v) {
                int nu = nom[u];
                path[get(nu, 0)].push_back(get(nu, 1));
            } else {
                int nu = nom[u], nv = nom[v];
                path[get(nu, 0)].push_back(get(nv, 1));
                path[get(nv, 0)].push_back(get(nu, 1));
                path[get(nu, 1)].push_back(get(nv, 0));
                path[get(nv, 1)].push_back(get(nu, 0));
            }
        } else if (w > X) {
            if (!nom[u] && !nom[v]) return false;
            if (u == v) {
                int nu = nom[u];
                path[get(nu, 0)].push_back(get(nu, 1));
            } else if (nom[u] && nom[v]) {
                int nu = nom[u], nv = nom[v];
                path[get(nu, 0)].push_back(get(nv, 1));
                path[get(nv, 0)].push_back(get(nu, 1));
            } else if (nom[u]) {
                int nu = nom[u];
                path[get(nu, 0)].push_back(get(nu, 1));
            } else {
                int nv = nom[v];
                path[get(nv, 0)].push_back(get(nv, 1));
            }
        }
    }
    for (int i = 1; i <= V; i++)
        if (!vis[i]) dfs(i);
    for (int i = 1; i <= curcntdb; i++) {
        if (scc[get(i, 0)] == scc[get(i, 1)]) return false;
        choosen[i] = (scc[get(i, 1)] < scc[get(i, 0)]) ? 1 : 0;
    }
    return true;
}

bool cmp(E x, E y) { return x.w < y.w; }

void solve() {
    sort(edges + 1, edges + m + 1, cmp);
    curcntdb = 0;
    for (int i = 1; i <= m; i++) {
        if (edges[i].w != -1) break;
        int u = edges[i].u, v = edges[i].v;
        if (!nom[u]) { nom[u] = ++curcntdb; mon[curcntdb] = u; }
        if (!nom[v]) { nom[v] = ++curcntdb; mon[curcntdb] = v; }
    }
    int lo = 0, hi = 1e9, ans = 0;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (check(mid)) { ans = mid; hi = mid - 1; }
        else lo = mid + 1;
    }
    check(ans);
    cout << ans << "\n";
    for (int i = 1; i <= curcntdb; i++)
        if (choosen[i]) cout << mon[i] << " ";
    cout << "\n";
}

void read() {
    cin >> n >> m >> k;
    for (int i = 1; i <= m; i++) cin >> edges[i].u >> edges[i].v >> edges[i].w;
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);
    
    read();
    solve();
}