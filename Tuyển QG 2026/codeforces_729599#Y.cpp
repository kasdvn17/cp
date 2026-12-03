#include <bits/stdc++.h>
#define int long long
#define MAXX 200
using namespace std;

int n, t;
int c[MAXX], w[MAXX], pf[MAXX];
int dp[MAXX][MAXX][3];
// dp[l][r][0/1/2]: cost nho nhat de tao khoi day

int win(int x, int y) {
    if(x > y) swap(x, y);
    if(x == 0 && y == 1) return 1;
    if(x == 0 && y == 2) return 0;
    if(x == 1 && y == 2) return 2;
}

void solve() {
    for(int i = 1; i <= n; i++)
        for(int j = 1; j <= n; j++)
            for(int k = 0; k < 3; k++)
                dp[i][j][k] = 1e18;
    for(int i = 1; i <= n; i++)
        pf[i] = pf[i - 1] + w[i];
    for(int i = 1; i <= n; i++)
        dp[i][i][c[i]] = 0;
    // for(int i = 1; i < n; i++)
    //     dp[i][i + 1][win(c[i], c[i + 1])] = w[i] + w[i + 1];
    for(int r = 2; r <= n; r++)
        for(int l = r - 1; l >= 1; l--) {
            // ghep 0 => 0 2
            for(int k = l; k < r; k++) {
                dp[l][r][0] = min(dp[l][r][0], dp[l][k][0] + dp[k + 1][r][2] + pf[r] - pf[l - 1]);
                dp[l][r][0] = min(dp[l][r][0], dp[l][k][2] + dp[k + 1][r][0] + pf[r] - pf[l - 1]);
            }
            // ghep 1 => 0 1
            for(int k = l; k < r; k++) {
                dp[l][r][1] = min(dp[l][r][1], dp[l][k][0] + dp[k + 1][r][1] + pf[r] - pf[l - 1]);
                dp[l][r][1] = min(dp[l][r][1], dp[l][k][1] + dp[k + 1][r][0] + pf[r] - pf[l - 1]);
            }
            // ghep 2 => 1 2
            for(int k = l; k < r; k++) {
                dp[l][r][2] = min(dp[l][r][2], dp[l][k][1] + dp[k + 1][r][2] + pf[r] - pf[l - 1]);
                dp[l][r][2] = min(dp[l][r][2], dp[l][k][2] + dp[k + 1][r][1] + pf[r] - pf[l - 1]);
            }
            // cout << l << " " << r << " " << dp[l][r][0] << " " << dp[l][r][1] << " " << dp[l][r][2] << "\n";
        }
    if(dp[1][n][t] >= 1e18) cout << "-1";
    else cout << dp[1][n][t];
}

void read() {
    cin >> n >> t;
    for(int i = 1; i <= n; i++)
        cin >> c[i];
    for(int i = 1; i <= n; i++)
        cin >> w[i];
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}