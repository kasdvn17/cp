#include <bits/stdc++.h>
#define int long long
#define pii pair<int, int>
#define fi first
#define se second
#define MAXX 300005
using namespace std;

struct D {
    int dis, fir, sec;
};

struct PAR {
    int x, y, d;
};

int n, m, t, q, res;
int xphat[MAXX], sz[MAXX];
pair<int, int> par[MAXX]; // par no - join khi noa
vector<vector<int>> h;
vector<pair<int, int>> thoidiem[MAXX];
vector<D> edges;

int cord(int x, int y) {
    return (x - 1) * m + y;
}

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

void add(int x1, int y1, int x2, int y2) {
    int z = abs(h[x1][y1] - h[x2][y2]);
    edges.push_back({z, cord(x1, y1), cord(x2, y2)});
}

void solve() {
    for(int i = 1; i <= n; i++)
        for(int j = 1; j <= m; j++) {
            if(i > 1) add(i - 1, j, i, j);
            if(j > 1) add(i, j - 1, i, j);
            par[cord(i, j)] = {cord(i, j), 0};
            sz[cord(i, j)] = 1;
        }
    sort(edges.begin(), edges.end(), cmp);
    for(auto [d, u, v] : edges)
        join(u, v, d);
    for(int i = 1; i <= n; i++)
        for(int j = 1; j <= m; j++) {
            int uv = cord(i, j);
            if(!xphat[uv])
                continue;
            int cantim = uv, dd = 0;
            while(cantim != par[cantim].first && sz[cantim] < t)
                dd = par[cantim].second, cantim = par[cantim].first;
            auto idx = lower_bound(thoidiem[cantim].begin(), thoidiem[cantim].end(), make_pair(dd, 0ll)) - thoidiem[cantim].begin();
            int l = idx, r = thoidiem[cantim].size() - 1, ans = l;
            // cout << i << " " << j << " " << cantim << " " << ans << " " << thoidiem[cantim][ans].first << " " << thoidiem[cantim][ans].second << "\n";
            while(l <= r) {
                int mid = (l + r) >> 1;
                if(thoidiem[cantim][mid].second >= t)
                    ans = mid, r = mid - 1;
                else
                    l = mid + 1;
            }
            res += thoidiem[cantim][ans].first * xphat[uv];
        }
    cout << res;
}

void read() {
    cin >> n >> m >> t >> q;
    h.resize(n + 1, vector<int>(m + 1, 0));
    for(int i = 1; i <= n; i++)
        for(int j = 1; j <= m; j++)
            cin >> h[i][j];
    for(int i = 1; i <= q; i++) {
        int x, y;
        cin >> x >> y;
        x++, y++;
        xphat[cord(x, y)]++;
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}