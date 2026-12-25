#include <bits/stdc++.h>
#define MAXX 200005
using namespace std;

int n, m, res, a[MAXX];
int h[MAXX], removed[MAXX];
vector<int> lacha[MAXX];
vector<pair<int, int>> lacon[MAXX];
vector<int> path[MAXX];
set<pair<int, int>> sets[MAXX];

void dfs(int u, int p) {
    h[u] = h[p] + 1;
    for(auto v : path[u])
        if(v != p)
            dfs(v, u);
}

void dfs2(int u, int p) {
    for (auto [c, eid] : lacon[u])
        sets[u].insert({h[c], eid});
    for (auto v : path[u]) {
        if (v == p) continue;
        dfs2(v, u);
        if (sets[v].size() > sets[u].size())
            swap(sets[u], sets[v]);
        for (auto item : sets[v])
            sets[u].insert(item);
        sets[v].clear();
    }
    while (sets[u].size() > a[u]) {
        auto [cha, eid] = *sets[u].begin();
        removed[eid] = true;
        res++;
        sets[u].erase(sets[u].begin());
    }
    for (auto eid : lacha[u])
        if (!removed[eid])
            sets[u].erase({h[u], eid});
}

void solve() {
    dfs(1, 0);
    dfs2(1, 0);
    cout << res;
}

void read() {
    cin >> n >> m;
    for(int i = 2; i <= n; i++) {
        int p;
        cin >> p;
        path[p].push_back(i);
        path[i].push_back(p);
    }
    for(int i = 1; i <= n; i++)
        cin >> a[i];
    for(int i = 1; i <= m; i++) {
        int u, v;
        cin >> u >> v;
        lacha[v].push_back(i);
        lacon[u].push_back({v, i});
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}