#include <bits/stdc++.h>
#define int long long
#define MAXX 200005
using namespace std;

struct NM {
    int c, d;
};

struct DL {
    int a, b;
};

int n, m;
NM nhamay[MAXX];
DL daily[MAXX];

void solve() {
    // tim (a - c) * (b - d) lon nhat
    // a * b - a * d - b * c + c * d
}

void read() {
    cin >> n >> m;
    for(int i = 1; i <= n; i++)
        cin >> nhamay[i].c >> nhamay[i].d;
    for(int i = 1; i <= m; i++)
        cin >> daily[i].a >> daily[i].b;
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}