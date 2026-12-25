#include <bits/stdc++.h>
#define int long long
#define MAXX 500002
using namespace std;

int n, m, q;
pair<int, int> queries[MAXX];
set<int> cot, hang;
multiset<int> lencot, lenhang;

void solve() {
    cot.insert(0);
    cot.insert(n);
    hang.insert(0);
    hang.insert(m);
    // okkk
    lencot.insert(n);
    lenhang.insert(m);
    while(q--) {
        int type, idx;
        cin >> type >> idx;
        if(type == 1) {
            if(cot.count(idx))
                continue;
            auto v1 = cot.lower_bound(idx);
            auto vl = prev(v1);
            lencot.erase(lencot.find((*v1) - (*vl)));
            lencot.insert(idx - (*vl));
            lencot.insert((*v1) - idx);
            cot.insert(idx);
        } else {
            if(hang.count(idx))
                continue;
            auto v1 = hang.lower_bound(idx);
            auto vl = prev(v1);
            lenhang.erase(lenhang.find((*v1) - (*vl)));
            lenhang.insert(idx - (*vl));
            lenhang.insert((*v1) - idx);
            hang.insert(idx);
        }
        int ans = (*lencot.rbegin()) * (*lenhang.rbegin());
        cout << ans << "\n";
    }
}

void read() {
    cin >> n >> m >> q;
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}