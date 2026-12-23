#include <bits/stdc++.h>
#define ll long long
#define MAXX 1000005
#define INF 1000000000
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

int n, k, mxr, mxc;
ll res;
int seg[4 * MAXX], lazy[4 * MAXX];
vector<int> hcn[MAXX];

void fix(int idx, int l, int r) {
    if(!lazy[idx])
        return;
    seg[idx] += lazy[idx];
    if(l != r) {
        lazy[2 * idx] += lazy[idx];
        lazy[2 * idx + 1] += lazy[idx];
    }
    lazy[idx] = 0;
}

void update(int idx, int l, int r, int s, int e, int val) {
    fix(idx, l, r);
    if(l > e || r < s)
        return;
    if(l >= s && r <= e) {
        lazy[idx] += val;
        fix(idx, l, r);
        return;
    }
    int mid = (l + r) >> 1;
    update(2 * idx, l, mid, s, e, val);
    update(2 * idx + 1, mid + 1, r, s, e, val);
    seg[idx] = min(seg[2 * idx], seg[2 * idx + 1]);
}

int query(int idx, int l, int r, int s, int e) {
    fix(idx, l, r);
    if(l > e || r < s) return INF;
    if(l >= s && r <= e) return seg[idx];
    int mid = (l + r) >> 1;
    return min(query(2 * idx, l, mid, s, e), query(2 * idx + 1, mid + 1, r, s, e));
}

// tim idx cuoi cung ma min(1 => idx) >= cutoff
int walk(int idx, int l, int r, int cutoff) {
    fix(idx, l, r);
    if(seg[idx] >= cutoff) return r;
    if(l == r) return 0;
    int mid = (l + r) >> 1;
    fix(2 * idx, l, mid);
    if(seg[2 * idx] < cutoff) return walk(2 * idx, l, mid, cutoff);
    else {
        int v = walk(2 * idx + 1, mid + 1, r, cutoff);
        if(v == 0) return mid;
        else return v;
    }
}

void solve() {
    for(int x = mxr; x >= 1; x--) {
        for(auto y : hcn[x])
            update(1, 1, mxc, 1, y, 1);
        int vk1 = walk(1, 1, mxc, k + 1);
        int vk = walk(1, 1, mxc, k);
        res += vk - vk1;
    }
    cout << res;
}

void read() {
    n = in.read();
    k = in.read();
    for(int i = 1; i <= n; i++) {
        int x, y;
        x = in.read();
        y = in.read();
        hcn[x].push_back(y);
        mxr = max(mxr, x);
        mxc = max(mxc, y);
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}