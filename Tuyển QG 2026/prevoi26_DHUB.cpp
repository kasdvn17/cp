#include <bits/stdc++.h>
#define int long long
#define MAXX 500005
#define MOD 1000000007
using namespace std;

struct Q
{
    char t;
    int u, v;
};

int n, q, deg[MAXX][5];
int tot2, tot3, tot4;
Q queries[MAXX];

void add(int &x, int y)
{
    if (y > MOD)
        y -= MOD;
    x += y;
    if (x > MOD)
        x -= MOD;
    if (x < 0)
        x += MOD;
}

void minuss(int &x, int y)
{
    if (y > MOD)
        y -= MOD;
    x -= y;
    if (x < 0)
        x += MOD;
}

void solve()
{
    for (int iq = 1; iq <= q; iq++)
    {
        auto [tq, u, v] = queries[iq];
        minuss(tot2, deg[u][2] + deg[v][2]);
        minuss(tot3, deg[u][3] + deg[v][3]);
        minuss(tot4, deg[u][4] + deg[v][4]);

        if (tq == '+')
            deg[u][1]++, deg[v][1]++;
        else
            deg[u][1]--, deg[v][1]--;

        deg[u][2] = (deg[u][1] * deg[u][1]) % MOD;
        deg[u][3] = (deg[u][2] * deg[u][1]) % MOD;
        deg[u][4] = (deg[u][3] * deg[u][1]) % MOD;

        deg[v][2] = (deg[v][1] * deg[v][1]) % MOD;
        deg[v][3] = (deg[v][2] * deg[v][1]) % MOD;
        deg[v][4] = (deg[v][3] * deg[v][1]) % MOD;

        add(tot2, deg[u][2] + deg[v][2]);
        add(tot3, deg[u][3] + deg[v][3]);
        add(tot4, deg[u][4] + deg[v][4]);
        if (tot2 == 0)
        {
            cout << "0 0\n";
            continue;
        }
        // D = tot2 * tot4 - tot3 * tot3
        int lft = (tot2 * tot4) % MOD, rig = (tot3 * tot3) % MOD;
        int ans = (lft - rig) % MOD;
        if (ans < 0)
            ans += MOD;
        cout << tot2 << " " << ans << "\n";
    }
}

void read()
{
    cin >> n >> q;
    for (int i = 1; i <= q; i++)
        cin >> queries[i].t >> queries[i].u >> queries[i].v;
}

void file()
{
    if (fopen("DHUB.INP", "r"))
    {
        freopen("DHUB.INP", "r", stdin);
        freopen("DHUB.OUT", "w", stdout);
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