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
const int mn = 1e5 + 5;
ll n, k;
void solve() {
    cin >> n >> k;
    if (k == 1) cout << n;
    else if (k == 2) cout << n + 1 << ' ' << n * (n + 1ll);
    else {
        vector<int>a;
        a.pb(2ll*n); a.pb(3ll*n); a.pb(6ll*n);
        for (int i = 4; i <= k; i++) {
            int b = a.back(); a.pop_back();
            a.pb(b * 3ll / 2); a.pb(b * 3ll);
        }
        for (int x : a) cout << x << ' ';
    }
    cout << endl;
}

signed main() {
    cin.tie(0)->sync_with_stdio(0);
    ios_base::sync_with_stdio(false);
    int T = 1;
    cin >> T;
    while (T--) solve();
}
