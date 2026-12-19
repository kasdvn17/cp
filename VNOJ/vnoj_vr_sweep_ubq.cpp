#include <bits/stdc++.h>
#define int long long
#define MAXX 200005
using namespace std;

struct Q {
    int l, r, x;
};

int n, q;
int a[MAXX];
Q queries[MAXX];

void solve() {
    
}

void read() {
    cin >> n >> q;
    for(int i = 1; i <= n; i++)
        cin >> a[i];
    for(int i = 1; i <= q; i++)
        cin >> queries[i].l >> queries[i].r >> queries[i].x;
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}