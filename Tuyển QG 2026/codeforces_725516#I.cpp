#include <bits/stdc++.h>
#define MAXX 5005
#define MOD 1000000007
using namespace std;

int n, a[MAXX], seen[MAXX];
vector<pair<int, int>> dp[MAXX];

void solve() {
    dp[0].push_back({0, 1});
    for(int i = 1; i <= n; i++) {
        // tim mex cua day hien tai
        int cur = 0, added = 0;
        // cout << "checking: " << i << "\n";
        for(int j = i; j >= 1; j--) {
            // add j vao nhom
            if(a[j] <= 5002) {
                seen[a[j]] = i;
                if(seen[cur] == i) {
                    dp[i].push_back({cur, added});
                    while(seen[cur] == i) cur++;
                    added = 0;
                }
            }
            // cout << "at " << j << " with " << cur << "\n";
            auto idx = upper_bound(dp[j - 1].begin(), dp[j - 1].end(), make_pair(cur, (int)MOD));
            if(idx == dp[j - 1].begin())
                continue;
            // cout << "has: " << prev(idx)->first << " " << prev(idx)->second << "\n";
            added = (added + prev(idx)->second) % MOD;
        }
        dp[i].push_back({cur, added});
        for(int j = 1; j < dp[i].size(); j++)
            dp[i][j].second = (dp[i][j].second + dp[i][j - 1].second) % MOD;
    }
    cout << dp[n].back().second;
}

void read() {
    cin >> n;
    for(int i = 1; i <= n; i++)
        cin >> a[i];
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}