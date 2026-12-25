#include <bits/stdc++.h>
#define MAXX 100005
#define ll long long
using namespace std;

struct V
{
    int bw, price, l, r;
};

int n, k;
int seg[4 * MAXX], idxseg[MAXX];
ll d1[4 * MAXX], dn[4 * MAXX];
V ves[MAXX];
vector<pair<int, int>> path[4 * MAXX];
vector<pair<int, int>> dtn[4 * MAXX];
priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> pq;

void dijkstra(int start, ll d[4 * MAXX], vector<pair<int, int>> path[4 * MAXX])
{
    for (int i = 1; i <= 4 * n; i++)
        d[i] = 1e18;
    d[start] = 0;
    pq.push({d[start], start});
    while (pq.size())
    {
        auto [kc, dinh] = pq.top();
        pq.pop();
        if (kc > d[dinh])
            continue;
        for (auto [v, w] : path[dinh])
            if (d[dinh] + w < d[v])
            {
                d[v] = d[dinh] + w;
                pq.push({d[v], v});
            }
    }
}

void addedge(int from, int to, int w)
{
    path[from].push_back({to, w});
    dtn[to].push_back({from, w});
}

void build(int idx, int l, int r)
{
    if (l == r)
    {
        idxseg[l] = idx;
        return;
    }
    int mid = (l + r) >> 1;
    build(2 * idx, l, mid);
    build(2 * idx + 1, mid + 1, r);
    addedge(idx, 2 * idx, 0);
    addedge(idx, 2 * idx + 1, 0);
}

void update(int idx, int l, int r, int from, int s, int e, int w)
{
    if (l > e || r < s)
        return;
    if (l >= s && r <= e)
    {
        addedge(idxseg[from], idx, w);
        return;
    }
    int mid = (l + r) >> 1;
    update(2 * idx, l, mid, from, s, e, w);
    update(2 * idx + 1, mid + 1, r, from, s, e, w);
}

ll query(int idx, int l, int r, int s, int e, ll d[4 * MAXX])
{
    if (l > e || r < s)
        return 1e18;
    if (l >= s && r <= e)
        return d[idx];
    int mid = (l + r) >> 1;
    return min(query(2 * idx, l, mid, s, e, d), query(2 * idx + 1, mid + 1, r, s, e, d));
}

namespace osub
{
    void solve()
    {
        build(1, 1, n);
        for (int i = 1; i <= k; i++)
        {
            auto [bw, price, l, r] = ves[i];
            update(1, 1, n, bw, l, r, price);
        }
        dijkstra(idxseg[1], d1, path);
        dijkstra(idxseg[n], dn, dtn);
        ll initd = d1[idxseg[n]];
        bool ctdd = (d1[idxseg[n]] < 1e18);
        for (int i = 1; i <= k; i++)
        {
            if (!ctdd)
            {
                cout << "-1\n";
                continue;
            }
            auto [bw, price, l, r] = ves[i];
            ll vv = query(1, 1, n, l, r, dn);
            ll cur = d1[idxseg[bw]] + vv;
            cout << min(initd, cur) << "\n";
        }
    }
}

void solve()
{
    osub::solve();
}

void read()
{
    cin >> n >> k;
    for (int i = 1; i <= k; i++)
        cin >> ves[i].bw >> ves[i].price >> ves[i].l >> ves[i].r;
}

void file()
{
    if (fopen("BONUS.INP", "r"))
    {
        freopen("BONUS.INP", "r", stdin);
        freopen("BONUS.OUT", "w", stdout);
    }
}

signed main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    file();
    read();
    solve();
}