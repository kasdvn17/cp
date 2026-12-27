#include <bits/stdc++.h>
#define int long long
#define MAXX 200002
using namespace std;

int n, m;
pair<int, int> par[MAXX]; // dai dien - time
int sz[MAXX];
int t, u, v;

int find_set(int x, int lim)
{
    if (par[x].first == x)
        return x;
    if (par[x].second > lim)
        return x;
    return find_set(par[x].first, lim);
}

void join(int u, int v, int time)
{
    u = find_set(u, m + 1), v = find_set(v, m + 1);
    if (sz[u] > sz[v])
        swap(u, v);
    if (u == v)
        return;
    par[u] = {v, time}, sz[v] += sz[u];
}

bool check(int time, int u, int v)
{
    u = find_set(u, time), v = find_set(v, time);
    if (u == v)
        return true;
    return false;
}

void solve(int time)
{
    if (t == 1)
        join(u, v, time);
    else
    {
        int l = 1, r = time, ans = -1;
        while (l <= r)
        {
            int mid = (l + r) / 2;
            if (check(mid, u, v))
                ans = mid, r = mid - 1;
            else
                l = mid + 1;
        }
        cout << ans << "\n";
    }
}
signed main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);

    cin >> n >> m;
    for (int i = 1; i <= n; i++)
        par[i] = {i, 0}, sz[i] = 1;
    for (int i = 1; i <= m; i++)
    {
        cin >> t >> u >> v;
        solve(i);
    }
}
