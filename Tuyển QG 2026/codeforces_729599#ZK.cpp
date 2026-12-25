// a
#include <bits/stdc++.h>
#define ll long long
#define MAXX 200005
#define MAXS 1000000
using namespace std;

struct Node {
    ll sum;
    int mx;
};

int n, a[MAXX], seen[MAXS + 5];
ll res;
int divs[1000];
int mx, minPrime[MAXS + 5];
Node seg[4 * MAXX];
int lazy[4 * MAXX];

Node merge(Node x, Node y) {
    return {x.sum + y.sum, max(x.mx, y.mx)};
}

void fix(int idx, int l, int r) {
    if(!lazy[idx])
        return;
    seg[idx].sum = 1ll * (r - l + 1) * lazy[idx];
    seg[idx].mx = lazy[idx];
    if(l != r) {
        lazy[2 * idx] = lazy[idx];
        lazy[2 * idx + 1] = lazy[idx];
    }
    lazy[idx] = 0;
}

// gan tu l => r la x
void assign(int idx, int l, int r, int s, int e, int x) {
    fix(idx, l, r);
    if(l > e || r < s)
        return;
    if(l >= s && r <= e) {
        lazy[idx] = x;
        fix(idx, l, r);
        return;
    }
    int mid = (l + r) >> 1;
    assign(2 * idx, l, mid, s, e, x);
    assign(2 * idx + 1, mid + 1, r, s, e, x);
    seg[idx] = merge(seg[2 * idx], seg[2 * idx + 1]);
}

Node query(int idx, int l, int r, int s, int e) {
    fix(idx, l, r);
    if(l > e || r < s)
        return {0, 0};
    if(l >= s && r <= e) return seg[idx];
    int mid = (l + r) >> 1;
    return merge(query(2 * idx, l, mid, s, e), query(2 * idx + 1, mid + 1, r, s, e));
}

// walk(1, 1, n, l, r) tim diem i xa nhat so voi r sao cho max(i, r) < cut
int walk(int idx, int l, int r, int s, int e, int cut) {
    if(l > e || r < s)
        return -1;
    fix(idx, l, r);
    if (l >= s && r <= e && seg[idx].mx < cut)
        return l;
    if (l == r) return -1;
    int mid = (l + r) >> 1;
    int v = walk(2 * idx + 1, mid + 1, r, s, e, cut);
    if (e >= mid + 1 && v != max(s, mid + 1))
        return v;
    int v2 = walk(2 * idx, l, mid, s, e, cut);
    return v2 != -1 ? v2 : v;
}

void process(int divsj) {
    int lst = seen[divsj];
    if(lst == 0) return;
    int z = walk(1, 1, n, 1, lst, divsj);
    if(z == -1) return;
    assign(1, 1, n, z, lst, divsj);
}

void solve() {
    // sieve
    for(int i = 1; i <= mx; i++)
        minPrime[i] = i;
    for(int i = 2; i * i <= mx; i++)
        if(minPrime[i] == i)
            for(int j = i * i; j <= mx; j += i)
                if(minPrime[j] == j)
                    minPrime[j] = i;
    // end sieve
    for(int i = 1; i <= n; i++) {
        int sz = 1, tmp = a[i];
        divs[sz] = 1;
        while(tmp > 1) {
            int cnt = 0, pp = minPrime[tmp], cur = 1;
            while(tmp % pp == 0) cnt++, tmp /= pp;
            int cursz = sz;
            for(int po = 1; po <= cnt; po++) {
                cur *= pp;
                for(int j = 1; j <= cursz; j++) {
                    divs[++sz] = divs[j] * cur;
                }
            }
        }
        sort(divs + 1, divs + sz + 1, greater<int>());
        int max_lst = 0;
        for (int j = 1; j <= sz; j++) {
            int d = divs[j];
            if (seen[d] > max_lst) {
                int lst = seen[d];
                max_lst = lst;
                int z = walk(1, 1, n, 1, lst, d);
                if (z != -1)
                    assign(1, 1, n, z, lst, d);
            }
            seen[d] = i;
        }
        res += query(1, 1, n, 1, n).sum;
    }
    cout << res;
}

void read() {
    cin >> n;
    for(int i = 1; i <= n; i++)
        cin >> a[i], mx = max(mx, a[i]);
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}