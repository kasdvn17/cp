#include <bits/stdc++.h>
#define int long long
using namespace std;

int x1, _y1, x2, y2, x3, y3;
vector<pair<int, char>> length[5];

bool check(int x, int y) {
    if(x == 1 && y == 0) return false;
    if(x == 0 && y == 1) return false;
    if(x == 1 && y == 1) return false;
    return true;
}

void proc(int p, int q, vector<pair<int, char>>& vec) {
    while(check(p, q)) {
        if(p < q) {
            int stepp = floor((q - 1) / p);
            vec.push_back({stepp, 'L'});
            q %= p;
        } else {
            int stepp = floor((p - 1) / q);
            vec.push_back({stepp, 'R'});
            p %= q;
        }
    }
}

int lca(vector<pair<int, char>> x, vector<pair<int, char>> y) {
    int tot = 0;
    for(int i = 0; i < min(x.size(), y.size()); i++) {
        if(x[i] != y[i]) {
            if(x[i].second != y[i].second)
                return tot;
            tot += min(x[i].first, y[i].first);
            return tot;
        }
        tot += x[i].first;
    }
    return tot;
}

int depth(vector<pair<int, char>> vec) {
    int tot = 0;
    for(auto [x, _] : vec)
        tot += x;
    return tot;
}

void solve() {
    proc(x1, _y1, length[1]);
    proc(x2, y2, length[2]);
    proc(x3, y3, length[3]);
    int res = depth(length[1]) + depth(length[2]) - 2 * lca(length[1], length[2])
    + depth(length[2]) + depth(length[3]) - 2 * lca(length[2], length[3])
    + depth(length[1]) + depth(length[3]) - 2 * lca(length[1], length[3]);
    res /= 2;
    cout << res;
}

void read() {
    cin >> x1 >> _y1 >> x2 >> y2 >> x3 >> y3;
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}