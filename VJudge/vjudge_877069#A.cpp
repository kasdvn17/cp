#include <bits/stdc++.h>
#define int long long
#define MAXX 300005
#define MAX2 102
using namespace std;

int n, k, dp[MAXX], ndp[MAXX];
pair<int, int> flips[MAX2];

void solve() {
    for(int i = 1; i <= 2 * n; i++)
        ndp[i] = 1e18;
    for(int jj = 1; jj <= k; jj++) {
        for(int i = 0; i <= 2 * n; i++)
            dp[i] = ndp[i];
        deque<int> q1, q2;
        for(int i = flips[jj].second; i >= 0; i--) {
            int p = flips[jj].second - i;
            while(q1.size() && q1.front() < flips[jj].first - i) q1.pop_front();
            while(q1.size() && dp[q1.back()] > dp[p]) q1.pop_back();
            q1.push_back(p);
            ndp[i] = min(ndp[i], dp[q1.front()] + 1);
        }
        for(int i = 0; i <= min(n, flips[jj].second); i++) {
            while(q2.size() && q2.front() < i + flips[jj].first - flips[jj].second) q2.pop_front();
            while(q2.size() && dp[q2.back()] > dp[i]) q2.pop_back();
            q2.push_back(i);
            ndp[i] = min(ndp[i], dp[q2.front()] + 2);
        }
    }
    if(ndp[n] >= 1e18) cout << "Hungry";
    else cout << "Full\n" << ndp[n];
}

void read() {
    cin >> n >> k;
    for(int i = 1; i <= k; i++)
        cin >> flips[i].first >> flips[i].second;
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}