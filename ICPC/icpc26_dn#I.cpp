#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define int long long
#define endl "\n"
#define pii pair<int,int>
#define pll pair<ll,ll>
#define fi first
#define se second
#define mod 1000000007
#define inf 1000000000000000000LL
#define all(a) a.begin(), a.end()
#define pb push_back
const int mn = 5e5 + 5;
ll n, k, a[mn], b[mn], p[mn], cost, ans;
pii arra[mn], arrb[mn];

set<pair<int, int>, greater<pii>> avail;

void solve() {
    cin >> n >> k;
    for (int i = 1; i <= n; i++) cin >> a[i], arra[i] = {a[i], i};
    for (int i = 1; i <= n; i++) cin >> b[i], arrb[i] = {b[i], i};
    for (int i = 1; i <= n; i++) cin >> p[i];

    cost = 0, ans = 1e18;
    
    avail.clear();
    sort(arra + 1, arra + n + 1, greater<pii>());
    sort(arrb + 1, arrb + n + 1, greater<pii>());

    for(int i = 1; i <= n; i++)
        avail.insert({b[i], i});

    for(int i = 1; i <= k; i++) {
        int idx = arra[i].second;
        cost += p[idx];
        avail.erase({b[idx], idx});
    }
    ans = cost;
    for(int torm = k; torm >= 1; torm--) {
        auto [cca, idx] = arra[torm];
        cost -= p[idx];
        avail.insert({b[idx], idx});
        // lay lon nhat
        auto [ccb, idxb] = *avail.begin();
        cost += p[idxb];
        ans = min(ans, cost);
        avail.erase(avail.begin());
    }
    cout << ans << "\n";
}


signed main() {
    cin.tie(0)->sync_with_stdio(0);
    ios_base::sync_with_stdio(false);
    int T = 1;
    cin >> T;
    while (T--) solve();
}
