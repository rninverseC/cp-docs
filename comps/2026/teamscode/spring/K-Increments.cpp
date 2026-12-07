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
#include <tuple>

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


ll MOD = 1000000007;
ll INV = 500000004;
ll modu(ll x){
    x %= MOD;
    if(x < 0) x += MOD;
    return x;
}
ll sumRange(ll l, ll r, ll A, ll B){
    if(l > r) return 0;
    ll len = modu(r-l+1);
    ll sum = modu(modu(l+r) * len % MOD*INV % MOD);

    return (modu(A)*sum + modu(B) * len) % MOD;
}

void solve(){
    int n;
    cin >>n;

    vector<tuple<ll,ll,ll>> event;
    for(int i=0; i<n; i++){
        int type;
        ll l,r;
        cin >>type>>l>>r;

        ll A,B;
        if(type==1){
            A=0;
            B=1;
        }
        else{
            A =1;
            B= 1-l;
        }
        event.push_back({l,A, B});
        event.push_back({r+1, -A, -B});
    }

    int q;
    cin >>q;
    vector<tuple<ll,int,int>> ask;
    vector<ll> ans(q, 0);

    for(int i=0; i<q; i++){
        ll l,r;
        cin >>l>>r;
        ask.push_back({r,i,1});
        ask.push_back({l-1, i,-1});
    }

    sort(event.begin(), event.end());
    sort(ask.begin(), ask.end());

    ll A=0, B=0;
    ll prefix=0;
    ll last=1;
    int point=0;

    for(auto [x,id,sign]: ask){
        if(x <= 0) continue;

        while(point < sz(event) && get<0>(event[point]) <= x){
            ll pos = get<0>(event[point]);
            prefix = (prefix + sumRange(last, pos-1, A, B)) % MOD;
            last = pos;

            while(point < sz(event) && get<0>(event[point]) == last){
                A = modu(A+ get<1>(event[point]));
                B = modu(B+get<2>(event[point]));
                point++;
            }
        }
        ll val = (prefix+sumRange(last,x,A,B)) % MOD;
        ans[id] = modu(ans[id]+sign * val);
    }
    for(int i=0; i<q; i++){
        cout <<ans[i]<<endl;
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
}
