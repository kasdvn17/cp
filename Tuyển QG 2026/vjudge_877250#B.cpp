#include <bits/stdc++.h>
#define int long long
#define MAXX 50004
using namespace std;

int n, k;
int b[MAXX];

void solve() {

}

void read() {
    cin >> n >> k;
    for(int i = 1; i <= n; i++)
        cin >> b[i];
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    int t;
    cin >> t;
    while(t--) {
        read();
        solve();
    }
}