#include <bits/stdc++.h>
#define int long long
#define MAXX 202
using namespace std;

int n, cur, used[MAXX], s[MAXX][MAXX];
int matchX[MAXX], matchY[MAXX], viec[MAXX];
vector<int> path[MAXX];

bool dfs(int u) {
    if(used[u] == cur)
        return 0;
    used[u] = cur;
    for(int v : path[u]) {
        if(matchX[v] == 0 || dfs(matchX[v])) {
            matchX[v] = u;
            matchY[u] = v;
            return 1;
        }
    }
    return 0;
}

bool check(int x) {
    int res = 0;
    for(int i = 1; i <= n; i++)
        path[i].clear(), used[i] = matchX[i] = matchY[i] = 0;
    for(int i = 1; i <= n; i++)
        for(int j = 1; j <= n; j++)
            if(s[i][j] >= x)
                path[i].push_back(j);
    for(cur = 1; cur <= n; cur++)
        if(matchY[cur] == 0)
            res += dfs(cur);
    return res == n;
}

void solve() {
    int l = 1, r = 2e5, ans = 0;
    while(l <= r) {
        int mid = (l + r) >> 1;
        if(check(mid))
            ans = mid, l = mid + 1;
        else
            r = mid - 1;
    }
    check(ans);
    cout << ans << "\n";
    for(int i = 1; i <= n; i++)
        viec[matchX[i]] = i;
    for(int i = 1; i <= n; i++)
        cout << viec[i] << "\n";
}

void read() {
    cin >> n;
    for(int i = 1; i <= n; i++)
        for(int j = 1; j <= n; j++)
            cin >> s[i][j];
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}