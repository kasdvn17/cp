#include <bits/stdc++.h>
#define MAXX 2000002
#define ll long long
using namespace std;

int n, timer, a[MAXX];
pair<int, int> cnt[MAXX], dp[MAXX];
pair<ll, ll> res;

void solve() {
    timer++;
    res = {0ll, 0ll};
    memset(dp, 0, sizeof(dp));
    for(int i = 1; i <= n; i++) {
        if(cnt[a[i]].first != timer)
            cnt[a[i]] = {timer, 1};
        else
            cnt[a[i]].second++;
    }
    for(int i = 1; i <= n; i++)
        dp[a[i]] = {a[i], dp[a[i]].second + 1};
    for(int k = 0; k < 20; k++)
        for(int mask = 0; mask < (1 << 20); mask++)
            if(mask >> k & 1) {
                pair<int, int> tmp = dp[mask ^ (1 << k)];
                if(dp[mask].first > tmp.first)
                    continue;
                if(dp[mask].first < tmp.first) {
                    dp[mask] = tmp;
                    continue;
                }
                dp[mask].second += tmp.second;
            }
    for(int i = 1; i <= n; i++) {
        int rev = a[i] ^ ((1 << 20) - 1); // dao bit
        // cout << a[i] << " " << rev << " " << dp[rev] << "\n";
        pair<int, int> nw = {a[i] + dp[rev].first, dp[rev].second};
        if(nw.first < res.first)
            continue;
        if(nw.first == res.first) {
            res.second += nw.second;
            continue;
        }
        res = nw;
    }
    if(res.first && cnt[res.first].first == timer) {
        res.second += (ll)cnt[res.first].second * cnt[res.first].second;
    }
    cout << res.first << " " << res.second << "\n";
}

void read() {
    cin >> n;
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