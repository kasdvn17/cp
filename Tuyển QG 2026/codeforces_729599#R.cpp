#include <bits/stdc++.h>
#define int long long
#define MAXX 200005
using namespace std;

const int INF = 2e18;

int n, L, U, W, D;
int h[MAXX], w[MAXX], a[MAXX], b[MAXX];
int pf[MAXX], dp[MAXX];
int seg[4 * MAXX];
int stmx[20][MAXX], stmn[20][MAXX];

void build(int idx, int l, int r) {
    seg[idx] = INF;
    if(l == r)
        return;
    int mid = (l + r) >> 1;
    build(2 * idx, l, mid);
    build(2 * idx + 1, mid + 1, r);
}

void update(int idx, int l, int r, int pos, int val) {
    if(l > pos || r < pos)
        return;
    if(l == r) {
        seg[idx] = min(seg[idx], val);
        return;
    }
    int mid = (l + r) >> 1;
    update(2 * idx, l, mid, pos, val);
    update(2 * idx + 1, mid + 1, r, pos, val);
    seg[idx] = min(seg[2 * idx], seg[2 * idx + 1]);
}

int query(int idx, int l, int r, int s, int e) {
    if(s > e || l > e || r < s)
        return INF;
    if(l >= s && r <= e)
        return seg[idx];
    int mid = (l + r) >> 1;
    return min(query(2 * idx, l, mid, s, e), query(2 * idx + 1, mid + 1, r, s, e));
}

void build_st() {
    for(int i = 1; i <= n; i++) {
        stmx[0][i] = h[i];
        stmn[0][i] = h[i];
    }
    for(int k = 1; k < 20; k++)
        for(int i = 1; i + (1 << k) - 1 <= n; i++) {
            stmx[k][i] = max(stmx[k - 1][i], stmx[k - 1][i + (1 << (k - 1))]);
            stmn[k][i] = min(stmn[k - 1][i], stmn[k - 1][i + (1 << (k - 1))]);
        }
}

int get(int l, int r) {
    int k = __lg(r - l + 1);
    int mx = max(stmx[k][l], stmx[k][r - (1ll << k) + 1]);
    int mn = min(stmn[k][l], stmn[k][r - (1ll << k) + 1]);
    return mx - mn;
}

void solve() {
    for(int i = 1; i <= n; i++)
        pf[i] = pf[i - 1] + w[i];
    build_st();
    build(1, 1, n);
    for(int i = 0; i <= n; i++)
        dp[i] = INF;
    dp[0] = 0;
    int cur_j = 1;
    for(int i = 1; i <= n; i++) {
        int high = min(i, i - L + 1);
        while(cur_j <= high) {
            if(dp[cur_j - 1] < INF / 4)
                update(1, 1, n, cur_j, dp[cur_j - 1] + a[cur_j]);
            cur_j++;
        }
        int low = max(1ll, i - U + 1);
        if(low <= high) {
            int lo = low, hi = high, lim_h = high + 1;
            while(lo <= hi) {
                int mid = (lo + hi) >> 1;
                if(get(mid, i) <= D) {
                    lim_h = mid;
                    hi = mid - 1;
                } else {
                    lo = mid + 1;
                }
            }
            int req = pf[i] - W;
            int lo2 = low, hi2 = high, lim_w = high + 1;
            while(lo2 <= hi2) {
                int mid = (lo2 + hi2) >> 1;
                if(pf[mid - 1] >= req) {
                    lim_w = mid;
                    hi2 = mid - 1;
                } else {
                    lo2 = mid + 1;
                }
            }
            int start_j = max(lim_h, lim_w);
            if(start_j <= high) {
                int best = query(1, 1, n, start_j, high);
                if(best < INF / 4)
                    dp[i] = best + b[i];
            }
        }
    }
    if(dp[n] >= INF / 4)
        cout << "IMPOSSIBLE\n";
    else
        cout << dp[n] << '\n';
}

void read() {
    cin >> n >> L >> U >> W >> D;
    for(int i = 1; i <= n; i++)
        cin >> h[i] >> w[i] >> a[i] >> b[i];
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}