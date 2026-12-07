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

void solve(){
    int n,m;
    cin >>n>>m;
    vector<ll> slope(n), add(n);

    for(int i=0;i <n; i++){
        cin >>slope[i]>> add[i];
    }

    vector<ll> c(m);
    for(int i = 0; i< m; i++){
        cin >>c[i];
    }

    for(ll x: c){
        ll eq = slope[0] * x+add[0];
        for(int i=1; i<n; i++){
            ll cur = slope[i]*x+add[i];
            if(cur!=eq){
                cout <<"NO"<<endl;
                return;
            }
        }
    }
    cout <<"YES"<<endl;
}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--) solve();
}