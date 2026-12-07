#include <iostream>
#include <vector>
#include <set>
using namespace std;
using ll = long long;

void ans(int n,ll sumL,ll sumR,ll minL,ll minR) {
    if (n % 2 == 0) {
        ll busy = sumL-minL+max(minL,minR);
        ll snake= sumR-minR+min(minL,minR);
        cout << busy << ' ' << snake<< endl;
    } else {
        ll busy = sumL - minL + min(minL, minR);
        ll snake = sumR - minR + max(minL, minR);
        cout << busy << ' ' << snake << endl;
    }
}

void solve() {
    int n, q;
    cin >> n>>q;

    vector<ll> a(n + 1);
    for (int i = 1;i<=n;i++) cin >> a[i];

    int leftEnd =(n+1) /2;

    multiset<ll> L, R;
    ll sumL = 0, sumR = 0;

    for (int i = 1;i<=leftEnd;i++) {
        L.insert(a[i]);
        sumL += a[i];
    }
    for (int i = leftEnd + 1;i<=n;i++) {
        R.insert(a[i]);
        sumR += a[i];
    }

    ll minL = *L.begin();
    ll minR = R.empty() ? 0 : *R.begin();

    if (R.empty()) {
        cout << a[1] << ' ' << 0 << endl;
    } else {
        ans(n, sumL, sumR, minL, minR);
    }

    while (q--) {
        int x;
        ll v;
        cin >> x >> v;

        if (x <= leftEnd) {
            L.erase(L.find(a[x]));
            sumL -= a[x];
            a[x] = v;
            L.insert(a[x]);
            sumL += a[x];
        } else {
            R.erase(R.find(a[x]));
            sumR -= a[x];
            a[x] = v;
            R.insert(a[x]);
            sumR += a[x];
        }

        minL = *L.begin();
        minR = R.empty() ? 0:*R.begin();

        if (R.empty()) {
            cout << a[1] << ' ' << 0 << endl;
        } else {
            ans(n, sumL, sumR, minL, minR);
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin>>T;
    while (T--) {
        solve();
    }
}