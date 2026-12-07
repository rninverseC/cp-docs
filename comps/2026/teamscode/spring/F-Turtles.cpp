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

ll pls(ll x, ll y){
    return (x+4000000000LL) * 8000000001LL + (y+4000000000LL);
}

void solve(){
    int n,m;
    cin >>n>>m;

    vector<ll> a(n), b(m);
    for(int i=0; i<n; i++){
        cin >>a[i];
    }
    for(int i=0;i<m; i++){
        cin >>b[i];
    }

    unordered_set<ll> red;
    int dx1[4] = {0,1,0,-1};
    int dy1[4] = {1,0,-1,0};
    ll x =0;
    ll y=0;

    for(int i=0;i<n;i++){
        int d = i%4;

        for(ll step=1; step<=2*a[i]; step++){
            ll nx=x+dx1[d] * step;
            ll ny =y+dy1[d] *step;

            if(nx != 0 || ny != 0){
                red.insert(pls(nx, ny));
            }
        }

        x += dx1[d]*2 * a[i];
        y += dy1[d]*2 * a[i];
    }

    int dx2[4] = {0,-1,0,1};
    int dy2[4] = {-1,0,1,0};

    x=0;
    y=0;
    for(int i=0; i<m; i++){
        int d=i%4;

        for(ll step=1; step<=2*b[i]; step++){
            ll currX = x+dx2[d]*step;
            ll currY =y+dy2[d]* step;

            if((currX!=0 || currY!=0) && red.count(pls(currX, currY))){
                cout <<"YES"<<endl;
                return;
            }
        }

        x += dx2[d]*2 * b[i];
        y += dy2[d]*2 *b[i];
    }
    cout <<"NO"<<endl;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t; cin>>t;
    while(t--) solve();
}