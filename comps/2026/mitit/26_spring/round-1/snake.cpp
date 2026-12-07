#include <algorithm>
#include <climits>
#include <iostream>
#include <map>
#include <string>
#include <utility>
#include <vector>

using namespace std;
using ll = long long;

struct SegTree {
    inline static constexpr ll NEG = -(1LL << 60);

    int n = 1;
    vector<ll> tree;

    void build(const vector<ll>& a) {
        n = 1;
        while (n < (int)a.size()) n <<= 1;
        tree.assign(2 * n, NEG);
        for (int i = 0; i < (int)a.size(); i++) tree[n + i] = a[i];
        for (int i = n - 1; i >= 1; i--) {
            tree[i] = max(tree[i << 1], tree[i << 1 | 1]);
        }
    }

    ll query(int l, int r) const {
        if (l > r) return NEG;
        l += n;
        r += n;
        ll res = NEG;
        while (l <= r) {
            if (l & 1) res = max(res, tree[l++]);
            if (!(r & 1)) res = max(res, tree[r--]);
            l >>= 1;
            r >>= 1;
        }
        return res;
    }
};

void solve() {
    int n;
    cin >> n;
    string s;
    cin >> s;

    vector<pair<int, int>> pos(n + 1, {0, 0});
    vector<int> prev_same(n + 1, -1);
    vector<int> dist(n + 1, INT_MAX);
    map<pair<int, int>, int> last_seen;
    last_seen[{0, 0}] = 0;

    for (int i = 1; i <= n; i++) {
        pos[i] = pos[i - 1];
        if (s[i - 1] == 'L') pos[i].first--;
        if (s[i - 1] == 'R') pos[i].first++;
        if (s[i - 1] == 'D') pos[i].second--;
        if (s[i - 1] == 'U') pos[i].second++;

        auto it = last_seen.find(pos[i]);
        if (it != last_seen.end()) {
            prev_same[i] = it->second;
            dist[i] = i - it->second;
        }
        last_seen[pos[i]] = i;
    }

    vector<ll> cur(n + 1, SegTree::NEG), nxt(n + 1, SegTree::NEG);
    cur[0] = 0;

    ll best_bonus = 0;
    SegTree seg;

    for (int len = 1; len <= n + 1; len++) {
        seg.build(cur);

        int final_bad = 0;
        for (int t = 1; t <= n; t++) {
            if (dist[t] < len) final_bad = t;
        }
        best_bonus = max(best_bonus, seg.query(final_bad, n));

        if (len == n + 1) break;

        fill(nxt.begin(), nxt.end(), SegTree::NEG);
        int last_bad = 0;

        for (int u = 1; u <= n; u++) {
            int lower = last_bad;
            if (prev_same[u] != -1) lower = max(lower, prev_same[u] + len);

            ll best = seg.query(lower, u - 1);
            if (best > SegTree::NEG / 2) {
                nxt[u] = best + (n - u + 1);
            }

            if (dist[u] < len) last_bad = u;
        }

        cur.swap(nxt);
    }

    cout << (n + 1 + best_bonus) << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
