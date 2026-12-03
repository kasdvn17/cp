#include <bits/stdc++.h>
#include "radiolib.h"
#define ll long long
using namespace std;
namespace personA {
    int deg[10002] = {0}, usedd[10002] = {0}, res[10002] = {0};
    int vis[10002] = {0};
    int curtim = 0;
    string anss = "";
    vector<int> path[10002], orders, torev;
    queue<int> q;

    // n: số đỉnh, m: số cạnh
    // edges: danh sách m cạnh
    string Alice(int n, int m, const vector<pair<int, int>>& edges) {
        for(auto [u, v] : edges) {
            path[u].push_back(v);
            path[v].push_back(u);
            deg[u]++, deg[v]++;
        }
        for(int i = 1; i <= n; i++)
            if(deg[i] <= 5)
                q.push(i);
        while(q.size()) {
            int z = q.front();
            q.pop();
            orders.push_back(z);
            for(auto v : path[z]) {
                deg[v]--;
                if(deg[v] == 5)
                    q.push(v);
            }
        }
        reverse(orders.begin(), orders.end());
        for(auto x : orders) {
            int chosen = 0;
            vector<int> usedd(6, false), colidx(6, false);
            for(auto v : path[x])
                if(res[v]) usedd[res[v]] = true;
            for(int col = 1; col <= 5; col++)
                if(!usedd[col]) {
                    chosen = col;
                    break;
                }
            if(chosen) {
                res[x] = chosen;
                continue;
            }
            for(auto v : path[x])
                colidx[res[v]] = v;
            bool found = false;
            for(int ci = 1; ci <= 5 && !found; ci++)
                for(int cj = ci + 1; cj <= 5 && !found; cj++) {
                    ++curtim;
                    torev.clear();
                    vis[colidx[ci]] = curtim;
                    q.push(colidx[ci]);
                    torev = {colidx[ci]};
                    while(q.size()) {
                        int dinh = q.front();
                        q.pop();
                        for(auto v : path[dinh])
                            if(vis[v] != curtim && (res[v] == ci || res[v] == cj)) {
                                vis[v] = curtim;
                                torev.push_back(v);
                                q.push(v);
                            }
                    }
                    if(vis[colidx[ci]] == vis[colidx[cj]])
                        continue;
                    found = true;
                    for(auto xx : torev)
                        res[xx] = (res[xx] == ci ? cj : ci);
                    res[x] = ci;
                }
        }
        for(int i = 1; i <= n; i++)
            anss += (char)(res[i] + '0');
        return anss;
    }
}
namespace personB {
    // n: số đỉnh
    // W: mảng n phần tử, W[i] là trọng số của đỉnh i+1
    // S: xâu ký tự độ dài n do Alice truyền sang
    vector<int> Bob(int n, const vector<int>& W, const string& S) {
        ll totW = 0;
        for(int i = 1; i <= n; i++)
            totW += W[i - 1];
        vector<ll> summ(6, 0);
        vector<int> res;
        for(int i = 1; i <= n; i++) {
            int col = S[i - 1] - '0';
            summ[col] += W[i - 1];
        }
        for(int col = 1; col <= 5; col++) {
            if(5 * summ[col] < totW)
                continue;
            for(int i = 1; i <= n; i++) {
                int col2 = S[i - 1] - '0';
                if(col2 == col)
                    res.push_back(i);
            }
            return res;
        }
        return {};
    }
}