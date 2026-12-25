#include <bits/stdc++.h>
#define int long long
#define MAXX 300005
#define MOD 1000000007
using namespace std;

struct Q
{
    int type, l, r, k;
};

int n, q, a[MAXX], b[MAXX];
Q queries[MAXX];

void add(int &x, int y)
{
    x += y;
    if (x > MOD)
        x -= MOD;
    if (x < 0)
        x += MOD;
}

namespace sub1
{
    bool check()
    {
        return n <= 3000 && q <= 3000;
    }

    void solve()
    {
        for (int _ = 1; _ <= q; _++)
        {
            auto [tq, l, r, k] = queries[_];
            if (tq == 1)
            {
                for (int i = l; i <= r; i++)
                    a[i] = a[i] + k;
            }
            else if (tq == 2)
            {
                for (int i = l; i <= r; i++)
                    b[i] = (b[i] + k) % MOD;
            }
            else if (tq == 3)
            {
                for (int i = l; i <= r; i++)
                    b[i] = (b[i] + (a[i] * k) % MOD) % MOD;
            }
            else if (tq == 4)
            {
                int mn = 1e18;
                for (int i = l; i <= r; i++)
                    mn = min(mn, a[i]);
                for (int i = l; i <= r; i++)
                    if (a[i] == mn)
                        b[i] = (b[i] + k) % MOD;
            }
            else if (tq == 5)
            {
                int sm = 0;
                for (int i = l; i <= r; i++)
                    sm = (sm + a[i]) % MOD;
                cout << sm << "\n";
            }
            else if (tq == 6)
            {
                int sm = 0;
                for (int i = l; i <= r; i++)
                    sm = (sm + b[i]) % MOD;
                cout << sm << "\n";
            }
            // cout << "check a[i]: ";
            // for (int i = 1; i <= n; i++)
            //     cout << a[i] << " ";
            // cout << "\ncheck b[i]: ";
            // for (int i = 1; i <= n; i++)
            //     cout << b[i] << " ";
            // cout << "\n";
        }
    }
};

// namespace sub234
// {
//     int segA[4 * MAXX], segB[4 * MAXX], lazyA[4 * MAXX];
//     int lazy1[4 * MAXX], lazy2[4 * MAXX];

//     void fixA(int idx, int l, int r)
//     {
//         if (!lazyA[idx])
//             return;
//         add(segA[idx], (lazyA[idx] * (r - l + 1)) % MOD);
//         if (l != r)
//         {
//             lazyA[2 * idx] += lazyA[idx];
//             lazyA[2 * idx + 1] += lazyA[idx];
//         }
//         lazyA[idx] = 0;
//     }

//     void updateA(int idx, int l, int r, int s, int e, int k)
//     {
//         fixA(idx, l, r);
//         if (l > e || r < s)
//             return;
//         if (l > e || r < s)
//             return;
//         if (l >= s && r <= e)
//         {
//             lazyA[idx] += k;
//             fixA(idx, l, r);
//             return;
//         }
//         int mid = (l + r) >> 1;
//     }

//     int queryA(int idx)
//     {
//         int sm = 0;
//         while (idx > 0)
//         {
//             add(sm, bitA[idx]);
//             idx -= idx & (-idx);
//         }
//         return sm;
//     }

//     void fixB(int idx, int l, int r)
//     {
//         if (lazy1[idx])
//         {
//             int z = (lazy1[idx] * (r - l + 1)) % MOD;
//             add(segB[idx], z);
//             if (l != r)
//             {
//                 add(lazy1[2 * idx], lazy1[idx]);
//                 add(lazy1[2 * idx + 1], lazy1[idx]);
//             }
//             lazy1[idx] = 0;
//         }
//         if (lazy2[idx])
//         {
//             int tot = queryA(r) - queryA(l - 1);
//             if (tot < 0)
//                 tot += MOD;
//             tot = (tot * lazy2[idx]) % MOD;
//             add(segB[idx], tot);
//             if (l != r)
//             {
//                 add(lazy2[2 * idx], lazy2[idx]);
//                 add(lazy2[2 * idx + 1], lazy2[idx]);
//             }
//             lazy2[idx] = 0;
//         }
//     }

//     void update1(int idx, int l, int r, int s, int e, int k)
//     {
//         fixB(idx, l, r);
//         if (l > e || r < s)
//             return;
//         if (l >= s && r <= e)
//         {
//             lazy1[idx] += k;
//             fixB(idx, l, r);
//             return;
//         }
//         int mid = (l + r) >> 1;
//         update1(2 * idx, l, mid, s, e, k);
//         update1(2 * idx + 1, mid + 1, r, s, e, k);
//         segB[idx] = (segB[2 * idx] + segB[2 * idx + 1]) % MOD;
//     }

//     void update2(int idx, int l, int r, int s, int e, int k)
//     {
//         fixB(idx, l, r);
//         if (l > e || r < s)
//             return;
//         if (l >= s && r <= e)
//         {
//             lazy2[idx] += k;
//             fixB(idx, l, r);
//             return;
//         }
//         int mid = (l + r) >> 1;
//         update1(2 * idx, l, mid, s, e, k);
//         update1(2 * idx + 1, mid + 1, r, s, e, k);
//         segB[idx] = (segB[2 * idx] + segB[2 * idx + 1]) % MOD;
//     }

//     int queryB(int idx, int l, int r, int s, int e)
//     {
//         fixB(idx, l, r);
//         if (l > e || r < s)
//             return 0;
//         if (l >= s && r <= e)
//             return segB[idx];
//         int mid = (l + r) >> 1;
//         return (queryB(2 * idx, l, mid, s, e) + queryB(2 * idx + 1, mid + 1, r, s, e)) % MOD;
//     }

//     bool check()
//     {
//         for (int i = 1; i <= n; i++)
//             if (queries[i].type == 4)
//                 return false;
//         return true;
//     }

//     void solve()
//     {
//         buildA(1, 1, n);
//         buildB(1, 1, n);
//         for (int _ = 1; _ <= q; _++)
//         {
//             auto [tq, l, r, k] = queries[_];
//             if (tq == 1)
//             {
//                 // can thuc hien query lai B
//                 queryB(1, 1, n, 1, n);
//                 updateA(1, 1, n, l, r, k);
//             }
//             else if (tq == 2)
//             {
//                 update1(1, 1, n, l, r, k);
//             }
//             else if (tq == 3)
//             {
//                 update2(1, 1, n, l, r, k);
//             }
//             else if (tq == 5)
//             {
//                 int v = (queryA(r) - queryA(l - 1)) % MOD;
//                 if (v < 0)
//                     v += MOD;
//                 cout << v << "\n";
//             }
//             else if (tq == 6)
//             {
//                 cout << queryB(1, 1, n, l, r) << "\n";
//             }
//         }
//     }
// }

namespace sub2
{
    int segA[4 * MAXX], segB[4 * MAXX], lazyA[4 * MAXX], lazyB[4 * MAXX];

    void fix(int idx, int l, int r, int seg[4 * MAXX], int lazy[4 * MAXX])
    {
        if (!lazy[idx])
            return;
        add(seg[idx], (lazy[idx] * (r - l + 1)) % MOD);
        if (l != r)
        {
            add(lazy[2 * idx], lazy[idx]);
            add(lazy[2 * idx + 1], lazy[idx]);
        }
        lazy[idx] = 0;
    }

    void build(int idx, int l, int r, int seg[4 * MAXX], int val[MAXX])
    {
        if (l == r)
        {
            seg[idx] = val[l];
            return;
        }
        int mid = (l + r) >> 1;
        build(2 * idx, l, mid, seg, val);
        build(2 * idx + 1, mid + 1, r, seg, val);
        seg[idx] = (seg[2 * idx] + seg[2 * idx + 1]) % MOD;
    }

    void update(int idx, int l, int r, int s, int e, int val, int seg[4 * MAXX], int lazy[4 * MAXX])
    {
        fix(idx, l, r, seg, lazy);
        if (l > e || r < s)
            return;
        if (l >= s && r <= e)
        {
            add(lazy[idx], val);
            fix(idx, l, r, seg, lazy);
            return;
        }
        int mid = (l + r) >> 1;
        update(2 * idx, l, mid, s, e, val, seg, lazy);
        update(2 * idx + 1, mid + 1, r, s, e, val, seg, lazy);
        seg[idx] = (seg[2 * idx] + seg[2 * idx + 1]) % MOD;
    }

    int query(int idx, int l, int r, int s, int e, int seg[4 * MAXX], int lazy[4 * MAXX])
    {
        fix(idx, l, r, seg, lazy);
        if (l > e || r < s)
            return 0;
        if (l >= s && r <= e)
            return seg[idx];
        int mid = (l + r) >> 1;
        return (query(2 * idx, l, mid, s, e, seg, lazy) + query(2 * idx + 1, mid + 1, r, s, e, seg, lazy)) % MOD;
    }

    bool check()
    {
        for (int i = 1; i <= q; i++)
            if (queries[i].type == 3 || queries[i].type == 4)
                return false;
        return true;
    }

    void solve()
    {
        build(1, 1, n, segA, a);
        build(1, 1, n, segB, b);
        for (int iq = 1; iq <= q; iq++)
        {
            auto [tq, l, r, k] = queries[iq];
            if (tq == 1)
                update(1, 1, n, l, r, k, segA, lazyA);
            else if (tq == 2)
                update(1, 1, n, l, r, k, segB, lazyB);
            else if (tq == 5)
                cout << query(1, 1, n, l, r, segA, lazyA) << "\n";
            else if (tq == 6)
                cout << query(1, 1, n, l, r, segB, lazyB) << "\n";
        }
    }
};

namespace sub3
{
    int pfA[MAXX], pfB[MAXX];
    int addedA = 0, addedB = 0, addedK = 0;

    bool check()
    {
        for (int i = 1; i <= q; i++)
        {
            if (queries[i].type == 4)
                return false;
            if (queries[i].type <= 3 && (queries[i].l != 1 || queries[i].r != n))
                return false;
        }
        return true;
    }

    void solve()
    {
        for (int i = 1; i <= n; i++)
        {
            pfA[i] = (pfA[i - 1] + a[i]) % MOD;
            pfB[i] = (pfB[i - 1] + b[i]) % MOD;
        }
        for (int _ = 1; _ <= q; _++)
        {
            auto [tq, l, r, k] = queries[_];
            if (tq == 1)
                add(addedA, k);
            else if (tq == 2)
                add(addedB, k);
            else if (tq == 3)
            {
                add(addedK, k);
                add(addedB, (addedA * k) % MOD);
            }
            else if (tq == 5)
            {
                int z = (pfA[r] - pfA[l - 1]) % MOD;
                if (z < 0)
                    z += MOD;
                add(z, (addedA * (r - l + 1)) % MOD);
                cout << z << "\n";
            }
            else if (tq == 6)
            {
                int z = (pfB[r] - pfB[l - 1]) % MOD;
                int vv = (pfA[r] - pfA[l - 1]) % MOD;
                if (z < 0)
                    z += MOD;
                if (vv < 0)
                    vv += MOD;
                add(z, (addedB * (r - l + 1)) % MOD);
                add(z, (vv * addedK) % MOD);
                cout << z << "\n";
            }
        }
    }
}

void solve()
{
    if (sub1::check())
        sub1::solve();
    else if (sub2::check())
        sub2::solve();
    else if (sub3::check())
        sub3::solve();
    else
        sub1::solve();
}

void read()
{
    cin >> n >> q;
    for (int i = 1; i <= n; i++)
        cin >> a[i];
    for (int i = 1; i <= n; i++)
        cin >> b[i];
    for (int i = 1; i <= q; i++)
    {
        cin >> queries[i].type >> queries[i].l >> queries[i].r;
        if (queries[i].type < 5)
            cin >> queries[i].k;
        else
            queries[i].k = 0;
    }
}

void file()
{
    if (fopen("DSDAI.INP", "r"))
    {
        freopen("DSDAI.INP", "r", stdin);
        freopen("DSDAI.OUT", "w", stdout);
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