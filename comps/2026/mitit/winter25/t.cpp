#include <bits/stdc++.h>
using namespace std;

void solve() {
    int mct, ict, tct;
    cin >> mct >> ict >> tct;

    if (mct + tct == 0) {
        cout << (ict == 1 ? "YES\nI\n" : "NO\n");
        return;
    }

    string letters = "MT";
    if (mct < tct) {
        swap(mct, tct);
        swap(letters[0], letters[1]);
    }

    int len = mct + tct;
    int low = (tct == 0 ? 1 : 2);
    int high = 2 * tct + (mct > tct);

    int same = min(ict, len - low);
    int runs = len - same;
    int ends = ict - same;

    if (runs > high || ends > 2) {
        cout << "NO\n";
        return;
    }

    int extra[2] = {mct - (runs + 1) / 2, tct - runs / 2};
    string ans;
    ans.reserve(len + ict);

    if (ends > 0) ans += 'I';

    for (int i = 0; i < runs; i++) {
        int idx = i % 2;
        char cur = letters[idx];
        ans += cur;

        while (extra[idx] > 0) {
            ans += 'I';
            ans += cur;
            extra[idx]--;
        }
    }

    if (ends == 2) ans += 'I';

    cout << "YES\n" << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) solve();
}
