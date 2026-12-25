#include <bits/stdc++.h>
#define int long long
#define MAXX 502
using namespace std;

int h, w, a, b, c, n;
pair<int, int> pos[MAXX];

void solve() {

}

void read() {
    cin >> h >> w >> a >> b >> c >> n;
    for(int i = 1; i <= n; i++)
        cin >> pos[i].first >> pos[i].second;
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}