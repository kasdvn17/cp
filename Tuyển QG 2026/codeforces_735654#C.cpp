#include <bits/stdc++.h>
#define MAXX 4000002
#define MAX3 200005
#define MAX2 2002
using namespace std;

struct E {
    int u, v, w;
};

const int dx[4] = {1, -1, 0, 0}, dy[4] = {0, 0, -1, 1};
const int vx[2] = {1, 0}, vy[2] = {0, 1};

int n, m, p, q, nha[MAX3];
int par[MAXX], sz[MAXX];
int L[MAX3], R[MAX3], ans[MAX3], mid[MAX3];
pair<int, int> d[MAXX], revcord[MAXX], queries[MAXX];
char s[MAX2][MAX2];
queue<pair<int, int>> bfs; // dinh do
vector<E> edges;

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

int cord(int x, int y) {
    return (x - 1) * m + y;
}

bool cmp(E x, E y) {
    return x.w < y.w;
}

void solve() {
    for(int i = 1; i <= n; i++)
        for(int j = 1; j <= m; j++) {
            int uv = cord(i, j);
            d[uv] = {-1, -1};
            revcord[uv] = {i, j};
        }
    for(int i = 1; i <= p; i++) {
        d[nha[i]] = {0, i};
        pair<int, int> rc = revcord[nha[i]];
        bfs.push(rc);
    }
    while(bfs.size()) {
        auto [x, y] = bfs.front();
        bfs.pop();
        for(int k = 0; k < 4; k++) {
            int nx = x + dx[k], ny = y + dy[k];
            if(nx < 1 || nx > n || ny < 1 || ny > m)
                continue;
            if(s[nx][ny] == '#')
                continue;
            if(d[cord(nx, ny)].first != -1)
                continue;
            d[cord(nx, ny)] = d[cord(x, y)];
            d[cord(nx, ny)].first++;
            bfs.push({nx, ny});
        }
    }
    for(int i = 1; i <= n; i++)
        for(int j = 1; j <= m; j++) {
            int uvf = cord(i, j);
            if(s[i][j] == '#' || d[uvf].second == -1)
                continue;
            for(int k = 0; k < 2; k++) {
                int nx = i + vx[k], ny = j + vy[k];
                if(nx < 1 || nx > n || ny < 1 || ny > m)
                    continue;
                if(s[nx][ny] == '#')
                    continue;
                int uvs = cord(nx, ny);
                if(d[uvs].second == -1 || d[uvf].second == d[uvs].second)
                    continue;
                edges.push_back({d[uvf].second, d[uvs].second, d[uvf].first + d[uvs].first});
            }
        }
    sort(edges.begin(), edges.end(), cmp);
    for(int i = 1; i <= q; i++)
        L[i] = 0, R[i] = MAXX - 2, ans[i] = -1;
    // for(auto [u, v, w] : edges)
    //     cout << u << " " << v << " " << w << "\n";
    while(true) {
        bool processing = false;
        vector<pair<int, int>> processes;
        for(int i = 1; i <= q; i++) {
            if(L[i] > R[i])
                continue;
            mid[i] = (L[i] + R[i]) >> 1;
            processing = true;
            processes.push_back({mid[i], i});
        }
        if(!processing)
            break;
        sort(processes.begin(), processes.end());
        for(int i = 1; i <= p; i++)
            par[i] = i, sz[i] = 1;
        int cur = 0;
        for(auto [dis, idx] : processes) {
            while(cur < edges.size() && edges[cur].w <= dis)
                join(edges[cur].u, edges[cur].v), cur++;
            if(find_set(queries[idx].first) == find_set(queries[idx].second))
                ans[idx] = dis, R[idx] = dis - 1;
            else
                L[idx] = dis + 1;
        }
    }
    for(int i = 1; i <= q; i++)
        cout << ans[i] << "\n";
}

void read() {
    cin >> n >> m >> p >> q;
    for(int i = 1; i <= n; i++) {
        string str;
        cin >> str;
        for(int j = 1; j <= m; j++)
            s[i][j] = str[j - 1];
    }
    for(int i = 1; i <= p; i++) {
        int u, v;
        cin >> u >> v;
        nha[i] = cord(u, v);
    }
    for(int i = 1; i <= q; i++) {
        int u, v;
        cin >> u >> v;
        queries[i] = {u, v};
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}