#include <bits/stdc++.h>
#define ll long long
#define MAXX 200005
#define MAXS 1000002
using namespace std;

int n, L, R, mx;
int posL[MAXS], cursum[MAXS], divs[1000];
ll res;
int a[MAXX], minPrime[MAXS];
vector<int> posboi[MAXS];

void solve() {
    // sieve
    if(R < 2) {
        cout << 0;
        return;
    }
    L = max(L, 2);
    for(int i = 1; i <= mx; i++)
        minPrime[i] = i;
    for(int i = 2; i * i <= mx; i++)
        if(minPrime[i] == i)
            for(int j = i * i; j <= mx; j += i)
                if(minPrime[j] == j)
                    minPrime[j] = i;
    // end sieve
    for(int i = 1; i <= n; i++) {
        // gen uoc
        int sz = 1, tmp = a[i];
        divs[sz] = 1;
        posboi[divs[sz]].push_back(i);
        while(tmp > 1) {
            int pp = minPrime[tmp], cpow = 0;
            while(tmp % pp == 0) cpow++, tmp /= pp;
            int cursz = sz, cur = 1;
            for(int z = 1; z <= cpow; z++) {
                cur *= pp;
                for(int j = 1; j <= cursz; j++) {
                    divs[++sz] = divs[j] * cur;
                    posboi[divs[sz]].push_back(i);
                }
            }
        }
    }
    for(int uoc = 1; uoc <= mx; uoc++) {
        ll tot = 0;
        if(posboi[uoc].size() < 2)
            continue;
        // for tung pos j thi tim i thoa man j - R <= i <= j - L
        // sau do lay tong j - i
        // 2 con tro tim diem dau va diem cuoi
        ll tong = 0;
        int posL = 0, posR = -1;
        // cout << "check: " << uoc << " " << firstpa << "\n";
        for(int pa = 0; pa < posboi[uoc].size(); pa++) {
            int i = posboi[uoc][pa];
            while(posR + 1 < posboi[uoc].size() && posboi[uoc][posR + 1] <= i - L)
                posR++, tong += posboi[uoc][posR];
            while(posL <= posR && posboi[uoc][posL] < i - R)
                tong -= posboi[uoc][posL], posL++;
            // cout << pa << " " << i << " " << posL << " " << posR << "\n";
            if(posL <= posR) {
                // lay posL va posR
                int len = posR - posL + 1;
                // tong j - i
                tot += 1ll * i * len - tong - len;
            }
        }
        int mb = 0;
        if(uoc == 1) mb = 1;
        else {
            int cnt = 0, tmp = uoc;
            while(tmp > 1) {
                int z = minPrime[tmp];
                tmp /= z;
                cnt++;
                if(tmp % z == 0)
                    break;
            }
            if(tmp > 1) mb = 0;
            else mb = (cnt % 2 == 0 ? 1 : -1);
        }
        res += (ll)mb * tot;
    }
    cout << res;
}

void read() {
    cin >> n >> L >> R;
    for(int i = 1; i <= n; i++)
        cin >> a[i], mx = max(mx, a[i]);
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}