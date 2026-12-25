#include <bits/stdc++.h>
#define int long long
#define MAXX 100005
using namespace std;

struct E {
    int l, r, idx, ijump;
};

int n, f, ijump[MAXX];
vector<int> trace;
E elev[MAXX];

bool cmp(E x, E y) {
    return x.l < y.l;
}

bool cmp2(E x, E y) {
    return x.r > y.r;
}

void solve() {
    for(int i = 1; i <= n; i++)
        ijump[i] = false;
    trace.clear();

    sort(elev + 1, elev + n + 1, cmp);
    int res = 0;
    for(int i = 1; i <= n; i++)
        res += elev[i].r - elev[i].l;
    for(int i = 1; i <= n; i++) {
        if(elev[i].l <= f) {
            if(elev[i].r > f) {
                elev[i].ijump = true;
                trace.push_back(i);
            }
            f = max(f, elev[i].r);
        }
        else {
            elev[i].ijump = true;
            res += elev[i].l - f;
            f = max(f, elev[i].r);
            trace.push_back(i);
        }
    }
    cout << res << "\n";
    for(auto x : trace)
        cout << elev[x].idx << " ";
    sort(elev + 1, elev + n + 1, cmp2);
    for(int i = 1; i <= n; i++)
        if(!elev[i].ijump) cout << elev[i].idx << " ";
    cout << "\n";
}

void read() {
    cin >> n >> f;
    for(int i = 1; i <= n; i++) {
        cin >> elev[i].l >> elev[i].r;
        elev[i].idx = i;
        elev[i].ijump = false;
    }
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