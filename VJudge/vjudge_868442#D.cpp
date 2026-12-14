#include <bits/stdc++.h>
#define MAXX 2002
using namespace std;

int n, p, q, a[MAXX];
int dp[MAXX][MAXX];

bool check(int w) {
    // do dai la w
    for(int i = 0; i <= n; i++)
        for(int j = 0; j <= p; j++)
            dp[i][j] = 1e9;
    for(int j = 0; j <= p; j++)
        dp[0][j] = 0;
    for(int j = 0; j <= p; j++) {
        int nho = 1, lon = 1;
        for(int i = 1; i <= n; i++) {
            while(a[i] - a[nho] >= w)
                nho++;
            while(a[i] - a[lon] >= 2 * w)
                lon++;
            if(j > 0)
                dp[i][j] = dp[nho - 1][j - 1];
            dp[i][j] = min(dp[i][j], dp[lon - 1][j] + 1);
        }
    }
    return dp[n][p] <= q;
}

void solve() {
    if(p + q >= n) {
        cout << 1;
        return;
    }
    sort(a + 1, a + n + 1);
    int l = 1, r = 1e9, ans = r;
    while(l <= r) {
        int mid = (l + r) >> 1;
        if(check(mid))
            ans = mid, r = mid - 1;
        else
            l = mid + 1;
    }
    cout << ans;
}

void read() {
    cin >> n >> p >> q;
    for(int i = 1; i <= n; i++)
        cin >> a[i];
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}