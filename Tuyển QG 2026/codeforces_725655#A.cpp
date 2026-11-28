#include <bits/stdc++.h>
#define MAXX 100005
#define int long long
using namespace std;

int n, res, a[MAXX];
int dp[6][6][6], nw[6][6][6];

void solve() {
    for(int idx = 0; idx <= n; idx++)
        for(int i = 0; i <= 5; i++)
            for(int j = 0; j <= 5; j++)
                for(int k = 0; k <= 5; k++)
                    dp[i][j][k] = -1e9;
    dp[a[1]][0][0] = 0;
    dp[0][a[1]][a[1]] = 0;
    for(int i = 1; i < n; i++) {
        for(int l1 = 0; l1 <= 5; l1++)
            for(int s2 = 0; s2 <= 5; s2++)
                for(int l2 = 0; l2 <= 5; l2++)
                    nw[l1][s2][l2] = -1e9;
        for(int l1 = 0; l1 <= 5; l1++)
            for(int s2 = 0; s2 <= 5; s2++)
                for(int l2 = 0; l2 <= 5; l2++) {
                    if(dp[l1][s2][l2] <= -1e8)
                        continue;
                    int ai1 = a[i + 1];
                    if(l1 == 0) {
                        if(s2 == 0) {
                            int v1 = dp[l1][s2][l2];
                            nw[ai1][0][0] = max(nw[ai1][0][0], v1);
                        } else {
                            int v1 = dp[l1][s2][l2] + ((s2 - ai1 + 5) % 5);
                            nw[ai1][s2][l2] = max(nw[ai1][s2][l2], v1);
                        }
                    } else {
                        if(s2 == 0) {
                            int v1 = dp[l1][s2][l2] + ((ai1 - l1 + 5) % 5);
                            nw[ai1][0][0] = max(nw[ai1][0][0], v1);
                        } else {
                            int v1 = dp[l1][s2][l2] - ((s2 - l1 + 5) % 5) + ((ai1 - l1 + 5) % 5) + ((s2 - ai1 + 5) % 5);
                            nw[ai1][s2][l2] = max(nw[ai1][s2][l2], v1);
                        }
                    }
                    if(s2 == 0) {
                        if(l1 == 0) {
                            int v2 = dp[l1][s2][l2];
                            nw[0][ai1][ai1] = max(nw[0][ai1][ai1], v2);
                        } else {
                            int v2 = dp[l1][s2][l2] + ((ai1 - l1 + 5) % 5);
                            nw[l1][ai1][ai1] = max(nw[l1][ai1][ai1], v2);
                        }
                    } else {
                        int v2 = dp[l1][s2][l2] + ((ai1 - l2 + 5) % 5);
                        nw[l1][s2][ai1] = max(nw[l1][s2][ai1], v2);
                    }
                }
        for(int l1 = 0; l1 <= 5; l1++)
            for(int s2 = 0; s2 <= 5; s2++)
                for(int l2 = 0; l2 <= 5; l2++)
                    dp[l1][s2][l2] = nw[l1][s2][l2];
    }
    int res = 0;
    for(int i = 0; i <= 5; i++)
        for(int j = 0; j <= 5; j++)
            for(int k = 0; k <= 5; k++)
                res = max(res, dp[i][j][k]);
    cout << res + n;
}

void read() {
    cin >> n;
    for(int i = 1; i <= n; i++)
        cin >> a[i];
}

void file() {
    if(fopen("TASK.INP", "r")) {
        freopen("TASK.INP", "r", stdin);
        freopen("TASK.OUT", "w", stdout);
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    file();
    read();
    solve();
}