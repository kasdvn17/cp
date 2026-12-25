#include <bits/stdc++.h>
#define int long long
#define MAXX 200005
using namespace std;

struct B {
    int l, r, sl, sr;
    // sl va sr la da shift bao nhieu luc moi add
    bool operator<(const B& other) const {
        return l + sl < other.l + other.sl;
    }
};

struct DS {
    int kc;
    B left, right;

    bool operator<(const DS& other) const {
        if(kc != other.kc)
            return kc < other.kc;
        return left < other.left;
    }
};

int cnt, q;
int sedl, sedr;
set<B> blocks;
set<DS> dis;

pair<int, int> cord(B cur) {
    return {cur.l - (sedl - cur.sl), cur.r + (sedr - cur.sr)};
}

int realdis(B x, B y) {
    pair<int, int> cord1 = cord(x);
    pair<int, int> cord2 = cord(y);
    return cord2.first - cord1.second - 1 + sedl + sedr;
}

void merge() {
    while(dis.size() && dis.begin()->kc <= sedl + sedr) {
        B lft = dis.begin()->left;
        B rig = dis.begin()->right;
        dis.erase(dis.begin());
        // xoa thang ben trai lft va xoa ben phai rig
        auto itl = blocks.lower_bound(lft);
        if(itl != blocks.begin()) {
            int displ = realdis(*prev(itl), lft);
            dis.erase({displ, *prev(itl), lft});
        }
        auto itr = blocks.lower_bound(rig);
        if(next(itr) != blocks.end()) {
            int disnr = realdis(rig, *next(itr));
            dis.erase({disnr, rig, *next(itr)});
        }
        blocks.erase(lft);
        blocks.erase(rig);
        B nww = {lft.l, rig.r, lft.sl, rig.sr};
        blocks.insert(nww);
        auto itc = blocks.lower_bound(nww);
        if(itc != blocks.begin()) {
            int discl = realdis(*prev(itc), nww);
            dis.insert({discl, *prev(itc), nww});
        }
        if(next(itc) != blocks.end()) {
            int discr = realdis(nww, *next(itc));
            dis.insert({discr, nww, *next(itc)});
        }
    }
}

void qsl() {
    cnt += blocks.size();
    sedl++;
    merge();
}

void qsr() {
    cnt += blocks.size();
    sedr++;
    merge();
}

void print() {
    cout << cnt << "\n";
}

void add(int x) {
    // xem co ton tai ko:
    // tim block co: x < getL() <=> x + sedl < cur.l + cur.sl
    auto tit = blocks.upper_bound({x, x, sedl, sedr});
    if(tit != blocks.begin()) {
        B tar = *prev(tit);
        pair<int, int> cc = cord(tar);
        if(x >= cc.first && x <= cc.second)
            return;
    }
    B cur = {x, x, sedl, sedr};
    cnt++;
    blocks.insert(cur);
    auto itc = blocks.lower_bound(cur);
    if(itc != blocks.begin() && next(itc) != blocks.end()) {
        // itc o giua 2 thang
        auto prv = *prev(itc);
        auto nxt = *next(itc);
        dis.erase({realdis(prv, nxt), prv, nxt});
    }
    if(itc != blocks.begin()) {
        auto prv = *prev(itc);  
        dis.insert({realdis(prv, cur), prv, cur});
    }
    if(next(itc) != blocks.end()) {
        auto nxt = *next(itc);
        dis.insert({realdis(cur, nxt), cur, nxt});
    }
    merge();
}

void solve() {
    add(0);
    while(q--) {
        char t;
        int x;
        cin >> t;
        if(t == 'C') cin >> x, add(x);
        if(t == 'L') qsl();
        else if(t == 'R') qsr();
        else if(t == 'Q') print();
    }
}

void read() {
    cin >> q;
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    read();
    solve();
}

/*
đầu tiên với mỗi đoạn ta sẽ lưu [l, r] là 1 block liên tiếp các đoạn được bật :)

đồng thời giữa 2 block bất kì ta lưu dis giữa 2 block đấy rồi cho vào 1 set

khi ta tạo gió sang trái hoặc phải, giữa 2 block bất kì, dis của nó giảm đi 1 => lưu 1 biến global là số shift trái phải rồi
khi shift thêm 1 lần thì tìm các dis nhỏ nhất rồi ta gộp 2 block liên tiếp vào :)

mỗi khi add 1 thằng x mới thì tính dis giữa thằng trái nó và phải nó, rồi add vào set là độ dài dis + shifft L hoặc R tương ưng
sau khi merge các block thì số lượng tăng thêm sau khi shift là số block còn lại
*/