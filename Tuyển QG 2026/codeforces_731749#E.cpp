#include <bits/stdc++.h>
#define int long long
#define MAXX 30002
#define MX3M 177147
#define MX2M 2048
using namespace std;

int n, ans = 0, a[MAXX][12];
int g[3];
int sum[MX2M], best[MX2M];

void solve() {
    for(int i = 1; i <= n; i++) {
        // lay thang nay lam best
        for(int j = 0; j < MX2M; j++)
            sum[j] = 0;
        for(int M = 1; M < MX2M; M++) {
            sum[M] = sum[M & (M - 1)] + a[i][__builtin_ctz(M)];
            best[M] = max(best[M], sum[M]);
        }
    }
    for(int mask = 0; mask < MX3M; mask++) {
        g[0] = g[1] = g[2] = 0;
        int cur = mask;
        for(int j = 0; j < 11; j++) {
            g[cur % 3] |= 1 << j;
            cur /= 3;
        }
        ans = max(ans, best[g[0]] + best[g[1]] + best[g[2]]);
    }
    cout << ans;
}

void read() {
    cin >> n;
    for(int i = 1; i <= n; i++)
        for(int j = 0; j < 11; j++)
            cin >> a[i][j];
}

void file() {
    if(fopen("ACM.INP", "r")) {
        freopen("ACM.INP", "r", stdin);
        freopen("ACM.OUT", "w", stdout);
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    file();
    read();
    solve();
}