#include <bits/stdc++.h>
#define int long long
#define MOD 1000000007
#define MAXX 400005
using namespace std;

struct Q {
    int type, idx, l, r;
};

struct Node {
    
};

struct NL {

};

int n, q;
int a[MAXX];
Q queries[MAXX];

void solve() {
    
}

void read() {
    cin >> n >> q;
    string str;
    cin >> str;
    for(int i = 1; i <= n; i++)
        a[i] = str[i - 1] - '0';
    for(int i = 1; i <= q; i++) {
        cin >> queries[i].type;
        if(queries[i].type == 1) cin >> queries[i].idx;
        else cin >> queries[i].l >> queries[i].r;
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}