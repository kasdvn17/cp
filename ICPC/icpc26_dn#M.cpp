#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define endl "\n"
#define pii pair<int,int>
#define pll pair<ll,ll>
#define fi first
#define se second
#define mod 1000000007
#define inf 1000000000000000000LL
#define all(a) a.begin(), a.end()
#define pb push_back
#define MAXX 500005

struct E {
    int u, v, w;
};

int n, m, p, db[MAXX], mnn[MAXX];
int mxw;
int par[MAXX], sz[MAXX], szdb[MAXX];
pair<int, int> hello[MAXX];
int L[MAXX], R[MAXX], ans[MAXX];
pair<int, int> processes[MAXX]; // weight - idx p
E edges[MAXX];

pair<int, int> merge_max(pii x, pii y) {
    int z1 = x.first, z2 = x.second, z3 = y.first, z4 = y.second;
    int mx1 = max({z1, z2, z3, z4}), mx2 = -1e9;
    if(z1 == mx1) mx2 = max({z2, z3, z4});
    else if(z2 == mx1) mx2 = max({z1, z3, z4});
    else if(z3 == mx1) mx2 = max({z1, z2, z4});
    else if(z4 == mx1) mx2 = max({z1, z2, z3});
    return {mx1, mx2};
}

pair<int, int> merge_min(pii x, pii y) {
    int z1 = x.first, z2 = x.second, z3 = y.first, z4 = y.second;
    int mx1 = min({z1, z2, z3, z4}), mx2 = 0;
    if(z1 == mx1) mx2 = min({z2, z3, z4});
    else if(z2 == mx1) mx2 = min({z1, z3, z4});
    else if(z3 == mx1) mx2 = min({z1, z2, z4});
    else if(z4 == mx1) mx2 = min({z1, z2, z3});
    return {mx1, mx2};
}

int find_set(int u) {
    if(u == par[u])
        return u;
    return par[u] = find_set(par[u]);
}

void join(int u, int v, int st) {
    u = find_set(u);
    v = find_set(v);
    if(u == v)
        return;
    if(sz[u] > sz[v])
        swap(u, v);
    par[u] = v;
    sz[v] += sz[u];
    szdb[v] += szdb[u];
    if(st == 1) hello[v] = merge_max(hello[v], hello[u]);
}

void reset() {
    for(int i = 1; i <= n; i++)
        par[i] = i, sz[i] = 1, szdb[i] = 0, hello[i] = {0, 0};
    for(int i = 1; i <= p; i++)
        szdb[db[i]] = 1, hello[db[i]] = {i, 0};
}

bool cmped(E x, E y) {
    return x.w < y.w;
}

void solve1() {
    for(int i = 1; i <= n; i++)
        par[i] = i, sz[i] = 1, szdb[i] = 0;
    for(int i = 1; i <= p; i++)
        szdb[db[i]] = 1;
    sort(edges + 1, edges + m + 1, cmped);
    int lasttime = 0;
    for(int i = 1; i <= m; i++) {
        join(edges[i].u, edges[i].v, 2);
        int v = find_set(edges[i].u);
        if(szdb[v] > 0 && szdb[v] < p)
            lasttime = i;
    }
    for(int i = 1; i <= n; i++)
        par[i] = i, sz[i] = 1, mnn[i] = 1e9;
    for(int i = 1; i <= p; i++)
        mnn[db[i]] = i;
    for(int i = 1; i <= lasttime; i++)
        join(edges[i].u, edges[i].v, 2);
    for(int i = 1; i <= p; i++) {
        int v = find_set(db[i]);
        mnn[v] = min(mnn[v], i);
    }
    vector<pair<int, int>> vec;
    for(int i = 1; i <= p; i++) {
        int v = find_set(db[i]);
        vec.push_back({v, mnn[v]});
    }
    sort(vec.begin(), vec.end());
    vec.erase(unique(vec.begin(), vec.end()), vec.end());
    for(int i = 1; i <= p; i++) {
        int z = find_set(db[i]);
        if(z != vec.front().first) cout << vec.front().second << " ";
        else cout << vec[1].second << " ";
    }
    cout << "\n";
}

void solve2() {
    for(int i = 1; i <= p; i++)
        L[i] = 1, R[i] = mxw, ans[i] = -1;
    sort(edges + 1, edges + m + 1, cmped);
    while(true) {
        int cntproc = 0;
        for(int i = 1; i <= p; i++) {
            if(L[i] > R[i])
                continue;
            int mid = (L[i] + R[i]) >> 1;
            processes[++cntproc] = {mid, i};
        }
        if(cntproc == 0)
            break;
        reset();
        sort(processes + 1, processes + cntproc + 1);
        int l = 1, idxedges = 1;
        while(l <= cntproc) {
            int r = l;
            while(r <= cntproc && processes[l].first == processes[r].first)
                r++;
            r--;
            while(idxedges <= m && edges[idxedges].w <= processes[l].first) {
                join(edges[idxedges].u, edges[idxedges].v, 1);
                idxedges++;
            }
            for(int zz = l; zz <= r; zz++) {
                auto [mid, idxq] = processes[zz];
                int idx = db[idxq];
                idx = find_set(idx);
                if(szdb[idx] >= 2) {
                    R[idxq] = mid - 1;
                    int z = hello[idx].first;
                    if(z == idxq)
                        z = hello[idx].second;
                    ans[idxq] = z;
                }
                else
                    L[idxq] = mid + 1;
            }
            l = r + 1;
        }
    }
    for(int i = 1; i <= p; i++)
        cout << ans[i] << " ";
    cout << "\n";
}

void read() {
    mxw = 0;
    cin >> n >> m >> p;
    for(int i = 1; i <= p; i++)
        cin >> db[i];
    for(int i = 1; i <= m; i++) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
        mxw = max(mxw, edges[i].w);
    }
}

signed main() {
    cin.tie(0)->sync_with_stdio(0);
    ios_base::sync_with_stdio(false);
    
    int t;
    cin >> t;
    while(t--) {
        read();
        solve1();
        solve2();
    }
}
