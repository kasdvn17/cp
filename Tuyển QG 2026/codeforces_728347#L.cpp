#include <bits/stdc++.h>
#define int long long
#define MAXX 502
#define MOD 998244353
using namespace std;

int n, m, res, a[MAXX][MAXX], sz[MAXX * MAXX], ori[MAXX][MAXX], fact[10 * MAXX];
int dplight[MAXX][MAXX], dpheavy[MAXX][MAXX], axa[MAXX * MAXX];
int invfact[10 * MAXX];
// dp[i][j]: so duong di den (i, j) ko di qua heavy
bool islight[MAXX * MAXX];
vector<pair<int, int>> seen_light[MAXX * MAXX];
vector<int> heavy;
// so duong di den (i, j) ma gia tri tai o (i, j) la gia tri xuat hien dau tien

int pow2(int x, int y) {
    if(y == 0)
        return 1;
    if(y == 1)
        return x % MOD;
    int T = pow2(x, y / 2);
    T = (T * T) % MOD;
    if(y & 1)
        return (T * x) % MOD;
    else
        return T;
}

int inv(int x) {
    return pow2(x, MOD - 2);
}

int C(int k, int n) {
    return (((fact[n] * invfact[n - k]) % MOD) * invfact[k]) % MOD;
}

int calc(int x1, int y1, int x2, int y2) {
    // (1, 1) -> (n, m): C(n - 1, n + m - 2)
    x2 = x2 - x1 + 1, y2 = y2 - y1 + 1;
    return C(x2 - 1, x2 + y2 - 2);
}

void solve() {
    const int BSIZE = sqrt(n * m);
    fact[0] = 1;
    for(int i = 0; i <= 4 * (n + m); i++) {
        if(i > 0)
            fact[i] = (fact[i - 1] * i) % MOD;
        invfact[i] = inv(fact[i]);
    }
    for(int i = 1; i <= n; i++)
        for(int j = 1; j <= m; j++)
            if(sz[a[i][j]] < BSIZE) {
                seen_light[a[i][j]].push_back({i, j});
                islight[a[i][j]] = true;
            } else {
                heavy.push_back(a[i][j]);
            }
    sort(heavy.begin(), heavy.end());
    heavy.erase(unique(heavy.begin(), heavy.end()), heavy.end());
    // xu ly dinh nhe
    for(int i = 1; i <= n; i++)
        for(int j = 1; j <= m; j++) {
            if(!islight[a[i][j]])
                continue;
            dplight[i][j] = calc(1, 1, i, j);
            for(auto [x, y] : seen_light[a[i][j]])
                if(x <= i && y <= j && (x != i || y != j)) {
                    int tmp = (dplight[x][y] * calc(x, y, i, j)) % MOD;
                    dplight[i][j] = (dplight[i][j] - tmp) % MOD;
                    if(dplight[i][j] < 0)
                        dplight[i][j] += MOD;
                }
            int tmp = (dplight[i][j] * calc(i, j, n, m)) % MOD;
            tmp = (tmp * ori[i][j]) % MOD;
            res = (res + tmp) % MOD;
        }
    // xu ly dinh nang
    for(auto hev_val : heavy) {
        if(a[1][1] != hev_val)
            dpheavy[1][1] = 1;
        else
            dpheavy[1][1] = 0;
        for(int i = 1; i <= n; i++)
            for(int j = 1; j <= m; j++) {
                if(i == 1 && j == 1)
                    continue;
                dpheavy[i][j] = 0;
                if(a[i][j] == hev_val)
                    continue;
                dpheavy[i][j] = (dpheavy[i - 1][j] + dpheavy[i][j - 1]) % MOD;
            }
        int tmp = (calc(1, 1, n, m) - dpheavy[n][m]) % MOD;
        tmp = (tmp * axa[hev_val]) % MOD;
        if(tmp < MOD)
            tmp += MOD;
        res = (res + tmp) % MOD;
    }
    res %= MOD;
    if(res < 0) res += MOD;
    cout << res;
}

void normalize() {
    vector<int> vec;
    for(int i = 1; i <= n; i++)
        for(int j = 1; j <= m; j++)
            vec.push_back(ori[i][j]);
    sort(vec.begin(), vec.end());
    vec.erase(unique(vec.begin(), vec.end()), vec.end());
    for(int i = 1; i <= n; i++)
        for(int j = 1; j <= m; j++) {
            a[i][j] = lower_bound(vec.begin(), vec.end(), ori[i][j]) - vec.begin() + 1;
            sz[a[i][j]]++;
        }
    for(int i = 1; i <= vec.size(); i++)
        axa[i] = vec[i - 1];
}

void read() {
    cin >> n >> m;
    for(int i = 1; i <= n; i++)
        for(int j = 1; j <= m; j++)
            cin >> ori[i][j];
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    normalize();
    solve();
}