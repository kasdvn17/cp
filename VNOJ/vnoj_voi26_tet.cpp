#include <bits/stdc++.h>
#define ll long long
#define MAXX 200005
using namespace std;

int n, q, a[MAXX], queries[MAXX];
int par[MAXX], sz[MAXX]; // so cap khac nhau
ll ansq[MAXX], res[MAXX];
int active[MAXX];
unordered_map<int, int> cnt[MAXX];
priority_queue<ll> ok, okdel;

int find_set(int x)
{
    if (x == par[x])
        return x;
    return par[x] = find_set(par[x]);
}

ll calc(int x)
{
    return (1ll * sz[x] * (sz[x] - 1) / 2) - res[x] + 1;
}

void erase(ll z)
{
    okdel.push(z);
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
        res[v] -= 1ll * curcnt * (curcnt - 1) / 2;
        int nw = curcnt + val;
        res[v] += 1ll * nw * (nw - 1) / 2;
        cnt[v][key] = nw;
    }
    cnt[u].clear();
    ok.push(calc(v));
}

void solve()
{
    for (int i = 1; i <= n; i++)
        par[i] = i, sz[i] = 1, res[i] = 0, cnt[i][a[i]] = 1, ok.push(calc(i)), active[i] = true;
    for (int i = 1; i <= q; i++) {
        active[queries[i]] = false;
        erase(calc(queries[i]));
    }
    for (int i = 1; i <= n; i++)
        join(i, i - 1), join(i, i + 1);
    for (int i = q; i >= 1; i--)
    {
        while(ok.size() && okdel.size() && ok.top() == okdel.top())
            ok.pop(), okdel.pop();
        ansq[i] = ok.top();
        active[queries[i]] = true;
        ok.push(calc(queries[i]));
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

void file() {
    if(fopen("TET.INP", "r")) {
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