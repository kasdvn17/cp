#include <bits/stdc++.h>
#define MAXX 200005
using namespace std;

int n, q;
int a[MAXX], b[MAXX];
bool active[MAXX];
int par[MAXX], sz[MAXX], rig[MAXX];

int find_set(int u) {
    if(u == par[u])
        return u;
    return par[u] = find_set(par[u]);
}

void join(int u, int v) {
    if(!active[u] || !active[v])
        return;
    u = find_set(u);
    v = find_set(v);
    if(u == v)
        return;
    if(sz[u] > sz[v])
        swap(u, v);
    par[u] = v;
    rig[v] = max(rig[v], rig[u]);
    sz[v] += sz[u];
}

void activate(int u) {
    active[u] = true;
    if(u > 1) join(u, u - 1);
    if(u < n) join(u, u + 1);
}

void solve() {
    for(int i = 1; i <= n; i++)
        par[i] = i, sz[i] = 1, rig[i] = i;
    for(int i = 1; i <= n; i++)
        if(a[i] == 1) activate(i);
    for(int i = 1; i <= q; i++) {
        int from = b[i], cnt = 0;
        vector<int> inactive;
        while(from <= n) {
            if(active[from]) {
                int zz = find_set(from);
                int rigmost = rig[zz];
                cnt += rigmost - from + 1;
                from = rigmost + 1;
            } else {
                if(a[from] == 2)
                    inactive.push_back(from);
                int nxt = from + a[from];
                a[from]--;
                cnt++;
                from = nxt;                    
            }
        }
        cout << cnt << "\n";
        for(auto x : inactive)
            activate(x);//, cout << "activated: " << x << "\n";
    }
}

void read() {
    cin >> n >> q;
    for(int i = 1; i <= n; i++)
        cin >> a[i];
    for(int i = 1; i <= q; i++)
        cin >> b[i];
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}