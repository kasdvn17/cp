#include <bits/stdc++.h>
#define int long long
#define MAXX 100005
using namespace std;

int n, curtime, a[MAXX];
int res[MAXX];
// cur par - join khi nao
pair<int, int> par[MAXX];
int sz[MAXX];
vector<pair<int, int>> changes[MAXX];
pair<int, int> edges[MAXX];

bool cmp(pair<int, int> x, pair<int, int> y) {
    return min(a[x.first], a[x.second]) > min(a[y.first], a[y.second]);
}

int find_set(int x) {
    while(x != par[x].first)
        x = par[x].first;
    return x;
}

void join(int u, int v, int w) {
    u = find_set(u);
    v = find_set(v);
    if(u == v)
        return;
    if(sz[u] > sz[v])
        swap(u, v);
    changes[v].push_back({curtime, w * sz[u]});
    changes[u].push_back({curtime, w * sz[v]});
    // nhung thang add < curtime moi co change
    par[u] = {v, curtime};
    sz[v] += sz[u];
}

void solve() {
    sort(edges + 1, edges + n, cmp);
    for(int i = 1; i <= n; i++)
        par[i] = {i, 0}, sz[i] = 1;
    for(int i = 1; i < n; i++) {
        curtime++;
        join(edges[i].first, edges[i].second, min(a[edges[i].first], a[edges[i].second]));
    }
    for(int i = 1; i <= n; i++)
        for(int j = changes[i].size() - 2; j >= 0; j--)
            changes[i][j].second += changes[i][j + 1].second;
    for(int i = 1; i <= n; i++) {
        int tot = 0;
        int cur = i, tim = 0;
        while(cur != par[cur].first) {
            // for(auto [x, y] : changes[cur])
                // if(tim < x) tot += y;
            auto v = upper_bound(changes[cur].begin(), changes[cur].end(), make_pair(tim + 1, -1ll));
            if(v != changes[cur].end())
                tot += v->second;
            tim = par[cur].second;
            cur = par[cur].first;
        }
        auto v = upper_bound(changes[cur].begin(), changes[cur].end(), make_pair(tim + 1, -1ll));
            if(v != changes[cur].end())
                tot += v->second;
        cout << tot + a[i] << " ";
    }
}

void read() {
    cin >> n;
    for(int i = 2; i <= n; i++) {
        int p;
        cin >> p;
        edges[i - 1] = {p, i};
    }
    for(int i = 1; i <= n; i++)
        cin >> a[i];
}

void file() {
    if(fopen("TASK.INP", "r")) {
        freopen("TASK.INP", "r", stdin);
        freopen("TASK.OUT", "w", stdout);
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    file();
    read();
    solve();
}