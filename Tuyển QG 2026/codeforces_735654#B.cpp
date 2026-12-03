#include <bits/stdc++.h>
#define int long long
#define pii pair<int, int>
#define fi first
#define se second
#define MAXX 400005
using namespace std;

struct D {
    int dis, fir, sec;
};

int n, m, q, res, sz[MAXX];
pair<int, int> par[MAXX]; // par no - join khi noa
vector<pair<int, int>> thoidiem[MAXX];
vector<D> edges;

bool cmp(D x, D y) {
    return x.dis < y.dis;
}

int find_set(int x) {
    while(x != par[x].first)
        x = par[x].first;
    return x;
}

void join(int u, int v, int d) {
    u = find_set(u);
    v = find_set(v);
    if(u == v)
        return;
    if(sz[u] > sz[v])
        swap(u, v);
    par[u] = {v, d};
    sz[v] += sz[u];
    thoidiem[v].push_back({d, sz[v]});
}

void solve() {
    sort(edges.begin(), edges.end(), cmp);
    for(int i = 1; i <= n; i++)
        par[i] = {i, 0}, sz[i] = 1, thoidiem[i].push_back({i, 0});
    for(auto [d, u, v] : edges)
        join(u, v, d);
    while(q--) {
        int x, t;
        cin >> x >> t;
        t++;
        int cantim = x, dd = 0;
        while(cantim != par[cantim].first && sz[cantim] < t)
            dd = par[cantim].second, cantim = par[cantim].first;
        auto idx = lower_bound(thoidiem[cantim].begin(), thoidiem[cantim].end(), make_pair(dd, 0ll)) - thoidiem[cantim].begin();
        int l = idx, r = thoidiem[cantim].size() - 1, ans = l;
        while(l <= r) {
            int mid = (l + r) >> 1;
            if(thoidiem[cantim][mid].second >= t)
                ans = mid, r = mid - 1;
            else
                l = mid + 1;
        }
        cout << thoidiem[cantim][ans].first << "\n";
    }
}

void read() {
    cin >> n >> m >> q;
    for(int i = 1; i <= m; i++) {
        int u, v, d;
        cin >> u >> v >> d;
        edges.push_back({d, u, v});
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}