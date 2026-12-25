#include <bits/stdc++.h>
#define MAXX 102
using namespace std;

int m, n, res, a[MAXX][MAXX];
int mx[MAXX][MAXX];

void bt(int row, int col, int tong) {
    if(col == n) {
        res = max(res, tong);
        return;
    }
    if(tong <= mx[row][col]) return;
    mx[row][col] = max(mx[row][col], tong);

    tuple<int, int, int> arr[3] = {{a[row][col + 1], row, col + 1},
    {a[row - 1][col + 1], row - 1, col + 1}, 
    {a[row + 1][col + 1], row + 1, col + 1}};
    
    sort(arr, arr + 3, greater<tuple<int, int, int>>());

    for(int i = 0; i < 3; i++) {
        auto [v, x, y] = arr[i];
        if(x >= 1 && x <= m && y >= 1 && y <= n)
            bt(x, y, tong + v);
    }
}

void solve() {
    res = -1e9;
    for(int i = 1; i <= m; i++)
        for(int j = 1; j <= n; j++)
            mx[i][j] = -1e9;
    for(int i = 1; i <= m; i++)
        bt(i, 1, a[i][1]);
    cout << res;
}

void read() {
    cin >> m >> n;
    for(int i = 1; i <= m; i++)
        for(int j = 1; j <= n; j++)
            cin >> a[i][j];
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}