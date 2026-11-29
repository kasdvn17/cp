#include <bits/stdc++.h>
#define int long long
using namespace std;

int x;

void solve() {
    if (x & 1 || x % 4 == 0)
        cout << "YES\n";
    else
        cout << "NO\n";
}

void read() {
    cin >> x;
}

signed main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    
    int T;
    cin >> T;
    while(T--) {
        read();
        solve();
    }
}