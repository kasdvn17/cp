#include <bits/stdc++.h>
#define MAXX 5002
using namespace std;

int szdiff, cnt[MAXX];
int n, a[3][MAXX];
int dp[MAXX][MAXX], xanhat[3][MAXX], hcnxn[MAXX];
// xanhat tim idx nho nhat ma tu a[xanhat] => a[i] phan biet

void add(int val) {
    cnt[val]++;
    if(cnt[val] == 1)
        szdiff++;
}

void del(int val) {
    cnt[val]--;
    if(cnt[val] == 0)
        szdiff--;
}

void reset() {
    szdiff = 0;
    for(int i = 1; i <= n; i++)
        cnt[a[1][i]] = cnt[a[2][i]] = 0;
}

void solve() {
    for(int row = 1; row <= 2; row++) {
        reset();
        int l = 1;
        for(int r = 1; r <= n; r++) {
            add(a[row][r]);
            while(szdiff < r - l + 1)
                del(a[row][l++]);
            xanhat[row][r] = l;
        }
    }
    reset();
    int l = 1;
    for(int r = 1; r <= n; r++) {
        if(a[1][r] == a[2][r]) {
            while(l < r)
                del(a[1][l]), del(a[2][l]), l++;
            l = r + 1;
            hcnxn[r] = n + 2;
            continue;
        }
        add(a[1][r]);
        add(a[2][r]);
        while(l <= r && szdiff != (r - l + 1) * 2)
            del(a[1][l]), del(a[2][l]), l++;
        hcnxn[r] = l;
    }
    for (int i = 1; i <= n; i++) {
        dp[i][0] = dp[xanhat[1][i] - 1][0] + 1;
        dp[0][i] = dp[0][xanhat[2][i] - 1] + 1;
    }
    for(int i = 1; i <= n; i++)
        for(int j = 1; j <= n; j++) {
            int xn1 = xanhat[1][i], xn2 = xanhat[2][j];
            dp[i][j] = min(dp[xn1 - 1][j], dp[i][xn2 - 1]) + 1;
            if (i > j) {
                if (xn1 - 1 <= j)
                    dp[i][j] = min(dp[i][j], dp[j][j] + 1);
            } else if (j > i) {
                if (xn2 - 1 <= i)
                    dp[i][j] = min(dp[i][j], dp[i][i] + 1);
            } else {
                if (hcnxn[i] <= i)
                    dp[i][i] = min(dp[i][i], dp[hcnxn[i] - 1][hcnxn[i] - 1] + 1);
            }
        }
    cout << dp[n][n];
}

void read() {
    cin >> n;
    for(int i = 1; i <= 2; i++)
        for(int j = 1; j <= n; j++)
            cin >> a[i][j];
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}