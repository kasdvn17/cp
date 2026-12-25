#include <bits/stdc++.h>
#define int long long
#define MAXX 500005
using namespace std;

int n, k, res, a[MAXX];
int pf[MAXX], active[MAXX];
int par[MAXX], sz[MAXX], lft[MAXX], rig[MAXX];
pair<int, int> elems[MAXX];

int find_set(int u) {
    if(u == par[u])
        return u;
    return par[u] = find_set(par[u]);
}

bool join(int u, int v) {
    if(!active[u] || !active[v]) return false;
    u = find_set(u);
    v = find_set(v);
    if(u == v) return false;
    if(sz[u] > sz[v]) swap(u, v);
    par[u] = v;
    sz[v] += sz[u];
    lft[v] = min(lft[v], lft[u]);
    rig[v] = max(rig[v], rig[u]);
    return true;
}

void solve() {
    sort(elems + 1, elems + n + 1);
    for(int i = 1; i <= n; i++) {
        par[i] = i;
        sz[i] = 1;
        active[i] = false;
        pf[i] = pf[i - 1] + a[i];
        lft[i] = rig[i] = i;
    }
    for(int _ = 1; _ <= n; _++) {
        auto [val, idx] = elems[_];
        // noi 2 tplt ben canh no
        active[idx] = true;
        join(idx, idx - 1);
        join(idx, idx + 1);
        if(idx == 1) {
            // chi noi duoc tplt ben phai
            // dem so luong r sao cho K * a[1] >= pf[r]
            int z = k * a[1];
            int lo = 1, hi = rig[find_set(idx)], ans = 1;
            while(lo <= hi) {
                int mid = (lo + hi) >> 1;
                if(pf[mid] <= z) ans = mid, lo = mid + 1;
                else hi = mid - 1;
            }
            res += ans;
        } else if(idx == n) {
            // chi noi duoc tplt ben trai
            // dem so luong l sao cho K * a[n] >= pf[n] - pf[l - 1]
            int z = pf[n] - k * a[n];
            // pf[l - 1] >= z
            int lo = lft[find_set(idx)], hi = n, ans = hi;
            while(lo <= hi) {
                int mid = (lo + hi) >> 1;
                if(pf[mid - 1] >= z) ans = mid, hi = mid - 1;
                else lo = mid + 1;
            }
            res += n - ans + 1;
        } else {
            // noi 2 tplt luon
            int loz = lft[find_set(idx)], roz = rig[find_set(idx)];
            if(idx - loz < roz - idx) {
                // ben trai be hon
                for(int l = loz; l <= idx; l++) {
                    // tim r xa nhat sao cho K * a[idx] >= pf[r] - pf[l - 1]
                    // K * a[idx] + pf[l - 1] >= pf[r]
                    int z = k * a[idx] + pf[l - 1];
                    int lo = idx + 1, hi = roz, ans = idx;
                    while(lo <= hi) {
                        int mid = (lo + hi) >> 1;
                        if(z >= pf[mid]) ans = mid, lo = mid + 1;
                        else hi = mid - 1;
                    }
                    res += ans - idx;
                }
                // xu ly chinh thang idx
                // tim l xa nhat sao cho K * a[idx] >= pf[idx] - pf[l - 1]
                // <=> pf[l - 1] >= pf[idx] - K * a[idx];
                int z = pf[idx] - k * a[idx];
                int lo = loz, hi = idx, ans = idx;
                while(lo <= hi) {
                    int mid = (lo + hi) >> 1;
                    if(pf[mid - 1] >= z) ans = mid, hi = mid - 1;
                    else lo = mid + 1;
                }
                res += idx - ans + 1;
            } else {
                // ben phai be hon
                for(int r = idx; r <= roz; r++) {
                    // tim l be nhat sao cho k * a[idx] >= pf[r] - pf[l - 1]
                    // pf[l - 1] >= pf[r] - k * a[idx]
                    int z = pf[r] - k * a[idx];
                    int lo = loz, hi = idx - 1, ans = idx;
                    while(lo <= hi) {
                        int mid = (lo + hi) >> 1;
                        if(pf[mid - 1] >= z) ans = mid, hi = mid - 1;
                        else lo = mid + 1;
                    }
                    res += idx - ans;
                }
                // xu ly chinh thang idx
                // tim r xa nhat sao cho k * a[idx] >= pf[r] - pf[idx - 1]
                // <=> pf[r] <= k * a[idx] + pf[idx - 1]
                int z = k * a[idx] + pf[idx - 1];
                int lo = idx, hi = roz, ans = idx;
                while(lo <= hi) {
                    int mid = (lo + hi) >> 1;
                    if(pf[mid] <= z) ans = mid, lo = mid + 1;
                    else hi = mid - 1;
                }
                res += ans - idx + 1;
            }
        }
    }
    cout << res;
}

void read() {
    cin >> n >> k;
    for(int i = 1; i <= n; i++)
        cin >> a[i], elems[i] = {a[i], i};
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}