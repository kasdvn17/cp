#include <bits/stdc++.h>
#define int long long
#define MAXX 3002
#define BASE1 1097
#define BASE2 1091
#define MOD1 1000000007
#define MOD2 998244353
using namespace std;

int n, a[MAXX], P1[MAXX], P2[MAXX], valid[MAXX], ok[MAXX];
int hash1[MAXX], hash2[MAXX];
set<pair<pair<int, int>, pair<int, int>>> f[MAXX];

int get1(int l, int r) {
    return (((hash1[r] - ((hash1[l - 1] * P1[r - l + 1]) % MOD1)) % MOD1) + MOD1) % MOD1;
}

int get2(int l, int r) {
    return (((hash2[r] - ((hash2[l - 1] * P2[r - l + 1]) % MOD2)) % MOD2) + MOD2) % MOD2;
}

bool check(int x) {
    // cout << "checking: " << x << "\n";
    for(int i = 1; i <= n; i++)
        ok[i] = false;
    for(int sodilui = 0; sodilui <= x; sodilui++) { 
        for(int i = 1; i <= n; i++)
            f[i].clear(), valid[i] = true;
        int soditien = x - sodilui - sodilui;
        pair<int, int> dilui, ditien;
        // cout << sodilui << " " << soditien << "\n";
        for(int i = 1; i <= n; i++) {
            if(!valid[a[i]] || ok[a[i]])
                continue;
            // check di lui
            int L, R;
            if(i > sodilui)
                L = i - sodilui, R = i;
            else {
                L = n + i - sodilui, R = n + i;
            }
            dilui = {get1(L, R), get2(L, R)};

            // cout << i << " DI LUI " << L << " " << R << "\n";

            // check di tien
            if(soditien >= 0)
                L = i, R = i + soditien;
            else
                L = i, R = i;
            ditien = {get1(L, R), get2(L, R)};
            pair<pair<int, int>, pair<int, int>> vv = {dilui, ditien};
            // cout << i << " DI TIEN " << L << " " << R << "\n";
            if(f[a[i]].count(vv)) {
                // cout << "break\n";
                valid[a[i]] = false;
                continue;
            }
            f[a[i]].insert(vv);
        }
        for(int i = 1; i <= n; i++) {
            if(!ok[i] && valid[i])
                ok[i] = true;
        }
    }
    for(int soditien = 0; soditien <= x; soditien++) { 
        for(int i = 1; i <= n; i++)
            f[i].clear(), valid[i] = true;
        int sodilui = x - soditien - soditien;
        pair<int, int> dilui, ditien;
        // cout << sodilui << " " << soditien << "\n";
        for(int i = 1; i <= n; i++) {
            if(!valid[a[i]] || ok[a[i]])
                continue;
            // check di lui
            int L, R;
            if(sodilui >= 0) {
                if(i > sodilui)
                    L = i - sodilui, R = i;
                else {
                    L = n + i - sodilui, R = n + i;
                }
            } else
                L = i, R = i;
            dilui = {get1(L, R), get2(L, R)};

            // cout << i << " DI LUI " << L << " " << R << "\n";

            // check di tien
            L = i, R = i + soditien;
            ditien = {get1(L, R), get2(L, R)};
            pair<pair<int, int>, pair<int, int>> vv = {dilui, ditien};
            // cout << i << " DI TIEN " << L << " " << R << "\n";
            if(f[a[i]].count(vv)) {
                // cout << "break\n";
                valid[a[i]] = false;
                continue;
            }
            f[a[i]].insert(vv);
        }
        for(int i = 1; i <= n; i++) {
            if(!ok[i] && valid[i])
                ok[i] = true;
        }
    }
    for(int i = 1; i <= n; i++)
        if(!ok[a[i]]) return false;
    return true;
}

void solve() {
    P1[0] = P2[0] = 1;
    for(int i = 1; i <= 2 * n; i++) {
        P1[i] = (P1[i - 1] * BASE1) % MOD1;
        P2[i] = (P2[i - 1] * BASE2) % MOD2;
    }
    for(int i = 1; i <= 2 * n; i++) {
        hash1[i] = ((hash1[i - 1] * BASE1) % MOD1 + a[i]) % MOD1;
        hash2[i] = ((hash2[i - 1] * BASE2) % MOD2 + a[i]) % MOD2;
    }
    int l = 0, r = n - 1, ans = -1;
    while(l <= r) {
        int mid = (l + r) >> 1;
        if(check(mid))
            ans = mid, r = mid - 1;
        else
            l = mid + 1;
    }
    cout << ans << "\n";
}

void read() {
    cin >> n;
    for(int i = 1; i <= n; i++)
        cin >> a[i], a[n + i] = a[i];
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