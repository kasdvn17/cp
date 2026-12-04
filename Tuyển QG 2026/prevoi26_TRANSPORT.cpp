#include <bits/stdc++.h>
#define MAXX 100005
using namespace std;

struct E
{
    int u, v;
};

int n, m, deg[MAXX];
vector<int> path[MAXX];
E edges[MAXX];
pair<int, int> queries[MAXX];

namespace sub3
{
    int root = 0, cnt[MAXX];

    bool check()
    {
        for (int i = 1; i <= n; i++)
            if (deg[i] == n - 1)
                return true;
        return false;
    }

    void solve()
    {
        // cout << "hello\n";
        for (int i = 1; i <= n; i++)
            if (deg[i] == n - 1)
            {
                root = i;
                break;
            }
        vector<pair<int, int>> vec;
        for (int i = 1; i <= m; i++)
        {
            auto [u, v] = queries[i];
            if (u != root)
                cnt[u]++;
            if (v != root)
                cnt[v]++;
        }
        for (int i = 1; i <= n; i++)
            vec.push_back({cnt[i], i});
        sort(vec.begin(), vec.end(), greater<pair<int, int>>());
        // toi uu nhat la noi 1 voi thang lon nhat => 2 dua no toi uu
        int v1 = vec[0].first, v2 = vec[1].first;
        cout << max(v2, (v1 + 1) / 2);
    }
}

namespace sub12
{
    int pf[MAXX];

    bool check()
    {
        if (n > 20)
            return false;
        if (deg[1] != 1 || deg[n] != 1)
            return false;
        if (path[1][0] != 2 || path[n][0] != n - 1)
            return false;
        for (int i = 2; i < n; i++)
        {
            if (deg[i] != 2)
                return false;
            int v1 = min(path[i][0], path[i][1]), v2 = max(path[i][0], path[i][1]);
            if (v1 != i - 1 || v2 != i + 1)
                return false;
        }
        return true;
    }

    bool check_bs(int tar)
    {
        for (int u = 1; u <= n; u++)
            for (int v = u + 1; v < n; v++)
            {
                for (int i = 1; i <= n; i++)
                    pf[i] = 0;
                int used = 0;
                for (int i = 1; i <= m; i++)
                {
                    if (used < tar && queries[i].first <= u && queries[i].second >= v)
                    {
                        // di qua cau moi luon
                        used++;
                        // cau tu 1 den 2 co chi so la 2
                        pf[queries[i].first + 1]++;
                        pf[u + 1]--;
                        // cau tu v => queries[i].second
                        pf[v + 1]++;
                        pf[queries[i].second + 1]--;
                    }
                    else
                    {
                        pf[queries[i].first + 1]++;
                        pf[queries[i].second + 1]--;
                    }
                }
                for (int i = 1; i <= n; i++)
                    pf[i] += pf[i - 1];
                int broken = false;
                for (int i = 1; i <= n; i++)
                    if (pf[i] > tar)
                    {
                        broken = true;
                        break;
                    }
                if (!broken)
                    return true;
            }
        return false;
    }

    void solve()
    {
        int l = 1, r = m, ans = 1;
        while (l <= r)
        {
            int mid = (l + r) >> 1;
            if (check_bs(mid))
                ans = mid, r = mid - 1;
            else
                l = mid + 1;
        }
        cout << ans;
    }
}

void solve()
{
    if (sub12::check())
        sub12::solve();
    else if (sub3::check())
        sub3::solve();
    else
        sub3::solve();
}

void read()
{
    cin >> n >> m;
    for (int i = 1; i < n; i++)
    {
        int u, v;
        cin >> u >> v;
        path[u].push_back(v);
        path[v].push_back(u);
        deg[u]++, deg[v]++;
    }
    for (int i = 1; i <= m; i++)
    {
        int u, v;
        cin >> u >> v;
        if (u > v)
            swap(u, v);
        queries[i] = {u, v};
    }
}

void file()
{
    if (fopen("TRANSPORT.INP", "r"))
    {
        freopen("TRANSPORT.INP", "r", stdin);
        freopen("TRANSPORT.OUT", "w", stdout);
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