#include <bits/stdc++.h>
#define MAXN 200005
#define MAXX 600005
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

struct Q {
    int l, r, idx;
};

int n, q, times;
int a[MAXN], res[MAXN];
int last_start[MAXX];
int seg[2 * MAXX];
int touched[MAXN * 22], touch_cnt;
Q queries[MAXN];

void update(int pos, int val) {
    int p = pos + MAXX;
    seg[p] = val;

    for (p >>= 1; p; p >>= 1) {
        seg[p] = min(seg[p << 1], seg[p << 1 | 1]);
    }
}

int walk(int l, int r, int cut) {
    l += MAXX;
    r += MAXX;

    int ans = -1;

    while (l <= r) {
        if (l & 1) {
            if (seg[l] < cut) {
                while (l < MAXX) {
                    l <<= 1;
                    if (seg[l] >= cut) l++;
                }
                return l - MAXX;
            }
            l++;
        }

        if (!(r & 1)) {
            if (seg[r] < cut) ans = r;
            r--;
        }

        l >>= 1;
        r >>= 1;
    }

    if (ans == -1) return -1;

    while (ans < MAXX) {
        ans <<= 1;
        if (seg[ans] >= cut) ans++;
    }

    return ans - MAXX;
}

inline void solve() {
    ++times;
    n = in.read();
    q = in.read();

    for (int i = 1; i <= n; i++) a[i] = in.read();

    for (int i = 1; i <= q; i++) {
        queries[i] = {in.read(), in.read()};
        queries[i].idx = i;
    }

    int mx = min(MAXX - 1, 2 * n + 10);

    sort(queries + 1, queries + q + 1, [](const Q& x, const Q& y) {
        return x.r < y.r;
    });

    touch_cnt = 0;
    int ptr = 1;

    for (int r = 1; r <= n; r++) {
        int cur = 0;

        for (int j = r; j >= 1; j--) {
            int len = r - j + 1;
            if (len > 20) break;

            if (a[j]) {
                cur |= (1 << (r - j));
            }

            int z = cur | (1 << len);

            if (z <= mx && last_start[z] < j) {
                if (last_start[z] == 0)
                    touched[touch_cnt++] = z;

                last_start[z] = j;
                update(z, j);
            }
        }

        while (ptr <= q && queries[ptr].r == r) {
            int l = queries[ptr].l;
            int iq = queries[ptr].idx;

            int ans = walk(2, mx, l);
            res[iq] = ans;

            ptr++;
        }
    }

    for (int i = 1; i <= q; i++) {
        cout << res[i] << "\n";
    }

    for (int i = 0; i < touch_cnt; i++) {
        int z = touched[i];
        last_start[z] = 0;
        update(z, 0);
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    int t = in.read();

    while (t--) {
        solve();
    }
}