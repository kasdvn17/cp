#include <bits/stdc++.h>
#define int long long
#define MAXX 100002
using namespace std;

struct C {
    int u, v, w, c, ori;
};

int n, m, k;
int par[MAXX], sz[MAXX];
C canh[MAXX];

bool cmp(C x, C y) {
    if(x.w != y.w) return x.w < y.w;
    return x.c > y.c;
}

int find_set(int u) {
    if(u == par[u])
        return u;
    return par[u] = find_set(par[u]);
}

void join(int u, int v) {
    u = find_set(u);
    v = find_set(v);
    if(u == v)
        return;
    if(sz[u] > sz[v])
        swap(u, v);
    par[u] = v;
    sz[v] += sz[u];
}

pair<int, int> check(int lambda) {
    // cout << "check: " << lambda << "\n";
    for(int i = 1; i <= m; i++)
        if(canh[i].c == 1) canh[i].w = canh[i].ori - lambda;
    sort(canh + 1, canh + m + 1, cmp);
    int tot = 0, szk = 0;
    for(int i = 1; i <= n; i++)
        par[i] = i, sz[i] = 1;
    for(int i = 1; i <= m; i++) {
        if(find_set(canh[i].u) == find_set(canh[i].v))
            continue;
        // cout << canh[i].u << " " << canh[i].v << " " << canh[i].c << " " << canh[i].w << "\n";
        tot += canh[i].w;
        if(canh[i].c == 1) szk++;
        join(canh[i].u, canh[i].v);
    }
    return {tot, szk};
}


void solve() {
    int l = -1e9, r = 1e9, ans = 0;
    while(l <= r) {
        int mid = (l + r) >> 1;
        pair<int, int> chk = check(mid);
        if(chk.second >= k) ans = mid, r = mid - 1;
        else l = mid + 1;
    }
    pair<int, int> fchk = check(ans);
    cout << fchk.first + ans * k;
}

void read() {
    cin >> n >> m >> k;
    for(int i = 1; i <= m; i++)
        cin >> canh[i].u >> canh[i].v >> canh[i].w >> canh[i].c, canh[i].ori = canh[i].w;
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}