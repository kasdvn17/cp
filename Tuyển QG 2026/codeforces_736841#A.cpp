#include <bits/stdc++.h>
#define int long long
#define MAXX 702
#define INF 1000000000000000
using namespace std;

struct P {
    int stx, sty, enx, eny;
};

struct D {
    int val, x, y;

    bool operator<(const D& other) const {
        return val < other.val;
    }
};

int m, n, k;
int a[MAXX][MAXX];
int dps[MAXX][MAXX], dpe[MAXX][MAXX];
P cthu[MAXX];
pair<D, D> mdc[MAXX];
vector<int> vec;
D initt = {-INF, 0, 0};
// dp[x][y][0]: chua block cai nao
// dp]x][y][1]: thang nay bi block
// dp[x][y][2]: truoc da co thang bi chan

void solve() {
    for(int i = 1; i <= k; i++) {
        auto [stx, sty, enx, eny] = cthu[i];
        for(int x = stx; x <= enx; x++)
            for(int y = sty; y <= eny; y++)
                dps[x][y] = dpe[x][y] = -INF;
        dps[stx][sty] = a[stx][sty];
        for(int z = 1; z <= n + m; z++)
            mdc[z] = {initt, initt};
        for(int x = stx; x <= enx; x++)
            for(int y = sty; y <= eny; y++) {
                if(x > stx)
                    dps[x][y] = max(dps[x][y], dps[x - 1][y] + a[x][y]);
                if(y > sty)
                    dps[x][y] = max(dps[x][y], dps[x][y - 1] + a[x][y]);
            }
        dpe[enx][eny] = a[enx][eny];
        for(int x = enx; x >= stx; x--)
            for(int y = eny; y >= sty; y--) {
                if(x < enx)
                    dpe[x][y] = max(dpe[x][y], dpe[x + 1][y] + a[x][y]);
                if(y < eny)
                    dpe[x][y] = max(dpe[x][y], dpe[x][y + 1] + a[x][y]);
            }
        for(int x = stx; x <= enx; x++)
            for(int y = sty; y <= eny; y++) {
                int dc = x + y;
                D curr = {dps[x][y] + dpe[x][y] - a[x][y], x, y};
                if(mdc[dc].first < curr)
                    mdc[dc] = {curr, mdc[dc].first};
                else if(mdc[dc].second < curr)
                    mdc[dc] = {mdc[dc].first, curr};
            }
        int res = INF;
        for(int z = stx + sty; z <= enx + eny; z++) {
            D chosen = initt;
            D fr = mdc[z].first, se = mdc[z].second;
            if((fr.x == stx && fr.y == sty) || (fr.x == enx && fr.y == eny))
                res = min(res, fr.val);
            else
                res = min(res, se.val);
        }
        cout << res << "\n";
    }
}

void read() {
    cin >> m >> n >> k;
    for(int i = 1; i <= m; i++)
        for(int j = 1; j <= n; j++)
            cin >> a[i][j];
    for(int i = 1; i <= k; i++)
        cin >> cthu[i].stx >> cthu[i].sty >> cthu[i].enx >> cthu[i].eny;
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}