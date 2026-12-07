#include <bits/stdc++.h>
using namespace std;
using ll = long long;

void solve() {
    string out,in;
    cin >>out>>in;
    bool cross = false;
    for (int i = 0; i<4; i++) {
        for (int j = i+1; j<4; j++) {
            if (out.find(in[i])>out.find(in[j])) {
                cross =true;
            }
        }
    }
    cout << (cross ? "NO" : "YES") <<endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t; cin >> t;
    while (t--) solve();
}