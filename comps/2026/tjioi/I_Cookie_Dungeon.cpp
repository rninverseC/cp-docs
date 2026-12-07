#ifndef CP_LIBRARY_TEMPLATE_H
#define CP_LIBRARY_TEMPLATE_H

#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>
#include <stack>
#include <set>
#include <map>
#include <unordered_map>
#include <unordered_set>
#include <numeric>
#include <cmath>
#include <cstring>
#include <climits>
#include <cstdint>

using namespace std;

#ifdef DEBUG
#define dbg(...)                                           \
    cerr << "L" << __LINE__ << " [" << #__VA_ARGS__ << "]" \
         << ": ";                                          \
    [](auto&& __a, auto&&... __b) -> void {                \
        cerr << __a;                                       \
        ((cerr << " | " << __b), ...);                    \
        cerr << endl;                                      \
    }(__VA_ARGS__);
#else
#define cerr   \
    if (false) \
    cerr
#define dbg(...)
#endif

using ll = long long;
using u32 = uint32_t;
using u64 = uint64_t;
using ld = long double;

#define endl '\n'
#define sz(x) int((x).size())

#endif


void solve() {
    int n,q;
    cin>>n>>q;
    vector<int> a(n+1);
    int mx = 0;


    for (int i=1; i<=n; i++){
        cin>>a[i];
        mx = max(mx,a[i]);
    }

    int dne=mx+1;
    vector<int> best(mx+2,dne);
    for (int i=1;i< n; i++){
        int l = min(a[i],a[i+1]);
        int r = max(a[i],a[i+1]);

        if (l != r){
            best[l]=min(best[l], r);
        }
    }
    for (int i=mx; i>=1;i--){
        best[i] = min(best[i],best[i+1]);
    }


    int log = 21;
    vector<vector<int>> up(log, vector<int>(mx+2,dne));
    for (int i=1; i<=mx; i++){
        up[0][i] = best[i];
    }

    for (int k=1; k<=log; k++) {
        for (int i=1; i<=mx; i++) {
            if (up[k-1][i]<=mx) {
                up[k][i] = up[k-1][up[k-1][i]];
            }
        }
    }


    while (q--) {
        int s,e;
        cin>>s>>e;
        int l=min(a[s],a[e]);
        int r=max(a[s],a[e]);

        if (l== r ){
            cout<<0<<endl;
            continue;
        }

        int current=l;
        int minus=0;

        for (int k= log-1; k>=0; k--){
            if (up[k][current] <= r){
                minus += (1<<k);
                current=up[k][current];
            }
        }

        cout<<r-l-minus<<endl;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
}