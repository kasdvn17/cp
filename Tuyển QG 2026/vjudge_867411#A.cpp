    #include <bits/stdc++.h>
    #define MAXX 5002
    using namespace std;

    int szdiff, cnt[MAXX];
    int n, a[3][MAXX], seg[4 * MAXX];
    int dp[MAXX][MAXX], xanhat[3][MAXX], hcnxn[MAXX];
    // xanhat tim idx nho nhat ma tu a[xanhat] => a[i] phan biet

    void update(int idx, int l, int r, int pos, int val) {
        if(l > pos || r < pos)
            return;
        if(l == r) {
            seg[idx] = val;
            return;
        }
        int mid = (l + r) >> 1;
        update(2 * idx, l, mid, pos, val);
        update(2 * idx + 1, mid + 1, r, pos, val);
        seg[idx] = min(seg[2 * idx], seg[2 * idx + 1]);
    }

    int query(int idx, int l, int r, int s, int e) {
        if(l > e || r < s)
            return 1e9;
        if(l >= s && r <= e)
            return seg[idx];
        int mid = (l + r) >> 1;
        return min(query(2 * idx, l, mid, s, e), query(2 * idx + 1, mid + 1, r, s, e));
    }

    void add(int val) {
        cnt[val]++;
        if(cnt[val] == 1)
            szdiff++;
    }

    void del(int val) {
        cnt[val]--;
        if(cnt[val] == 0)
            szdiff--;
    }

    void reset() {
        szdiff = 0;
        for(int i = 1; i <= n; i++)
            cnt[a[1][i]] = cnt[a[2][i]] = 0;
    }

    void solve() {
        for(int row = 1; row <= 2; row++) {
            reset();
            int l = 1;
            for(int r = 1; r <= n; r++) {
                add(a[row][r]);
                while(l <= r && szdiff != r - l + 1)
                    del(a[row][l++]);
                xanhat[row][r] = l;
            }
        }
        reset();
        int l = 1;
        for(int r = 1; r <= n; r++) {
            if(a[1][r] == a[2][r]) {
                l = r + 1;
                reset();
                hcnxn[r] = n + 2;
                continue;
            }
            add(a[1][r]);
            add(a[2][r]);
            while(l <= r && szdiff != (r - l + 1) * 2)
                del(a[1][l]), del(a[2][l]), l++;
            hcnxn[r] = l;
        }
        for(int i = 1; i <= n; i++)
            for(int j = 1; j <= n; j++) {
                int xn1 = xanhat[1][i], xn2 = xanhat[2][j];
                dp[i][j] = dp[xn1 - 1][xn2 - 1] + 2;
                int v2 = max(xn1, xn2);
                dp[i][j] = min(dp[i][j], dp[v2 - 1][v2 - 1] + 2);
                // min: dp[max(xn1, xn2) - 1] => dp[min(i, j) - 1]
                int lef = max(xn1, xn2) - 1, rig = min(i, j) - 1;
                dp[i][j] = min(dp[i][j], query(1, 1, n, lef, rig) + 2);
                if(i == j && a[1][i] != a[2][i]) {
                    int v = hcnxn[i];
                    dp[i][j] = min(dp[i][j], dp[v - 1][v - 1] + 1);
                }
                if(i == j)
                    update(1, 1, n, i, dp[i][i]);
            }
        cout << dp[n][n];
    }

    void read() {
        cin >> n;
        for(int i = 1; i <= 2; i++)
            for(int j = 1; j <= n; j++)
                cin >> a[i][j];
    }

    signed main() {
        ios_base::sync_with_stdio(false);
        cin.tie(0), cout.tie(0);

        read();
        solve();
    }