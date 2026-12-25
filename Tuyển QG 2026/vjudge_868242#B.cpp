#include <bits/stdc++.h>
#define MAXX 8500005
#define ll long long
using namespace std;

int n, a[MAXX];
pair<int, ll> dp[MAXX];
pair<ll, ll> res;

void solve() {
    res = {-1ll, 0ll};
    int mx = 0;
    for(int i = 1; i <= n; i++) mx = max(mx, a[i]);

    int B = 1;
    while((1 << B) <= mx) B++;
    int lim = (1 << B);

    for(int i = 0; i < lim; i++) dp[i] = {-1, 0};

    ll cnt_mx = 0;
    for(int i = 1; i <= n; i++) {
        if(a[i] == mx) cnt_mx++;
        if(dp[a[i]].first == -1) dp[a[i]] = {a[i], 1};
        else dp[a[i]].second++;
    }
    for(int k = 0; k < B; k++)
        for(int mask = 0; mask < lim; mask++)
            if(mask >> k & 1) {
                pair<int, ll> tmp = dp[mask ^ (1 << k)];
                if(tmp.first == -1 || dp[mask].first > tmp.first) continue;
                if(dp[mask].first < tmp.first) {
                    dp[mask] = tmp;
                    continue;
                }
                dp[mask].second += tmp.second;
            }
    for(int i = 1; i <= n; i++) {
        int rev = a[i] ^ (lim - 1);
        if(dp[rev].first == -1) continue;
        pair<ll, ll> nw = {(ll)a[i] + dp[rev].first, dp[rev].second};
        if(nw.first < res.first) continue;
        if(nw.first == res.first) {
            res.second += nw.second;
            continue;
        }
        res = nw;
    }
    if(mx > 0) {
        if(mx > res.first) {
            res = {mx, cnt_mx * cnt_mx};
        } else if(mx == res.first) {
            res.second += cnt_mx * cnt_mx;
        }
    }
    cout << res.first << " " << res.second << "\n";
}

void read() {
    cin >> n;
    for(int i = 1; i <= n; i++) cin >> a[i];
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
