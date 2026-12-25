#include <bits/stdc++.h>
#define int long long
using namespace std;

const long double EPS = 1e-9;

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

Circle a[3];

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

void solve() {
    vector<Point> gdiem = getIntersections(a[1], a[2]);
    if(a[1].x == a[2].x && a[1].y == a[2].y && a[1].r == a[2].r) {
        cout << -1;
        return;
    }
    cout << gdiem.size() << "\n";
    cout << fixed << setprecision(10);
    for(auto [x, y] : gdiem)
        cout << x << " " << y << "\n";
}

void read() {
    for(int i = 1; i <= 2; i++)
        cin >> a[i].x >> a[i].y >> a[i].r;
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}
