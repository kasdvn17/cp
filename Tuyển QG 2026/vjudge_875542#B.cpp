#include <bits/stdc++.h>
#define ll long long
#define MAX2 100005
#define MOD 998244353
using namespace std;

int n, m, sz[MAX2];
ll res, fact[8 * MAX2], invfact[8 * MAX2];
// dp[i][j]: so duong di den (i, j) ko di qua heavy
bool islight[MAX2];
vector<int> a[MAX2];
vector<ll> dplight[MAX2], dpheavy[MAX2];
vector<pair<int, int>> seen_light[MAX2];
vector<int> heavy;
// so duong di den (i, j) ma gia tri tai o (i, j) la gia tri xuat hien dau tien

ll pow2(int x, int y) {
    if(y == 0)
        return 1;
    if(y == 1)
        return x % MOD;
    ll T = pow2(x, y / 2);
    T = (T * T) % MOD;
    if(y & 1)
        return (T * x) % MOD;
    else
        return T;
}

ll inv(ll x) {
    return pow2(x, MOD - 2);
}

ll C(ll k, ll n) {
    return (((fact[n] * invfact[n - k]) % MOD) * invfact[k]) % MOD;
}

ll calc(int x1, int y1, int x2, int y2) {
    // (1, 1) -> (n, m): C(n - 1, n + m - 2)
    x2 = x2 - x1 + 1, y2 = y2 - y1 + 1;
    return C(x2 - 1, x2 + y2 - 2);
}

void reset() {
    res = 0;
    heavy.clear();
    for(int i = 1; i <= n; i++)
        for(int j = 1; j <= m; j++) {
            seen_light[a[i][j]].clear();
            islight[a[i][j]] = false;
            sz[a[i][j]] = 0;
        }
    for(int i = 1; i <= n; i++)
        for(int j = 1; j <= m; j++)
            sz[a[i][j]]++;
}

void precompute() {
    fact[0] = 1;
    for(int i = 0; i <= 200000; i++) {
        if(i > 0)
            fact[i] = (fact[i - 1] * i) % MOD;
        invfact[i] = inv(fact[i]);
    }
}

void solve() {
    const int BSIZE = sqrt(n * m);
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
                    ll tmp = (dplight[x][y] * calc(x, y, i, j)) % MOD;
                    dplight[i][j] = (dplight[i][j] - tmp) % MOD;
                    if(dplight[i][j] < 0)
                        dplight[i][j] += MOD;
                }
            ll tmp = (dplight[i][j] * calc(i, j, n, m)) % MOD;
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
                if(i > 1 && j > 1)
                    dpheavy[i][j] = (dpheavy[i - 1][j] + dpheavy[i][j - 1]) % MOD;
                else if(i > 1) dpheavy[i][j] = dpheavy[i - 1][j];
                else if(j > 1) dpheavy[i][j] = dpheavy[i][j - 1];
            }
        ll tmp = (calc(1, 1, n, m) - dpheavy[n][m]) % MOD;
        if(tmp < MOD)
            tmp += MOD;
        res = (res + tmp) % MOD;
    }
    res %= MOD;
    if(res < 0) res += MOD;
    cout << res << "\n";
}

void normalize() {
    vector<int> vec;
    for(int i = 1; i <= n; i++)
        for(int j = 1; j <= m; j++)
            vec.push_back(a[i][j]);
    sort(vec.begin(), vec.end());
    vec.erase(unique(vec.begin(), vec.end()), vec.end());
    for(int i = 1; i <= n; i++)
        for(int j = 1; j <= m; j++)
            a[i][j] = lower_bound(vec.begin(), vec.end(), a[i][j]) - vec.begin() + 1;
}

void read() {
    cin >> n >> m;
    for(int i = 0; i <= n; i++) {
        a[i].resize(m + 1);
        dplight[i].resize(m + 1);
        dpheavy[i].resize(m + 1);
    }
    for(int i = 1; i <= n; i++)
        for(int j = 1; j <= m; j++)
            cin >> a[i][j];
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    int t;
    cin >> t;
    precompute();
    while(t--) {
        read();
        normalize();
        reset();
        solve();
    }
}