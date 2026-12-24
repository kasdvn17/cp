#include <bits/stdc++.h>
#define int long long
#define MAXX 200005
#define tiii tuple<int, int, int>
using namespace std;

struct H {
    int cost, mx;
};

int n, validcnt, k;
multiset<int> st;
H a[MAXX];
priority_queue<tiii, vector<tiii>, greater<tiii>> pq;
// tong hien tai - lay bao nhieu cua thang nay - dang xet thang nao

bool cmp(H x, H y) {
    return x.cost < y.cost;
}

void solve() {
    n = validcnt;
    sort(a + 1, a + n + 1, cmp);
    int slb0 = 1, lstidx = 0;
    for(int i = 1; i <= n; i++)
        if(a[i].cost == 0) {
            slb0 *= (a[i].mx + 1);
            if(slb0 >= k)
                break;
            lstidx = i;
        }
    if(slb0 >= k) {
        cout << 0;
        return;
    }
    k = (k - 1) / slb0;
    lstidx++;
    if(lstidx <= n) pq.push({a[lstidx].cost, 1, lstidx});
    int cnt = 0;
    while(pq.size()) {
        auto [tot, lay, pos] = pq.top();
        pq.pop();
        cnt++;
        if(cnt == k) {
            cout << tot;
            return;
        }
        if(lay < a[pos].mx)
            pq.push({tot + a[pos].cost, lay + 1, pos});
        if(pos < n) {
            pq.push({tot + a[pos + 1].cost, 1, pos + 1});
            if(lay == 1) pq.push({tot - a[pos].cost + a[pos + 1].cost, 1, pos + 1});
        }
    }
}

void read() {
    cin >> n >> k;
    for(int i = 1; i <= n; i++) {
        int u, v;
        cin >> u >> v;
        if(v > 0) a[++validcnt] = {u, v};
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}