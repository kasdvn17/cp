#include <bits/stdc++.h>
#define MAXX 300005

using namespace std;

int n, m, res[MAXX], deg[MAXX];
int cused[8], ans;
int used[MAXX][8];
vector<int> path[MAXX];
queue<int> q;
vector<int> ord;

void solve() {
    for(int i = 1; i <= n; i++)
        if(deg[i] <= 5)
            q.push(i);
    while(q.size()) {
        int z = q.front();
        q.pop();
        ord.push_back(z);
        for(auto v : path[z]) {
            deg[v]--;
            if(deg[v] == 5)
                q.push(v);
        }
    }
    reverse(ord.begin(), ord.end());
    for(auto x : ord) {
        int chosen = 0;
        for(int i = 1; i <= 6; i++)
            if(!used[x][i]) {
                chosen = i;
                break;
            }
        for(auto zz : path[x])
            used[zz][chosen] = true;
        res[x] = chosen;
        if(!cused[chosen])
            cused[chosen] = true, ans++;
    }
    cout << ans << "\n";
    for(int i = 1; i <= n; i++)
        cout << res[i] << " ";
}

void read() {
    cin >> n >> m;
    for(int i = 1; i <= m; i++) {
        int u, v;
        cin >> u >> v;
        path[u].push_back(v);
        path[v].push_back(u);
        deg[u]++, deg[v]++;
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}