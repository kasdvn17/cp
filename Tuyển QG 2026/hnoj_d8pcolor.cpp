#include <bits/stdc++.h>
#define MAXX 10002
using namespace std;

int n, m, curtim, res[MAXX], deg[MAXX], vis[MAXX];
int cused[8], ans;
int colidx[8];
vector<int> path[MAXX];
queue<int> q;
vector<int> ord, torev;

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
        vector<int> usedd(8, false);
        for(auto zz : path[x])
            if(res[zz]) usedd[res[zz]] = true;
        for(int i = 1; i <= 5; i++)
            if(!usedd[i]) {
                chosen = i;
                break;
            }
        if(chosen) {
            res[x] = chosen;
            continue;
        }
        for(auto v : path[x])
            if(res[v])
                colidx[res[v]] = v;
        bool found = false;
        for(int ci = 1; ci <= 5 && !found; ci++)
            for(int cj = ci + 1; cj <= 5 && !found; cj++) {
                ++curtim;
                queue<int> q;
                vis[colidx[ci]] = curtim;
                q.push(colidx[ci]);
                torev = {colidx[ci]};
                while(q.size()) {
                    int z = q.front();
                    q.pop();
                    for(auto v : path[z])
                        if(vis[v] != curtim && (res[v] == ci || res[v] == cj)) {
                            vis[v] = curtim;
                            torev.push_back(v);
                            q.push(v);
                        }
                }
                if(vis[colidx[ci]] == vis[colidx[cj]])
                    continue;
                found = true;
                for(auto xx : torev)
                    res[xx] = (res[xx] == ci ? cj : ci);
                res[x] = ci;
            }
    }
    for(int i = 1; i <= n; i++)
        if(!cused[res[i]]) cused[res[i]] = true, ans++;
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