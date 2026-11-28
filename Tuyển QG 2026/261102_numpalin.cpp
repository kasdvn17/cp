#include <bits/stdc++.h>
#define int long long
#define MAXX 400005
#define BASE 311
#define MOD 1000000007
using namespace std;

struct PH {
    int type, idx, l, r;
    // type: l -> mid || mid + 1 -> r
    // idx: origin query
};

int n, m, res[MAXX], A[MAXX];
int hashh[MAXX], hashhng[MAXX], P[MAXX];
int pref[MAXX];
int bitcnt[MAXX], bitsl[MAXX], bittidx[MAXX];
int cnt[MAXX];
char s[MAXX];
pair<int, int> queries[MAXX];
vector<pair<int, int>> arq[MAXX];
vector<PH> procs;

int get(int i, int j) {
  return (((hashh[j] - hashh[i - 1] * P[j - i + 1]) % MOD) + MOD) % MOD;
}

int getng(int i, int j) {
    return (((hashhng[i] - hashhng[j + 1] * P[j - i + 1]) % MOD) + MOD) % MOD;
}

bool check(int x, int mid) {
    if(x < mid)
        return false;
    if(x + mid - 1 > n)
        return false;
    return get(x - mid + 1, x) == getng(x, x + mid - 1);
}

bool cmp1(PH x, PH y) {
    return x.l < y.l;
}

bool cmp2(PH x, PH y) {
    return x.r > y.r;
}

void update(int idx, int val, int bit[MAXX]) {
    while(idx <= 2 * n) {
        bit[idx] += val;
        idx += idx & (-idx);
    }
}

int query(int idx, int bit[MAXX]) {
    int res = 0;
    while(idx > 0) {
        res += bit[idx];
        idx -= idx & (-idx);
    }
    return res;
}

void odd() {
    memset(pref, 0, sizeof(pref));
    for(int i = 1; i <= n; i++) {
        int l = 1, r = n;
        cnt[i] = 1;
        while(l <= r) {
            int mid = (l + r) >> 1;
            if(check(i, mid))
                cnt[i] = mid, l = mid + 1;
            else
                r = mid - 1;
        }
        A[i] = i - cnt[i] + 1;
        pref[i] = pref[i - 1] + cnt[i];
    }
    procs.clear();
    for(int i = 1; i <= m; i++) {
        int l = queries[i].first;
        int r = queries[i].second;
        int mid = (l + r) >> 1;
        procs.push_back({1, i, l, mid});
        if(mid + 1 <= r)
            procs.push_back({2, i, mid + 1, r});
    }
    vector<int> ord(n);
    iota(ord.begin(), ord.end(), 1);
    sort(ord.begin(), ord.end(), [](int x, int y) {
        return A[x] < A[y];
    });
    sort(procs.begin(), procs.end(), cmp1);
    fill(bitcnt, bitcnt + 2 * n + 1, 0);
    fill(bitsl, bitsl + 2 * n + 1, 0);
    int idx = 0;
    for(auto x : procs) {
        if(x.type == 2)
            continue;
        while(idx < n && A[ord[idx]] < x.l) {
            int i = ord[idx++];
            update(i, 1, bitcnt);
            update(i, A[i], bitsl);
        }
        int sl = query(x.r, bitcnt)
               - query(x.l - 1, bitcnt);
        int sum = query(x.r, bitsl)
                - query(x.l - 1, bitsl);
        res[x.idx] += pref[x.r] - pref[x.l - 1]
                    - (x.l * sl - sum);
    }
    for(int i = 1; i <= n; i++)
        A[i] = i + cnt[i] - 1;
    sort(ord.begin(), ord.end(), [](int x, int y) {
        return A[x] > A[y];
    });
    sort(procs.begin(), procs.end(), cmp2);
    fill(bitcnt, bitcnt + 2 * n + 1, 0);
    fill(bitsl, bitsl + 2 * n + 1, 0);
    idx = 0;
    for(auto x : procs) {
        if(x.type == 1)
            continue;
        while(idx < n && A[ord[idx]] > x.r) {
            int i = ord[idx++];
            update(i, 1, bitcnt);
            update(i, A[i], bitsl);
        }
        int sl = query(x.r, bitcnt)
               - query(x.l - 1, bitcnt);
        int sum = query(x.r, bitsl)
                - query(x.l - 1, bitsl);
        res[x.idx] += pref[x.r] - pref[x.l - 1]
                    - (sum - x.r * sl);
    }
}

void even() {
    memset(pref, 0, sizeof(pref));
    for(int i = 1; i <= n; i++) {
        int l = 1, r = min(i, n - i);
        cnt[i] = 0;
        while(l <= r) {
            int mid = (l + r) >> 1;
            if(get(i - mid + 1, i) == getng(i + 1, i + mid))
                cnt[i] = mid, l = mid + 1;
            else
                r = mid - 1;
        }
        A[i] = i - cnt[i] + 1;
        pref[i] = pref[i - 1] + cnt[i];
    }
    procs.clear();
    for(int i = 1; i <= m; i++) {
        int l = queries[i].first;
        int r = queries[i].second;
        int mid = (l + r - 1) >> 1;
        if(l <= mid)
            procs.push_back({1, i, l, mid});
        if(mid + 1 <= r - 1)
            procs.push_back({2, i, mid + 1, r - 1});
    }
    vector<int> ord(n);
    iota(ord.begin(), ord.end(), 1);
    sort(ord.begin(), ord.end(), [](int x, int y) {
        return A[x] < A[y];
    });
    sort(procs.begin(), procs.end(), cmp1);
    fill(bitcnt, bitcnt + 2 * n + 1, 0);
    fill(bitsl, bitsl + 2 * n + 1, 0);
    int idx = 0;
    for(auto x : procs) {
        if(x.type == 2)
            continue;
        while(idx < n && A[ord[idx]] < x.l) {
            int i = ord[idx++];
            update(i, 1, bitcnt);
            update(i, A[i], bitsl);
        }
        int sl = query(x.r, bitcnt)
               - query(x.l - 1, bitcnt);
        int sum = query(x.r, bitsl)
                - query(x.l - 1, bitsl);
        res[x.idx] += pref[x.r] - pref[x.l - 1]
                    - (x.l * sl - sum);
    }
    for(int i = 1; i <= n; i++)
        A[i] = i + cnt[i] - 1;
    sort(ord.begin(), ord.end(), [](int x, int y) {
        return A[x] > A[y];
    });
    sort(procs.begin(), procs.end(), cmp2);
    fill(bitcnt, bitcnt + 2 * n + 1, 0);
    fill(bitsl, bitsl + 2 * n + 1, 0);
    idx = 0;
    for(auto x : procs) {
        if(x.type == 1)
            continue;
        while(idx < n && A[ord[idx]] > x.r) {
            int i = ord[idx++];
            update(i, 1, bitcnt);
            update(i, A[i], bitsl);
        }
        int sl = query(x.r, bitcnt)
               - query(x.l - 1, bitcnt);
        int sum = query(x.r, bitsl)
                - query(x.l - 1, bitsl);
        res[x.idx] += pref[x.r] - pref[x.l - 1]
                    - (sum - x.r * sl);
    }
}

void solve() {
    P[0] = 1;
    for(int i = 1; i <= n; i++)
        P[i] = (P[i - 1] * BASE) % MOD;
    for(int i = 1; i <= n; i++)
        hashh[i] = ((hashh[i - 1] * BASE % MOD) + s[i] - 'a' + 1 + MOD) % MOD;
    for(int i = n; i >= 1; i--)
        hashhng[i] = ((hashhng[i + 1] * BASE % MOD) + s[i] - 'a' + 1 + MOD) % MOD;
    odd();
    even();
    for(int i = 1; i <= m; i++)
        cout << res[i] << "\n";
}

void read() {
    string str;
    cin >> n >> m >> str;
    for(int i = 1; i <= n; i++)
        s[i] = str[i - 1];
    for(int i = 1; i <= m; i++)
        cin >> queries[i].first >> queries[i].second, arq[queries[i].second].push_back({queries[i].first, i});
}

void file() {
    if(fopen("NUMPALIN.INP", "r")) {
        freopen("NUMPALIN.INP", "r", stdin);
        freopen("NUMPALIN.OUT", "w", stdout);
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    file();
    read();
    solve();
}