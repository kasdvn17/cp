#include <bits/stdc++.h>
#include "color3lib.h"
using namespace std;

// void paint(int x, int y) {}

namespace BFS {
    vector<vector<int>> path;

    void init(vector<vector<int>>& _path) {
        path = _path;
    }

    void bfs(int dinh, vector<int>& col) {
        queue<int> q;
        col[dinh] = 0;
        q.push(dinh);
        while(q.size()) {
            int z = q.front();
            q.pop();
            int tar = 1 - col[z];
            for(auto v : path[z])
                if(col[v] == -1)
                    col[v] = tar, q.push(v);
        }
    }
}

namespace personA {
 // n: số đỉnh, m: số cạnh
 // edges: danh sách m cạnh
 // colors: mảng n phần tử, colors[i] (1, 2 hoặc 3) là màu của đỉnh
 string Alice (int n, int m, const vector<pair<int, int>>&
edges, const vector<int>& colors) {
 // Viết code xử lý của Alice tại đây
 // Trả về một xâu gồm đúng n ký tự '0' hoặc '1'
 string res(n, '#');
 for(int i = 1; i <= n; i++)
    if(colors[i - 1] <= 2) res[i - 1] = '0';
    else res[i - 1] = '1';
 return res;
 }
}

namespace personB {
 // n: số đỉnh, m: số cạnh
 // edges: danh sách m cạnh
 // bits: xâu nhị phân độ dài n do Alice truyền sang
 void Bob (int n, int m, const vector<pair<int, int>>& edges,
const string& bits) {
 // Viết code xử lý của Bob tại đây
 vector<int> col(n + 1, -1);
 vector<vector<int>> path;
 path.resize(n + 1, vector<int>(0));
 for(auto [x, y] : edges) {
    if(bits[x - 1] == '1' || bits[y - 1] == '1')
        continue;
    path[x].push_back(y);
    path[y].push_back(x);
 }
 BFS::init(path);
 for(int i = 1; i <= n; i++)
    if(col[i] == -1 && bits[i - 1] != '1')
        BFS::bfs(i, col);
 for(int i = 1; i <= n; i++) {
    if(bits[i - 1] == '0') paint(i, col[i] + 1);
    else paint(i, 3);
 }
}
}