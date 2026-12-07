#include <bits/stdc++.h>
using namespace std;
using ll = long long;

void solve() {
    int n; cin>>n;
    unordered_set<ll> need;
    while (n--){
        ll x; cin>>x;
        while (x>0) {
            if (!need.insert(x).second){
                break;
            }
            if (x%2){
                x--;
            }
            else x/=2;
        }
    }
    cout<< need.size()<<endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t; cin >> t;
    while (t--) solve();
}