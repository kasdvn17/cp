#include <bits/stdc++.h>
#define MAXX 200000
using namespace std;

struct FastInput{
    static const int S=1<<20;
    char buf[S];
    int pos=0,len=0;
 
    inline char get(){
        if(pos==len){
            len=fread(buf,1,S,stdin);
            pos=0;
            if(!len) return 0;
        }
        return buf[pos++];
    }
 
    inline int read(){
        char c=get();
        while(c<=32) c=get();
 
        int x=0;
        while(c>32){
            x=x*10+c-'0';
            c=get();
        }
        return x;
    }
} in;

int n, q, mx, minPrime[MAXX + 5], divs[1000], res[MAXX + 5];
int a[MAXX + 5], cnt[MAXX + 5];
vector<int> pos[MAXX + 5];
vector<tuple<int, int, int>> queries[MAXX + 5];

void sieve() {
    for(int i = 1; i <= mx; i++)
        minPrime[i] = i;
    for(int i = 2; i * i <= mx; i++)
        if(minPrime[i] == i)
            for(int j = i * i; j <= mx; j += i)
                minPrime[j] = i;
}

void solve() {
    for(int i = 1; i <= n; i++) {
        int sz = 1, tmp = a[i];
        divs[sz] = 1;
        cnt[1]++;
        while(tmp > 1) {
            int cnt2 = 0, pp = minPrime[tmp], cur = 1;
            while(tmp % pp == 0) cnt2++, tmp /= pp;
            int cursz = sz;
            for(int po = 1; po <= cnt2; po++) {
                cur *= pp;
                for(int j = 1; j <= cursz; j++) {
                    divs[++sz] = divs[j] * cur;
                    cnt[divs[sz]]++;
                }
            }
        }
        for(auto [x, idx, sign] : queries[i])
            res[idx] += sign * cnt[x];
    }
    for(int i = 1; i <= mx; i++)
        cnt[i] = 0;
    for(int _ = 1; _ <= n; _++) {
        cnt[a[_]]++;
        for(auto [x, idx, sign] : queries[_]) {
            int sz = 1, tmp = x;
            divs[sz] = 1;
            while(tmp > 1) {
                int cnt = 0, pp = minPrime[tmp], cur = 1;
                while(tmp % pp == 0) cnt++, tmp /= pp;
                int cursz = sz;
                for(int po = 1; po <= cnt; po++) {
                    cur *= pp;
                    for(int j = 1; j <= cursz; j++)
                        divs[++sz] = divs[j] * cur;
                }
            }
            for(int i = 1; i <= sz; i++)
                if(divs[i] != x)
                    res[idx] += sign * cnt[divs[i]];
        }
    }
    for(int i = 1; i <= q; i++)
        cout << res[i] << "\n";
}

void read() {
    n = in.read();
    q = in.read();
    for(int i = 1; i <= n; i++) {
        a[i] = in.read();
        mx = max(mx, a[i]);
    }
    for(int i = 1; i <= q; i++) {
        int l, r, x;
        l = in.read();
        r = in.read();
        x = in.read();
        queries[r].push_back({x, i, 1});
        queries[l - 1].push_back({x, i, -1});
        mx = max(mx, x);
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    sieve();
    solve();
}