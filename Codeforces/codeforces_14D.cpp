#include <bits/stdc++.h>
#define int long long
#define MAXX 202
using namespace std;

int n, m, res = 0;
vector<pair<int, int>> edges;
vector<int> path[MAXX];
int vis[MAXX];

int bfs(int x) {
  memset(vis, -1, sizeof(vis));
  int fn = x;
  vis[x] = 0;
  queue<int> q;
  q.push(x);
  while(q.size()) {
    int z = q.front();
    q.pop();
    if(vis[z] > vis[fn]) fn = z;
    for(auto vv : path[z])
      if(vis[vv] == -1)
        vis[vv] = vis[z] + 1, q.push(vv);
  }
  return fn;
}

int dia(int st) {
  int f = bfs(st);
  int s = bfs(f);
  return vis[s];
}

void solve() {
  for(int i = 0; i < n - 1; i++) {
    for(int j = 1; j <= n; j++)
      path[j].clear();
    for(int j = 0; j < n - 1; j++) {
      if(i == j) continue;
      path[edges[j].first].push_back(edges[j].second);
      path[edges[j].second].push_back(edges[j].first);
    }
    int d1 = dia(edges[i].first);
    int d2 = dia(edges[i].second);
    res = max(res, d1 * d2);
  }
  cout << res;
}

void read() {
  cin >> n;
  for(int i = 1; i < n; i++) {
    int u, v;
    cin >> u >> v;
    edges.push_back({u, v});
  }
}

signed main() 
{
  ios_base::sync_with_stdio(false);
  cin.tie(0), cout.tie(0);
  
  read();
  solve();
}