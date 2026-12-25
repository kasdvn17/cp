#include <bits/stdc++.h>
#define MAXX 500005
#define ll long long
using namespace std;

int n, a[MAXX], active[MAXX];
ll res;
int par[MAXX], sz[MAXX], lft[MAXX], rig[MAXX];
vector<int> occurs[MAXX];
set<int> pos, tmp;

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
    lft[v] = min(lft[v], lft[u]);
    rig[v] = max(rig[v], rig[u]);
    sz[v] += sz[u];
}

void reset() {
    pos = tmp;
    for(int i = 1; i <= n; i++)
        par[i] = lft[i] = rig[i] = i, sz[i] = 1, active[i] = false;
}

void add(int _) {
    set<int> pars;
    for(auto x : occurs[_]) {
        active[x] = true;
        if(x > 1) join(x, x - 1);
        if(x < n) join(x, x + 1);
        pars.insert(find_set(x));
        pos.insert(x);
    }
    for(auto block : pars) {
        int L = lft[block], R = rig[block], len = R - L + 1;
        if(len > 1) {
            int lenL = L - (*(--pos.lower_bound(L))) - 1;
            int lenR = (*pos.upper_bound(R)) - R - 1;
            if(lenL > lenR) swap(lenL, lenR);
            if(lenL >= len - 1) res += len - 1;
            else if(lenL + lenR >= len) res += min(lenL, lenL + lenR - len + 1);
        }
        int lenL = R - (*(--(upper_bound(occurs[_].begin(), occurs[_].end(), R)))) + 1;
        int lenR = (*pos.upper_bound(R)) - R - 1;
        if(lenR >= lenL)
            res += min(len, lenR) - lenL + 1;
    }
}

void solve() {
    for(int i = 1; i <= n; i++)
        occurs[a[i]].push_back(i);
    tmp.insert(0);
    tmp.insert(n + 1);
    // be => lon
    reset();
    for(int i = 1; i <= n; i++)
        add(i);
    // lon => be
    reset();
    for(int i = n; i >= 1; i--)
        add(i);
    cout << res;
}

void read() {
    cin >> n;
    for(int i = 1; i <= n; i++)
        cin >> a[i];
}

void normalize() {
    vector<int> vec;
    for(int i = 1; i <= n; i++)
        vec.push_back(a[i]);
    sort(vec.begin(), vec.end());
    vec.erase(unique(vec.begin(), vec.end()), vec.end());
    for(int i = 1; i <= n; i++)
        a[i] = lower_bound(vec.begin(), vec.end(), a[i]) - vec.begin() + 1;
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    normalize();
    solve();
}