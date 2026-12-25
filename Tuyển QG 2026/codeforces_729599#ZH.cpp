#include <bits/stdc++.h>
#define ll long long
#define MAXX 500005
#define MAXS 10000009
using namespace std;

int n, mx, a[MAXX];
int divs[10000];
ll res, cnt[MAXS];
int occ[MAXS], minPrime[MAXS];

void sieve() {
    mx += 2;
    for(int i = 0; i <= mx; i++)
        minPrime[i] = i;
    for(int i = 2; i * i <= mx; i++)
        if(minPrime[i] == i)
            for(int j = i * i; j <= mx; j += i)
                if(minPrime[j] == j)
                    minPrime[j] = i;
}

void process(ll curcnt, int x, int ai) {
    if(x == ai) res = res + curcnt;
    else res = res + cnt[x];
    cnt[ai] = cnt[ai] + occ[x];
}

void solve() {
    sieve();
    for(int i = 1; i <= n; i++) {
        ll curcnt = cnt[a[i]];
        // gen uoc
        int sz = 1, tmp = a[i];
        divs[sz] = 1;
        while(a[i] > 1) {
            int p = minPrime[a[i]];
            int cnt = 0;
            while(a[i] % p == 0) cnt++, a[i] /= p;
            int cursz = sz, cur = 1;
            for(int cpow = 1; cpow <= cnt; cpow++) {
                cur *= p;
                for(int j = 1; j <= cursz; j++) {
                    divs[++sz] = divs[j] * cur;
                }
            }
        }
        for(int i = 1; i <= sz; i++)
            process(curcnt, divs[i], tmp);
        occ[tmp]++;
    }
    cout << res;
}

void read() {
    cin >> n;
    for(int i = 1; i <= n; i++) {
        cin >> a[i];
        mx = max(mx, a[i]);
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}