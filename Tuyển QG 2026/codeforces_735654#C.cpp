#include <bits/stdc++.h>
#define MAXX 200005
#define MAX2 2002
using namespace std;

int n, m, p, q;
pair<int, int> queries[MAXX];
char s[MAX2][MAX2];

void solve() {

}

void read() {
    cin >> n >> m >> p >> q;
    for(int i = 1; i <= n; i++) {
        string str;
        cin >> str;
        for(int j = 1; j <= m; j++)
            s[i][j] = str[j - 1];
    }
    for(int i = 1; i <= p; i++) {
        int u, v;
        cin >> u >> v;
        s[u][v] = 'P';
    }
    for(int i = 1; i <= q; i++)
        cin >> queries[i].first >> queries[i].second;
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}