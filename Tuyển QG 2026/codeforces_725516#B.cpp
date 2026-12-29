#include <bits/stdc++.h>
#define int long long
using namespace std;

int L, R, curtim, vis[20][2][2][2][1024];
pair<int, int> dp[20][2][2][2][1024];
string sl, sr;

pair<int, int> merge(pair<int, int> x, pair<int, int> y) {
    if(x.first > y.first) return x;
    if(x.first < y.first) return y;
    return {x.first, x.second + y.second};
}

pair<int, int> f(int idx, bool tightL, bool tightR, bool started, int mask) {
    if(idx == 10) {
        if(!started) return {0, 0};
        return {__builtin_popcountll(mask), 1};
    }
    pair<int, int> &memo = dp[idx][tightL][tightR][started][mask];
    if(vis[idx][tightL][tightR][started][mask] == curtim ||
        (!tightL && !tightR && vis[idx][tightL][tightR][started][mask] > 0))
        return memo;
    memo = {-1, 0};
    vis[idx][tightL][tightR][started][mask] = curtim;
    int lo = tightL ? (sl[idx] - '0') : 0;
    int hi = tightR ? (sr[idx] - '0') : 9;
    int chi = mask == 0 ? -1 : (31 - __builtin_clz(mask));
    for(int dd = lo; dd <= hi; dd++) {
        bool nwtl = tightL && dd == lo;
        bool nwtr = tightR && dd == hi;
        bool nwst = started || dd > 0;
        memo = merge(memo, f(idx + 1, nwtl, nwtr, nwst, mask));
        if(nwst && dd > chi)
            memo = merge(memo, f(idx + 1, nwtl, nwtr, nwst, mask | (1 << dd)));
    }
    return memo;
}

void solve() {
    curtim++;
    sl = to_string(L);
    sr = to_string(R);
    while(sl.length() < 10) sl = '0' + sl;
    while(sr.length() < 10) sr = '0' + sr;
    pair<int, int> vv = f(0, true, true, false, 0);
    cout << vv.first << " " << vv.second << "\n";
}

void read() {
    cin >> L >> R;
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    int T;
    cin >> T;
    while(T--) {
        read();
        solve();
    }
}