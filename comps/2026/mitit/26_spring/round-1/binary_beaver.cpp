#include <iostream>
#include <vector>
#include <array>
#include <algorithm>
#include <cstdint>
using namespace std;

struct Node {
    int ch[2];
    int cnt;
    int best;
    bool full;
};

const int NEG = -(int)1e9;

vector<Node> tr;
vector<int> free_nodes;
int K;

int new_node() {
    int id;
    if (!free_nodes.empty()) {
        id = free_nodes.back();
        free_nodes.pop_back();
        tr[id] = {{0, 0}, 0, 0, false};
    } else {
        id = (int)tr.size();
        tr.push_back({{0, 0}, 0, 0, false});
    }
    return id;
}

void recycle_node(int id) {
    free_nodes.push_back(id);
}

int get_cnt(int id) {
    return id ? tr[id].cnt:0;
}

int get_best(int id) {
    return id ? tr[id].best:0;
}

bool get_full(int id) {
    return id ? tr[id].full:false;
}

void pull(int id, int depth) {
    if (depth == K) {
        tr[id].full = (tr[id].cnt > 0);
        tr[id].best = tr[id].full ? NEG : 0;
        return;
    }
    int l = tr[id].ch[0];
    int r = tr[id].ch[1];

    tr[id].full = get_full(l) && get_full(r);

    if (depth == K - 1) {
        tr[id].best = max(get_best(l), get_best(r));
    } else {
        tr[id].best = max(get_cnt(l) +get_best(l),get_cnt(r)+get_best(r));
    }
}   
int update(int id, int depth, uint64_t x, int delta) {
    if (!id) id = new_node();

    tr[id].cnt += delta;

    if (depth == K) {
        pull(id, depth);
        if (tr[id].cnt == 0) {
            recycle_node(id);
            return 0;
        }
        return id;
    }
    int b = (x >> depth) & 1ULL;
    tr[id].ch[b] = update(tr[id].ch[b], depth + 1, x, delta);
    pull(id, depth);
    if (tr[id].cnt == 0) {
        recycle_node(id);
        return 0;
    }
    return id;
}

void solve() {
    int T;
    cin >> T;

    while (T--) {
        int N, Q;
        cin >> N >> Q >> K;

        vector<uint64_t> a(N + 1);
        for (int i = 1; i <= N; i++) cin >> a[i];

        tr.clear();
        free_nodes.clear();
        tr.push_back({{0, 0}, 0, 0, false});

        int root = 0;
        for (int i = 1; i <= N; i++) root = update(root, 0, a[i], 1);

        cout << tr[root].best << '\n';

        while (Q--) {
            int i;
            uint64_t v;
            cin >> i >> v;

            root = update(root, 0, a[i], -1);
            a[i] = v;
            root = update(root, 0, a[i], 1);
            cout << tr[root].best << endl;
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}