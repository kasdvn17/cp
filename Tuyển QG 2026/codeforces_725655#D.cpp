#include <bits/stdc++.h>
#define MAXX 200005
#define int long long
using namespace std;

struct T {
    int child[2];
};

int n, k, res, a[MAXX], h[MAXX];
int sp[20][MAXX], numm[MAXX * 32], sztrie;
T trie[MAXX * 32];

void reset() {
    for(int i = 0; i <= sztrie; i++) {
        trie[i].child[0] = trie[i].child[1] = 0;
        numm[i] = 0;
    }
    sztrie = 0;
}

int query(int l, int r) {
    int lg = __lg(r - l + 1);
    return min(sp[lg][l], sp[lg][r - (1 << lg) + 1]);
}

int queryMin(int x) {
    int cur = 0, construct = 0;
    for(int k = 31; k >= 0; k--) {
        int bit = x >> k & 1;
        if(trie[cur].child[bit]) {
            cur = trie[cur].child[bit];
        }
        else {
            cur = trie[cur].child[!bit];
            construct |= 1 << k;
        }
    }
    return construct;
}

int queryMax(int x) {
    int cur = 0, construct = 0;
    for(int k = 31; k >= 0; k--) {
        int bit = x >> k & 1;
        if(trie[cur].child[!bit]) {
            cur = trie[cur].child[!bit];
            construct |= 1 << k;
        } else {
            cur = trie[cur].child[bit];
        }
    }
    return construct;
}

void add(int x) {
    int cur = 0;
    for(int k = 31; k >= 0; k--) {
        int bit = x >> k & 1;
        if(!trie[cur].child[bit])
            trie[cur].child[bit] = ++sztrie;
        cur = trie[cur].child[bit];
        numm[cur]++;
    }
}

void dnc(int l, int r) {
    if(l >= r)
        return;
    int mid = (l + r) >> 1;
    int point = mid + 1;
    reset();
    for(int i = mid; i >= l; i--) {
        int mnn = query(i, mid);
        while(point <= r && query(mid + 1, point) >= mnn) {
            add(a[point]);
            point++;
        }
        if(point == mid + 1)
            continue;
        if(mnn < 0) {
            int qur = queryMin(a[i]);
            res = max(res, mnn * (qur - k));
        } else {
            int qur = queryMax(a[i]);
            res = max(res, mnn * (qur - k));
        }
    }
    reset();
    point = mid;
    for(int i = mid + 1; i <= r; i++) {
        int mnn = query(mid + 1, i);
        while(point >= l && query(point, mid) >= mnn) {
            add(a[point]);
            point--;
        }
        if(point == mid)
            continue;
        if(mnn < 0) {
            int qur = queryMin(a[i]);
            res = max(res, mnn * (qur - k));
        } else {
            int qur = queryMax(a[i]);
            res = max(res, mnn * (qur - k));
        }
    }
    dnc(l, mid);
    dnc(mid + 1, r);
}

void solve() {
    res = -1e18;
    for(int i = 1; i <= n; i++)
        sp[0][i] = h[i];
    for(int lg = 1; lg < 20; lg++)
        for(int i = 1; i + (1 << lg) - 1 <= n; i++)
            sp[lg][i] = min(sp[lg - 1][i], sp[lg - 1][i + (1 << (lg - 1))]);
    dnc(1, n);
    cout << res << "\n";
}

void read() {
    cin >> n >> k;
    for(int i = 1; i <= n; i++)
        cin >> h[i];
    for(int i = 1; i <= n; i++)
        cin >> a[i];
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    int t;
    cin >> t;
    while(t--) {
        read();
        solve();
    }
}