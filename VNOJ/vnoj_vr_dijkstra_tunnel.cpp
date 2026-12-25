#include <bits/stdc++.h>
#define int long long
#define MAXX 100005
using namespace std;

struct T {
    int u, v, w;
};

int n, m;
int A, B, C, D;
T edges[MAXX];

void solve() {

}

void read() {
    cin >> n >> m;
    cin >> A >> B >> C >> D;
    for(int i = 1; i <= m; i++)
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}