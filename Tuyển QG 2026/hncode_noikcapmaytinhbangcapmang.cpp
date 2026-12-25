#include <bits/stdc++.h>
#define int long long
#define MAXX 200005
using namespace std;

int n, k, a[MAXX];
pair<int, int> dp[MAXX];

pair<int, int> minnn(pair<int, int> x, pair<int, int> y) {
    if(x.first != y.first) return min(x, y);
    return max(x, y);
}

pair<int, int> check(int lambda) {
    for(int i = 0; i <= n; i++)
        dp[i] = {0, 0};
    for(int i = 2; i <= n; i++) {
        dp[i] = minnn(dp[i - 1], {dp[i - 2].first + a[i] - a[i - 1] - lambda, dp[i - 2].second + 1});
    }
    return dp[n];
}

void solve() {
    int l = 0, r = 1e12, ans = 0;
    while(l <= r) {
        int mid = (l + r) >> 1;
        pair<int, int> rchk = check(mid);
        if(rchk.second >= k) ans = mid, r = mid - 1;
        else l = mid + 1;
    }
    pair<int, int> fchk = check(ans);
    // cout << ans << " " << fchk.first << " " << fchk.second << "\n";
    cout << fchk.first + ans * k;
}

void read() {
    cin >> n >> k;
    for(int i = 1; i <= n; i++)
        cin >> a[i];
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}