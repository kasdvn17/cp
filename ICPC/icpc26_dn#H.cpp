#include<bits/stdc++.h>
using namespace std;
#define ll long long

#define endl "\n"
#define pii pair<int,int>
#define pll pair<ll,ll>
#define fi first
#define se second
#define mod 1000000007
#define inf 1000000000000000000LL
#define all(a) a.begin(), a.end()
#define pb push_back

int n, a[15], val[15];

bool check(int z, int vv) {
    if(z < 0)
        return false;
    if(vv != -1 && vv != z)
        return false;
    return true;
}

void calc(int x1, int x2, int x9, int x10, int x5, int &ans){
    int sum = (int)((5 * n) / 2) - (x1 + x2 + x9 + x10 + x5);
    val[3] = sum - (n - x2 - x10) - (n - x1 - x10);
    val[4] = sum - (n - x5 - x9) - (n - x1 - x9);
    val[6] = sum - (n - x5 - x9) - (n - x5 - x2);
    val[7] = sum - (n - x2 - x5) - (n - x2 - x10);
    val[8] = sum - (n - x1 - x9) - (n - x1 - x10);
    if (!check(val[3], a[3])) return;
    if (!check(val[4], a[4])) return;
    if (!check(val[6], a[6])) return;
    if (!check(val[7], a[7])) return;
    if (!check(val[8], a[8])) return;
    if (x1 + x9 + val[3] + val[6] != n || x1 + x10 + val[4] + val[7] != n || x2 + val[3] + val[4] + x5 != n || x2 + val[6] + val[8] + x10 != n || x5 + val[7] + val[8] + x9 != n) {
        return;
    }
    // cout << x1 << ' ' << x2 << ' ' << x5 << ' ' << x9 << ' ' << x10 << endl;
    ans++;
}

void solve() {
    cin >> n;
    int mn = 1e9;
    for (int i = 1; i <= 10; i++) {
        cin >> a[i];
        mn = min(mn, a[i]);
    }
    if (n % 2) {
        cout << 0 << endl;
        return;
    }
    int ans = 0;
    for (int x1 = n; x1 >= 0; x1--) {
        if (!check(x1, a[1])) continue;
        for (int x9 = n - x1; x9 >= 0; x9--) {
            if (!check(x9, a[9])) continue;
            for (int x5 = n - x9; x5 >= 0;x5--) {
                if (!check(x5, a[5])) continue;
                for (int x2 = n - x5; x2 >= 0;x2--) {
                    if(!check(x2, a[2])) continue;
                    for (int x10 = n - x1; x10 >= 0;x10--) {
                        if(!check(x10, a[10])) continue;
                        calc(x1, x2, x9, x10, x5, ans);
                    }
                }
            }
        }
    }
    // cout << cnt << endl;
    cout << ans << endl;
}

signed main() {
    cin.tie(0)->sync_with_stdio(0);
    ios_base::sync_with_stdio(false);

    // if(fopen("H.INP", "r")) {
    //     freopen("H.INP", "r", stdin);
    //     freopen("H.OUT", "w", stdout);
    // }

    int T = 1;
    cin >> T;
    while (T--) solve();
}
