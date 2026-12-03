#include <bits/stdc++.h>
#define int long long
#define MAXX 200005
#define MOD 1000000007
using namespace std;

struct Node {
    int val, cnt;
}

int n, L, R, a[MAXX];
int dp[MAXX];
Node seg[4 * MAXX];
stack<int> st;



void solve() {

}

void read() {
    cin >> n >> L >> R;
    for(int i = 1; i <= n; i++)
        cin >> a[i];
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}