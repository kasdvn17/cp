#include <bits/stdc++.h>
#define MAXX 2002
using namespace std;

const double EPS = 1e-8;

struct Point {
    double x, y;

    bool operator<(const Point& o) const {
        if (abs(x - o.x) > EPS) return x < o.x;
        return y < o.y - EPS;
    }
    bool operator==(const Point& o) const {
        return abs(x - o.x) <= EPS && abs(y - o.y) <= EPS;
    }
};

struct Circle {
    double x, y, r;
};

int N, edges, ddd, tplt, vis[MAXX];
int par[MAXX], sz[MAXX];
vector<Point> dinh[MAXX], total;
vector<int> path[MAXX];
Circle a[MAXX];

vector<Point> getIntersections(const Circle& c1, const Circle& c2) {
    double d = hypot(c1.x - c2.x, c1.y - c2.y);
    if (d > c1.r + c2.r + EPS || d < abs(c1.r - c2.r) - EPS || d < EPS) return {};
    double a = (c1.r * c1.r - c2.r * c2.r + d * d) / (2 * d);
    double h = sqrt(max(0.0, c1.r * c1.r - a * a));
    double cx = c1.x + a * (c2.x - c1.x) / d;
    double cy = c1.y + a * (c2.y - c1.y) / d;
    Point p1 = {cx + h * (c1.y - c2.y) / d, cy + h * (c2.x - c1.x) / d};
    Point p2 = {cx - h * (c1.y - c2.y) / d, cy - h * (c2.x - c1.x) / d};
    if (abs(h) < EPS) return {p1};
    return {p1, p2};
}

void bfs(int x) {
    vis[x] = true;
    queue<int> q;
    q.push(x);
    while(q.size()) {
        int z = q.front();
        q.pop();
        for(auto v : path[z])
            if(!vis[v])
                vis[v] = true, q.push(v);
    }
}

void solve() {
    for(int i = 1; i <= N; i++)
        par[i] = i, sz[i] = 1;
    for(int i = 1; i <= N; i++)
        for(int j = 1; j < i; j++) {
            vector<Point> gdiem = getIntersections(a[i], a[j]);
            for(auto x : gdiem) {
                dinh[i].push_back(x);
                dinh[j].push_back(x);
            }
            if(gdiem.size()) {
                path[i].push_back(j);
                path[j].push_back(i);
            }
        }
    for(int i = 1; i <= N; i++) {
        sort(dinh[i].begin(), dinh[i].end());
        dinh[i].erase(unique(dinh[i].begin(), dinh[i].end()), dinh[i].end());
        for(auto x : dinh[i])
            total.push_back(x);
    }
    sort(total.begin(), total.end());
    total.erase(unique(total.begin(), total.end()), total.end());
    for(int i = 1; i <= N; i++) {
        if(dinh[i].size())
            edges += dinh[i].size();
        else
            ddd++, edges++;
    }
    for(int i = 1; i <= N; i++)
        if(!vis[i])
            tplt++, bfs(i);
    int mien = tplt + 1 - total.size() - ddd + edges;
    cout << mien;
}

void read() {
    cin >> N;
    for(int i = 1; i <= N; i++)
        cin >> a[i].x >> a[i].y >> a[i].r;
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
