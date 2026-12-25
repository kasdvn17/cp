#include <bits/stdc++.h>
#define int long long
#define MAXX 500005
using namespace std;

struct NM {
    int c, d;
};

struct DL {
    int a, b;
};

int n, m, ans;
int _cur, L[MAXX], R[MAXX];
vector<NM> nmtu; // xet j, ton tai i ma c[i] <= c[j] && d[i] <= d[j] thi bo j
vector<DL> dltu;
NM nhamay[MAXX];
DL daily[MAXX];

int cost(int dl, int nm) {
    DL vdl = dltu[dl];
    NM vnm = nmtu[nm];
    return (vdl.a - vnm.c) * (vdl.b - vnm.d);
}

bool cmp1(NM x, NM y) {
    return make_pair(x.c, x.d) < make_pair(y.c, y.d);
}

bool cmp2(DL x, DL y) {
    return make_pair(x.a, x.b) > make_pair(y.a, y.b);
}

void dnc(int l, int r, int optL, int optR) {
    // cout << "dnc: " << l << " " << r << " " << optL << " " << optR << "\n";
    if(l > r)
        return;
    int mid = (l + r) >> 1, best = -1;
    // cout << max(L[mid], optL) << " " << min(R[mid], optR) << "\n";
    for(int i = max(L[mid], optL); i <= min(R[mid], optR); i++) {
        int cc = cost(mid, i);
        if(best == -1 || cc > cost(mid, best))
            best = i;
    }
    // cout << best << "\n";
    if(best != -1)
        ans = max(ans, cost(mid, best));
    dnc(l, mid - 1, optL, best);
    dnc(mid + 1, r, best, optR);
}

void solve() {
    // tim (a - c) * (b - d) lon nhat
    // a * b - a * d - b * c + c * d
    sort(nhamay + 1, nhamay + n + 1, cmp1);
    sort(daily + 1, daily + m + 1, cmp2);
    _cur = 1e9 + 1;
    for(int i = 1; i <= n; i++) {
        if(_cur > nhamay[i].d) nmtu.push_back(nhamay[i]);
        _cur = min(_cur, nhamay[i].d);
    }
    _cur = 0;
    for(int i = 1; i <= m; i++) {
        if(_cur < daily[i].b) {
            // check not
            auto [a, b] = daily[i];
            // a >= c && b >= d
            int lef = -1, rig = nmtu.size();
            // lef trc, tim thang cuoi cung ma c <= a
            int lo = 0, hi = nmtu.size() - 1;
            while(lo <= hi) {
                int mid = (lo + hi) >> 1;
                if(nmtu[mid].c <= a) lef = mid, lo = mid + 1;
                else hi = mid - 1;
            }
            // rig, tim thang dau tien ma d <= b
            lo = 0, hi = nmtu.size() - 1;
            while(lo <= hi) {
                int mid = (lo + hi) >> 1;
                if(nmtu[mid].d <= b) rig = mid, hi = mid - 1;
                else lo = mid + 1;
            }
            if(lef >= rig)
                dltu.push_back(daily[i]), L[dltu.size() - 1] = rig, R[dltu.size() - 1] = lef;
        }
        _cur = max(_cur, daily[i].b);
    }
    reverse(dltu.begin(), dltu.end());
    reverse(L, L + dltu.size());
    reverse(R, R + dltu.size());
    // first tang dan, second giam dan voi nmtu va dltu
    dnc(0, (int)dltu.size() - 1, 0, (int)nmtu.size() - 1);
    cout << ans;
}

void read() {
    cin >> n >> m;
    for(int i = 1; i <= n; i++)
        cin >> nhamay[i].c >> nhamay[i].d;
    for(int i = 1; i <= m; i++)
        cin >> daily[i].a >> daily[i].b;
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}