#include <bits/stdc++.h>
#define int long long
#define MAXX 300005
using namespace std;

int n, m, deg, cntscc;
int a[MAXX], vis[MAXX], num[MAXX], low[MAXX], scc[MAXX], res[MAXX];
int col[MAXX][2];
vector<int> path[MAXX];
stack<int> st;

int get(int x, int v) {
    if(v == 0) return x;
    return x + n;
}

void dfs(int x) {
    num[x] = low[x] = ++deg;
    st.push(x);
    for(auto v : path[x]) {
        if(vis[v])
            continue;
        if(!num[v]) {
            dfs(v);
            low[x] = min(low[x], low[v]);
        } else
            low[x] = min(low[x], num[v]);
    }
    if(num[x] == low[x]) {
        cntscc++;
        int z;
        do {
            z = st.top();
            st.pop();
            scc[z] = cntscc;
            vis[z] = true;
        } while(z != x);
    }
}

void solve() {
    for(int i = 1; i <= n; i++) {
        col[i][0] = 0, col[i][1] = 1;
        if(a[i] == 0) col[i][0] = 2;
        else if(a[i] == 1) col[i][1] = 2;
    }
    for(int i = 1; i <= m; i++) {
        int u, v;
        cin >> u >> v;
        for(int su = 0; su < 2; su++)
            for(int sv = 0; sv < 2; sv++) {
                if(col[u][su] == col[v][sv]) {
                    int du = 1 - su, dv = 1 - sv;
                    path[get(u, su)].push_back(get(v, dv));
                    path[get(v, sv)].push_back(get(u, du));
                }
            }
    }
    for(int i = 1; i <= 2 * n; i++)
        if(!vis[i])
            dfs(i);
    for(int i = 1; i <= n; i++) {
        if(scc[get(i, 0)] == scc[get(i, 1)]) {
            cout << "Impossible";
            return;
        }
        if(scc[get(i, 0)] < scc[get(i, 1)])
            res[i] = col[i][0];
        else
            res[i] = col[i][1];
    }
    for(int i = 1; i <= n; i++) {
        int x = res[i];
        if(x == 0) cout << "R";
        else if(x == 1) cout << "G";
        else cout << "B";
    }
}

void read() {
    cin >> n >> m;
    string str;
    cin >> str;
    for(int i = 1; i <= n; i++) {
        char v = str[i - 1];
        if(v == 'R') a[i] = 0;
        else if(v == 'G') a[i] = 1;
        else a[i] = 2;
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}