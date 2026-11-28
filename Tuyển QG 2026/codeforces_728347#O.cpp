#include <bits/stdc++.h>
#define MAXX 200005
using namespace std;

int n;
int L[MAXX], R[MAXX];
vector<int> path[MAXX];

void solve() {

}

void read() {
    cin >> n;
    for(int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        path[u].push_back(v);
        path[v].push_back(u);
    }
    for(int i = 1; i <= n; i++)
        cin >> L[i] >> R[i];
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}