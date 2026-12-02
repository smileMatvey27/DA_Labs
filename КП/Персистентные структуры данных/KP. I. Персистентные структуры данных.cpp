#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Node {
    int left, right;
    int cnt;           
};

vector<Node> pool;    

int newNode(int l, int r, int c) {
    pool.push_back({l, r, c});
    return (int)pool.size() - 1;
}

int build(int tl, int tr) {
    if (tl == tr) return newNode(-1, -1, 0);
    int tm = (tl + tr) / 2;
    int L = build(tl, tm);
    int R = build(tm + 1, tr);
    return newNode(L, R, 0);
}

int update(int v, int tl, int tr, int pos, int val) {
    if (tl == tr) {
        return newNode(-1, -1, pool[v].cnt + val);
    }
    int tm = (tl + tr) / 2;
    if (pos <= tm) {
        int newL = update(pool[v].left, tl, tm, pos, val);
        return newNode(newL, pool[v].right, pool[newL].cnt + pool[pool[v].right].cnt);
    } else {
        int newR = update(pool[v].right, tm + 1, tr, pos, val);
        return newNode(pool[v].left, newR, pool[pool[v].left].cnt + pool[newR].cnt);
    }
}

int querySuffix(int v, int tl, int tr, int pos) {
    if (v == -1 || pos > tr) return 0;
    if (pos <= tl) return pool[v].cnt;
    int tm = (tl + tr) / 2;
    return querySuffix(pool[v].left, tl, tm, pos)
         + querySuffix(pool[v].right, tm + 1, tr, pos);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<int> L(n), R(n), H(n);
    vector<int> hs;
    hs.reserve(n);
    for (int i = 0; i < n; i++) {
        cin >> L[i] >> R[i] >> H[i];
        hs.push_back(H[i]);
    }

    sort(hs.begin(), hs.end());
    hs.erase(unique(hs.begin(), hs.end()), hs.end());
    int K = (int)hs.size();
    auto hidx = [&](int h) {
        return (int)(lower_bound(hs.begin(), hs.end(), h) - hs.begin()) + 1; 
    };

    vector<pair<int,int>> evL(n), evR(n);
    for (int i = 0; i < n; i++) {
        evL[i] = {L[i], hidx(H[i])};
        evR[i] = {R[i], hidx(H[i])};
    }
    sort(evL.begin(), evL.end());
    sort(evR.begin(), evR.end());

    int emptyRoot = build(1, K);

    vector<int> rootL(n + 1), rootR(n + 1);
    rootL[0] = emptyRoot;
    for (int i = 1; i <= n; i++) {
        rootL[i] = update(rootL[i-1], 1, K, evL[i-1].second, +1);
    }
    rootR[0] = emptyRoot;
    for (int i = 1; i <= n; i++) {
        rootR[i] = update(rootR[i-1], 1, K, evR[i-1].second, +1);
    }

    vector<int> xL(n), xR(n);
    for (int i = 0; i < n; i++) { xL[i] = evL[i].first; xR[i] = evR[i].first; }

    while (m--) {
        int x, y;
        cin >> x >> y;

        int pL = (int)(upper_bound(xL.begin(), xL.end(), x) - xL.begin());
        int pR = (int)(lower_bound(xR.begin(), xR.end(), x) - xR.begin());

        int pos = (int)(upper_bound(hs.begin(), hs.end(), y) - hs.begin()) + 1;

        int ans = 0;
        if (pos <= K) {
            ans = querySuffix(rootL[pL], 1, K, pos)
                - querySuffix(rootR[pR], 1, K, pos);
        }
        cout << ans << '\n';
    }
    return 0;
}