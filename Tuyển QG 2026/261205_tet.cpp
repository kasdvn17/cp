#include <bits/stdc++.h>
#define int long long
#define MAXX 200005
using namespace std;

int n, q, a[MAXX], queries[MAXX], ansq[MAXX];
int par[MAXX], sz[MAXX], res[MAXX]; // so cap khac nhau
int active[MAXX];
map<int, int> cnt[MAXX];
multiset<int> ok;

int find_set(int x)
{
    if (x == par[x])
        return x;
    return par[x] = find_set(par[x]);
}

int calc(int x)
{
    return (int)(sz[x] * (sz[x] - 1) / 2) - res[x] + 1;
}

void erase(int z)
{
    ok.erase(ok.lower_bound(z));
}

void join(int u, int v)
{
    if (!active[u] || !active[v])
        return;
    u = find_set(u);
    v = find_set(v);
    if (u == v)
        return;
    if (cnt[u].size() > cnt[v].size())
        swap(u, v);
    erase(calc(u));
    erase(calc(v));
    par[u] = v;
    sz[v] += sz[u];
    for (auto [key, val] : cnt[u])
    {
        int curcnt = cnt[v][key];
        res[v] -= curcnt * (curcnt - 1) / 2;
        int nw = curcnt + val;
        res[v] += nw * (nw - 1) / 2;
        cnt[v][key] = nw;
    }
    cnt[u].clear();
    ok.insert(calc(v));
}

void solve()
{
    for (int i = 1; i <= n; i++)
        par[i] = i, sz[i] = 1, res[i] = 0, cnt[i][a[i]] = 1, ok.insert(calc(i)), active[i] = true;
    for (int i = 1; i <= q; i++)
        active[queries[i]] = false;
    for (int i = 1; i <= n; i++)
        join(i, i - 1), join(i, i + 1);
    for (int i = q; i >= 1; i--)
    {
        ansq[i] = *ok.rbegin();
        active[queries[i]] = true;
        join(queries[i], queries[i] - 1);
        join(queries[i], queries[i] + 1);
    }
    for (int i = 1; i <= q; i++)
        cout << ansq[i] << "\n";
}

void read()
{
    cin >> n >> q;
    for (int i = 1; i <= n; i++)
        cin >> a[i];
    for (int i = 1; i <= q; i++)
        cin >> queries[i];
}

void file()
{
    if (fopen("TET.INP", "r"))
    {
        freopen("TET.INP", "r", stdin);
        freopen("TET.OUT", "w", stdout);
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