#include <bits/stdc++.h>
#define int long long
#define MAXX 200005
using namespace std;

struct KP {
    int l, r, a, b;
};

struct S {
    int p, q;
};

bool cmp(KP x, KP y) {
    return x.r < y.r;
}

int n, m, dp[MAXX];
int segA[4 * MAXX], segB[4 * MAXX];
int lazyA[4 * MAXX], lazyB[4 * MAXX];
int pfp[MAXX], pfq[MAXX];
S a[MAXX];
KP phat[MAXX];

pair<int, int> tot(int l, int r) {
    int raa = 0, rbb = 0;
    for(int i = 1; i <= m; i++)
        if(phat[i].l >= l && phat[i].r <= r)
            raa += phat[i].a, rbb += phat[i].b;
    return {raa, rbb};
}

void fix(int idx, int l, int r) {
    if(lazyA[idx]) {
        segA[idx] += lazyA[idx];
        if(l != r) {
            lazyA[2 * idx] += lazyA[idx];
            lazyA[2 * idx + 1] += lazyA[idx];
        }
        lazyA[idx] = 0;
    }
    if(lazyB[idx]) {
        segB[idx] += lazyB[idx];
        if(l != r) {
            lazyB[2 * idx] += lazyB[idx];
            lazyB[2 * idx + 1] += lazyB[idx];
        }
        lazyB[idx] = 0;
    }
}

void updateA(int idx, int l, int r, int s, int e, int val) {
    fix(idx, l, r);
    if(l > e || r < s)
        return;
    if(l >= s && r <= e) {
        lazyA[idx] += val;
        fix(idx, l, r);
        return;
    }
    int mid = (l + r) >> 1;
    updateA(2 * idx, l, mid, s, e, val);
    updateA(2 * idx + 1, mid + 1, r, s, e, val);
    segA[idx] = min(segA[2 * idx], segA[2 * idx + 1]);
}

void updateB(int idx, int l, int r, int s, int e, int val) {
    fix(idx, l, r);
    if(l > e || r < s)
        return;
    if(l >= s && r <= e) {
        lazyB[idx] += val;
        fix(idx, l, r);
        return;
    }
    int mid = (l + r) >> 1;
    updateB(2 * idx, l, mid, s, e, val);
    updateB(2 * idx + 1, mid + 1, r, s, e, val);
    segB[idx] = min(segB[2 * idx], segB[2 * idx + 1]);
}

int queryA(int idx, int l, int r, int s, int e) {
    fix(idx, l, r);
    if(l > e || r < s)
        return 1e9;
    if(l >= s && r <= e)
        return segA[idx];
    int mid = (l + r) >> 1;
    return min(queryA(2 * idx, l, mid, s, e), queryA(2 * idx + 1, mid + 1, r, s, e));
}

int queryB(int idx, int l, int r, int s, int e) {
    fix(idx, l, r);
    if(l > e || r < s)
        return 1e9;
    if(l >= s && r <= e)
        return segB[idx];
    int mid = (l + r) >> 1;
    return min(queryB(2 * idx, l, mid, s, e), queryB(2 * idx + 1, mid + 1, r, s, e));
}

void solve() {
    for(int i = 1; i <= 4 * n; i++)
        segA[i] = segB[i] = 1e9, lazyA[i] = lazyB[i] = 0;
    sort(phat + 1, phat + m + 1, cmp);
    int tot2 = 0;
    for(int i = 1; i <= m; i++)
        tot2 += phat[i].a + phat[i].b;
    for(int i = 1; i <= n; i++) {
        pfp[i] = pfp[i - 1] + a[i].p;
        pfq[i] = pfq[i - 1] + a[i].q;
        dp[i] = 1e18;
    }
    // for(int i = 1; i <= n; i++) {
    //     for(int j = 1; j <= i; j++) {
    //         pair<int, int> x = tot(j, i);
    //         int v1 = dp[j - 1] + pfp[i] - pfp[j - 1] - x.second;
    //         int v2 = dp[j - 1] + pfq[i] - pfq[j - 1] - x.first;
    //         dp[i] = min({dp[i], v1, v2});
    //     }
    // }
    int idx = 1;
    updateA(1, 0, n, 0, 0, -1e9);
    updateB(1, 0, n, 0, 0, -1e9);
    for(int i = 1; i <= n; i++) {
        int tota = 0, totb = 0;
        while(idx <= m && phat[idx].r == i) {
            int l = phat[idx].l, a = phat[idx].a, b = phat[idx].b;
            tota += a;
            totb += b;
            idx++;
            // cap nhat cac doan tu l - 1 den i la -a hoac -b
            updateA(1, 0, n, 0, l - 1, -b);
            updateB(1, 0, n, 0, l - 1, -a);
        }
        int v1 = queryA(1, 0, n, 0, i - 1) + pfp[i];
        int v2 = queryB(1, 0, n, 0, i - 1) + pfq[i];
        dp[i] = min(v1, v2);
        updateA(1, 0, n, i, i, -1e9 + dp[i] - pfp[i]); // da tru -b -a o for r
        updateB(1, 0, n, i, i, -1e9 + dp[i] - pfq[i]);
    }
    cout << tot2 + dp[n] << "\n";
}

void read() {
    cin >> n >> m;
    for(int i = 1; i <= n; i++)
        cin >> a[i].p >> a[i].q;
    for(int i = 1; i <= m; i++)
        cin >> phat[i].l >> phat[i].r >> phat[i].a >> phat[i].b;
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

/*

chọn 1 số đoạn và fill tất cả = 1, chọn 1 số đoạn và fill tất cả = 0
=> kq: sigma(a + b) - sigma(a) (với các đoạn fill tất cả = 1) - sigma(b) (với các đoạn fill tất cả = 0)
sort các đoạn theo r

dp[i]: xét đến thành phố i và tổng bị trừ lớn nhất
for i từ 1 đến n
for j từ 1 đến i:
min 1: dp[j - 1] + prefix_q[i] - prefix_q[j - 1] + tot_black(j + 1, i)
min 2: dp[j - 1] + prefix_p[i] - prefix_p[j - 1] + tot_white(j + 1, i)
*/