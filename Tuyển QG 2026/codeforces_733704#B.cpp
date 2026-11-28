#include <bits/stdc++.h>
#define int long long
#define MAXN 205
#define MAXX 50005
#define INF 1000000000000000000
using namespace std;

struct E {
    int u, v, c, d;
};

int n, m;
int F1[MAXN], Fn[MAXN], G1[MAXN], Gn[MAXN], tmp[MAXN];
int tr1[MAXN], trn[MAXN];
int min1[MAXN][MAXN], min2[MAXN][MAXN], id1[MAXN][MAXN], adj[MAXN][MAXN];
bool vis[MAXN], on1[MAXX], onn[MAXX];
E edges[MAXX];

void dijkstra(int x, int d[MAXN], bool rev, int trace[MAXN]) {
    for(int i = 1; i <= n; i++) {
        d[i] = INF;
        vis[i] = false;
        if(trace) trace[i] = 0;
    }
    d[x] = 0;
    for(int iter = 1; iter <= n; iter++) {
        int u = -1;
        for(int i = 1; i <= n; i++)
            if(!vis[i] && (u == -1 || d[i] < d[u]))
                u = i;
        if(u == -1 || d[u] == INF)
            break;
        vis[u] = true;

        for(int v = 1; v <= n; v++) {
            int w = rev ? adj[v][u] : adj[u][v];
            if(w < INF && d[u] + w < d[v]) {
                d[v] = d[u] + w;
                if(trace)
                    trace[v] = rev ? id1[v][u] : id1[u][v];
            }
        }
    }
}

void solve() {
    for(int i = 1; i <= n; i++)
        for(int j = 1; j <= n; j++)
            adj[i][j] = min1[i][j];
    
    dijkstra(1, F1, false, tr1);
    dijkstra(n, Fn, false, trn);
    dijkstra(1, G1, true, nullptr);
    dijkstra(n, Gn, true, nullptr);
    if(F1[n] < INF) {
        int cur = n;
        while(cur != 1) {
            int idx = tr1[cur];
            on1[idx] = true;
            cur = edges[idx].u;
        }
    }
    if(Fn[1] < INF) {
        int cur = 1;
        while(cur != n) {
            int idx = trn[cur];
            onn[idx] = true;
            cur = edges[idx].u;
        }
    }
    int ans = INF;
    if(F1[n] < INF && Fn[1] < INF)
        ans = F1[n] + Fn[1];
    for(int i = 1; i <= m; i++) {
        auto [u, v, c, d] = edges[i];
        int d1n, dn1;
        if(!on1[i] && !onn[i]) {
            d1n = F1[n];
            if(F1[v] < INF && Gn[u] < INF)
                d1n = min(d1n, F1[v] + c + Gn[u]);
            dn1 = Fn[1];
            if(Fn[v] < INF && G1[u] < INF)
                dn1 = min(dn1, Fn[v] + c + G1[u]);
        } else {
            int old_uv = adj[u][v];
            int old_vu = adj[v][u];

            if(id1[u][v] == i)
                adj[u][v] = min2[u][v];
            adj[v][u] = min(adj[v][u], c);

            if(on1[i]) {
                dijkstra(1, tmp, false, nullptr);
                d1n = tmp[n];
            } else {
                d1n = F1[n];
                if(F1[v] < INF && Gn[u] < INF)
                    d1n = min(d1n, F1[v] + c + Gn[u]);
            }

            if(onn[i]) {
                dijkstra(n, tmp, false, nullptr);
                dn1 = tmp[1];
            } else {
                dn1 = Fn[1];
                if(Fn[v] < INF && G1[u] < INF)
                    dn1 = min(dn1, Fn[v] + c + G1[u]);
            }

            adj[u][v] = old_uv;
            adj[v][u] = old_vu;
        }

        if(d1n < INF && dn1 < INF)
            ans = min(ans, d1n + dn1 + d);
    }
    if(ans >= INF) cout << -1 << "\n";
    else cout << ans << "\n";
}

void read() {
    cin >> n >> m;
    for(int i = 1; i <= n; i++)
        for(int j = 1; j <= n; j++)
            min1[i][j] = min2[i][j] = INF;
    for(int i = 1; i <= m; i++) {
        cin >> edges[i].u >> edges[i].v >> edges[i].c >> edges[i].d;
        auto [u, v, c, d] = edges[i];
        if(c < min1[u][v]) {
            min2[u][v] = min1[u][v];
            min1[u][v] = c;
            id1[u][v] = i;
        } else if(c < min2[u][v]) {
            min2[u][v] = c;
        }
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}

/*
bài này ta sẽ dijkstra từ 1 đến n và từ n về 1 trên đồ thị gốc; làm 1 đồ thị đảo và đảo chiều cạnh gốc

F1[x] là đồ thị gốc 1 đi tất cả các đỉnh; Fn[x]: đồ thị gốc từ n đi tất cả các đỉnh
G1[x] và Gn[x] là đảo ngược lại

khi ta dijkstra từ 1 đến n ta sẽ làm được đường đi đi qua tối đa n - 1 cạnh, với mỗi cạnh này ta sẽ dijkstra lại từ 1 đến n tìm đường đi ngắn nhất mà ko có cạnh này

ans: for từng cạnh từ 1 đến n
giả sử ta sẽ đảo cạnh này: (u, v) => (v, u)
- nếu cạnh này nằm trong dường đi ngắn nhất từ 1 => n ban đầu và ko nằm trong đường còn lại, ta sẽ tìm đường đi ngắn tiếp theo mà ko có cạnh này (dã tính ở trên) + min(Fn[1], Fn[v] + C[i] + D[i] + G1[u])
- nếu cạnh này nằm trong đường đi ngắn nhất từ n => 1 ban đầu và ko nằm trong đường còn lại, ta sẽ tìm đường đi ngắn tiếp theo mà ko có cạnh này (đã tính ở trên) trên đường ngược từ n => 1 rồi + min(F1[n], F1[v] + Gn[u] + C + D)
- nếu cạnh này nằm trong đường đi ngắn nhất của 2 đường thì tương tự: min 2 đường đi ngắn nhất tiếp theo + ddnn nếu đảo chiều
- tương tự với th còn lại
*/