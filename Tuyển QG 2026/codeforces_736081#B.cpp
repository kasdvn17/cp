#include <bits/stdc++.h>
#define ll long long
#define MAXX 21
#define MAXM 12
#define MAXMK (1 << 20) + 3
using namespace std;

int n, m;
int a[MAXX][MAXX];
ll dp[MAXMK][MAXM][MAXX];
// dp[mask][k][i]: mask - so chu trinh - xet den thang i

void solve() {

}

void read() {
    cin >> n >> m;
    for(int i = 1; i <= n; i++)
        for(int j = 1; j <= n; j++)
            cin >> a[i][j];
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}