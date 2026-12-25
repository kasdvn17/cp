#include <bits/stdc++.h>
#define int long long
#define MAXX 300005
using namespace std;

int n, m, a[MAXX];
int dp[MAXX][3][3][3][3];
pair<int, int> segs[MAXX];

bool valid(int curpos, int st, pair<int, int> seg) {
    if(st == 0 && curpos > seg.second)
        return false;
    if(st == 1 && (curpos < seg.first || curpos > seg.second))
        return false;
    if(st == 2 && curpos < seg.first)
        return false;
    return true;
}

void solve() {
    for(int i = m + 1; i <= 4; i++)
        segs[i] = {n + 1, n + 1};
    for(int i = 1; i <= n; i++) {
        for(int c1 = 0; c1 < 3; c1++)
            for(int c2 = 0; c2 < 3; c2++)
                for(int c3 = 0; c3 < 3; c3++)
                    for(int c4 = 0; c4 < 3; c4++) {
                        dp[i][c1][c2][c3][c4] = 1e18;
                        if(!valid(i, c1, segs[1]) || !valid(i, c2, segs[2]) || !valid(i, c3, segs[3]) || !valid(i, c4, segs[4]))
                            continue;
                        int tot = a[i] * m;
                        if(c1 == 1) tot = 0;
                        else if(c2 == 1 && m > 1) tot = a[i];
                        else if(c3 == 1 && m > 2) tot = a[i] * 2;
                        else if(c4 == 1 && m > 3) tot = a[i] * 3;
                        for(int z1 = 0; z1 <= c1; z1++)
                            for(int z2 = 0; z2 <= c2; z2++)
                                for(int z3 = 0; z3 <= c3; z3++)
                                    for(int z4 = 0; z4 <= c4; z4++)
                                        dp[i][c1][c2][c3][c4] = min(dp[i][c1][c2][c3][c4], dp[i - 1][z1][z2][z3][z4] + tot);
                    }
    }
    int res = 1e18;
    for(int c1 = 0; c1 < 3; c1++)
        for(int c2 = 0; c2 < 3; c2++)
            for(int c3 = 0; c3 < 3; c3++)
                for(int c4 = 0; c4 < 3; c4++)
                    res = min(res, dp[n][c1][c2][c3][c4]);
    cout << res;
}

void read() {
    cin >> n >> m;
    for(int i = 1; i <= n; i++)
        cin >> a[i];
    for(int i = 1; i <= m; i++)
        cin >> segs[i].first >> segs[i].second;
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}