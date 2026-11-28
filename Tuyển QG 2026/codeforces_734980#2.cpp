#include <bits/stdc++.h>
#define MAXX 212 * 212 + 100
using namespace std;
#define pii pair<int, int>

int n, W, H;
pair<int, int> diem[MAXX];
int res, cur, used[MAXX];
int matchX[MAXX], matchY[MAXX];
vector<int> path[MAXX];

int get(int x, int y) {
    return (x - 1) * W + y;
}

bool dfs(int u) {
    if(used[u] == cur)
        return 0;
    used[u] = cur;
    for(int v : path[u]) {
        if(matchX[v] == 0 || dfs(matchX[v])) {
            matchX[v] = u;
            matchY[u] = v;
            return 1;
        }
    }
    return 0;
}

void add(int v1, int v2) {
    path[v1].push_back(v2);
}

void solve() {
    for(int i = 1; i <= n; i++) {
        auto [x1, y1] = diem[i];
        for(int j = 1; j <= n; j++) {
            auto [x2, y2] = diem[j];

            if((x1 + y1) % 2 == 0 && (x2 + y2) % 2 == 1 && abs(x1 - x2) + abs(y1 - y2) == 1) {
                add(i, j);
            }
        }
    }
    for(cur = 1; cur <= n; cur++) {
        auto [s, t] = diem[cur];
        if((s + t) % 2 == 0 && matchY[cur] == 0) {
            int v = dfs(cur);
            res += v;
            // cout << cur << " " << v << "\n";
        }
    }
    // for(int i = 1; i <= H * W; i++)
    //     cout << i << " " << matchX[i] << "\n";
    cout << n - res;
}

void read() {
    cin >> n >> W >> H;
    for(int i = 1; i <= n; i++)
        cin >> diem[i].first >> diem[i].second;
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}