#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
using ll = long long;

void solve() {
    int n;
    cin >> n;

    vector<ll> a(n);
    for (int i = 0;i<n;i++) cin >> a[i];

    sort(a.begin(),a.end());

    if (n==1) {
        cout << 0 << endl;
        return;
    }
    ll ans = a[n - 1] - a[0];
    for (int i = 1;i<n - 1;i++) {
        ans += max(a[i] -a[0],a[n-1]- a[i]);
    }

    cout << ans <<endl;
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