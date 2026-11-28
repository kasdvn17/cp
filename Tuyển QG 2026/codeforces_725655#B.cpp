#include <bits/stdc++.h>
#define tiii tuple<int, int, int>
#define MAXX 100005
#define TOT 100000
using namespace std;

int n, numm[MAXX], curr[MAXX];
int d[MAXX][26];
vector<int> soo[MAXX];
priority_queue<tiii, vector<tiii>, greater<tiii>> pq;
int curr_dist[MAXX], cnt[26];
vector<pair<int, int>> changes[MAXX];

vector<int> chuyen(int x) {
    string v = to_string(x);
    int misslen = 5 - v.size();
    string miss(misslen, '0');
    v = miss + v;
    string nw;
    vector<int> res;
    for(int i = 0; i < 5; i++) {
        nw = v;
        int cur = v[i] + 1;
        if(v[i] == '9') cur = '0';
        nw[i] = cur;
        res.push_back(stoll(nw));
        nw = v;
        cur = v[i] - 1;
        if(v[i] == '0') cur = '9';
        nw[i] = cur;
        res.push_back(stoll(nw));
    }
    return res;
}

void solve() {
    for(int i = 0; i <= TOT; i++)
        for(int j = 0; j <= 25; j++)
            d[i][j] = 10000;
    for(int i = 0; i < TOT; i++)
        soo[i] = chuyen(i);
    for(int i = 1; i <= n; i++) {
        d[numm[i]][0] = i;
        pq.push({i, 0, numm[i]});
    }
    while(pq.size()) {
        auto [tim, kc, so] = pq.top();
        pq.pop();
        if(tim > d[so][kc])
            continue;
        vector<int> ch = soo[so];
        int cost = kc + 1;
        if(cost > 25)
            continue;
        for(auto x : ch)
            if(d[x][cost] > tim) {
                d[x][cost] = tim;
                pq.push({tim, cost, x});
            }
    }
    for(int i = 0; i < TOT; i++)
        for(int j = 1; j <= 25; j++)
            d[i][j] = min(d[i][j - 1], d[i][j]);
    for(int i = 0; i < TOT; i++) {
        int best_c = 25;
        for(int j = 0; j <= 25; j++) {
            if(d[i][j] <= 1) {
                best_c = j;
                break;
            }
        }
        curr_dist[i] = best_c;
        cnt[best_c]++;
    }
    for(int i = 0; i < TOT; i++) {
        for(int j = 0; j <= 25; j++) {
            int t = d[i][j];
            if(t >= 2 && t <= n) {
                changes[t].push_back({i, j});
            }
        }
    }
    for(int k = 1; k <= n; k++) {
        int mxc = 25;
        while(mxc >= 0 && cnt[mxc] == 0)
            mxc--;
        cout << mxc << " " << cnt[mxc] << "\n";
        if(k < n)
            for(auto [i, c] : changes[k + 1])
                if(c < curr_dist[i]) {
                    cnt[curr_dist[i]]--;
                    curr_dist[i] = c;
                    cnt[curr_dist[i]]++;
                }
    }
}

void read() {
    cin >> n;
    for(int i = 1; i <= n; i++)
        cin >> numm[i];
}

void file() {
    if(fopen("TASK.INP", "r")) {
        freopen("TASK.INP", "r", stdin);
        freopen("TASK.OUT", "w", stdout);
    }
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    file();
    read();
    solve();
}