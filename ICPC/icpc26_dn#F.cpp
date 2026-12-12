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
int n, m, a[mn], b[mn];

void solve() {
    cin >> n >> m;
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
    }
    int ans = 0;
    for (int i = 1; i <= m; i++) {
        cin >> b[i];
        if (a[b[i]] == i) ans++;
    }
    cout << ans << endl;
}

signed main() {
    cin.tie(0)->sync_with_stdio(0);
    ios_base::sync_with_stdio(false);
    int T = 1; 
    cin >> T;
    while (T--) solve();
}
