
#include <bits/stdc++.h>
#define ll long long
#define MAXX 500005
#define MOD 1022071997
using namespace std;

const ll MXA = 4611686018427387903;

struct Q
{
    string type;
    int l, r;
    ll x;
};

int n, q, o[MAXX];
ll c[MAXX];
Q queries[MAXX];

int conv(string x)
{
    if (x == "OR")
        return 1;
    else if (x == "XOR")
        return 2;
    else if (x == "AND")
        return 3;
    return 0;
}

namespace sub1
{
    bool check()
    {
        return n <= 5000 && q <= 5000;
    }

    void solve()
    {
        for (int i = 1; i <= q; i++)
        {
            string type = queries[i].type;
            int l = queries[i].l, r = queries[i].r;
            ll x = queries[i].x;
            if (type == "OPT")
            {
                for (int i = l; i <= r; i++)
                    o[i] = x;
            }
            else if (type == "VAL")
            {
                for (int i = l; i <= r; i++)
                    c[i] = x;
            }
            else
            {
                for (int i = l; i <= r; i++)
                {
                    if (o[i] == 1)
                        x |= c[i];
                    else if (o[i] == 2)
                        x ^= c[i];
                    else if (o[i] == 3)
                        x &= c[i];
                }
                cout << x % MOD << "\n";
            }
        }
    }
}

namespace sub5
{
    ll seg[4 * MAXX], lazy[4 * MAXX];
    int gopt;

    ll merge(int x, int y)
    {
        if (gopt == 1)
            return x | y;
        if (gopt == 2)
            return x ^ y;
        if (gopt == 3)
            return x & y;
    }

    bool check()
    {
        for (int i = 2; i <= n; i++)
            if (o[i] != o[i - 1])
                return false;
        for (int i = 1; i <= q; i++)
            if (queries[i].type == "OPT")
                return false;
        return true;
    }

    void fix(int idx, int l, int r)
    {
        if (lazy[idx] == -1)
            return;
        if (gopt != 2)
        {
            seg[idx] = lazy[idx];
        }
        else
        {
            if ((r - l + 1) % 2 == 0)
                seg[idx] = 0;
            else
                seg[idx] = lazy[idx];
        }
        if (l != r)
        {
            lazy[2 * idx] = lazy[idx];
            lazy[2 * idx + 1] = lazy[idx];
        }
        lazy[idx] = -1;
    }

    void build(int idx, int l, int r)
    {
        if (l == r)
        {
            seg[idx] = c[l];
            return;
        }
        int mid = (l + r) >> 1;
        build(2 * idx, l, mid);
        build(2 * idx + 1, mid + 1, r);
        seg[idx] = merge(seg[2 * idx], seg[2 * idx + 1]);
    }

    void update(int idx, int l, int r, int s, int e, ll x)
    {
        fix(idx, l, r);
        if (l > e || r < s)
            return;
        if (l >= s && r <= e)
        {
            lazy[idx] = x;
            fix(idx, l, r);
            return;
        }
        int mid = (l + r) >> 1;
        update(2 * idx, l, mid, s, e, x);
        update(2 * idx + 1, mid + 1, r, s, e, x);
        seg[idx] = merge(seg[2 * idx], seg[2 * idx + 1]);
    }

    ll query(int idx, int l, int r, int s, int e)
    {
        fix(idx, l, r);
        if (l > e || r < s)
        {
            if (gopt == 3)
                return MXA;
            else
                return 0;
        }
        if (l >= s && r <= e)
            return seg[idx];
        int mid = (l + r) >> 1;
        return merge(query(2 * idx, l, mid, s, e), query(2 * idx + 1, mid + 1, r, s, e));
    }

    void solve()
    {
        gopt = o[1];
        build(1, 1, n);
        memset(lazy, -1, sizeof(lazy));
        for (int i = 1; i <= q; i++)
        {
            string type = queries[i].type;
            int l = queries[i].l, r = queries[i].r;
            ll x = queries[i].x;
            if (type == "VAL")
                update(1, 1, n, l, r, x);
            else if (type == "GET")
            {
                ll vv = query(1, 1, n, l, r);
                vv = merge(x, vv);
                cout << vv % MOD << "\n";
            }
        }
    }
}

namespace sub234
{
    int nxt[300][22][2];
    int cntand[300];
    const int BSIZE = 225;

    int get(int idx)
    {
        return (idx + BSIZE - 1) / BSIZE;
    }

    bool check()
    {
        for (int i = 1; i <= q; i++)
            if (queries[i].type != "GET")
                return false;
        return true;
    }

    void solve()
    {
        for (int i = 1; i <= BSIZE; i++)
            for (int j = 19; j >= 0; j--)
                nxt[i][j][0] = 0, nxt[i][j][1] = 1;
        for (int i = 1; i <= n; i++)
        {
            int idb = get(i);
            for (int j = 0; j <= 19; j++)
            {
                int z = c[i] >> j & 1;
                if (o[i] == 1)
                    nxt[idb][j][0] |= z;
                else if (o[i] == 2)
                    nxt[idb][j][0] ^= z;
                else if (o[i] == 3)
                    nxt[idb][j][0] &= z;

                if (o[i] == 1)
                    nxt[idb][j][1] |= z;
                else if (o[i] == 2)
                    nxt[idb][j][1] ^= z;
                else if (o[i] == 3)
                    nxt[idb][j][1] &= z;
            }
            cntand[idb] += (o[i] == 3);
        }
        for (int i = 1; i <= q; i++)
        {
            string type = queries[i].type;
            int l = queries[i].l, r = queries[i].r;
            ll x = queries[i].x;
            if (type == "GET")
            {
            }
            else if (type == "OPT")
            {
            }
            else if (type == "VAL")
            {
            }
        }
    }
}

void solve()
{
    if (sub1::check())
        sub1::solve();
    else if (sub5::check())
        sub5::solve();
    else if (sub234::check())
        sub234::solve();
}

void read()
{
    cin >> n >> q;
    for (int i = 1; i <= n; i++)
    {
        string t;
        cin >> t;
        o[i] = conv(t);
    }
    for (int i = 1; i <= n; i++)
        cin >> c[i];
    for (int i = 1; i <= q; i++)
    {
        string nwopt;
        cin >> queries[i].type >> queries[i].l >> queries[i].r;
        if (queries[i].type == "OPT")
        {
            cin >> nwopt;
            queries[i].x = conv(nwopt);
        }
        else if (queries[i].type == "VAL")
        {
            cin >> queries[i].x;
        }
        else
            cin >> queries[i].x;
    }
}

void file()
{
    if (fopen("XORORAND.INP", "r"))
    {
        freopen("XORORAND.INP", "r", stdin);
        freopen("XORORAND.OUT", "w", stdout);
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