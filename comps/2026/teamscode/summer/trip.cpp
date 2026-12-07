#ifndef CP_TEMPLATE
#define CP_TEMPLATE

#include <iostream>
#include <vector>
#include <string>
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

using ll = long long;
using u32 = uint32_t;
using u64 = uint64_t;
using ld = long double;

#define endl '\n'
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
#define rall(x) (x).rbegin(),(x).rend()
#define pb push_back
#define ff first
#define ss second

template<class T>
bool chmin(T& a,T b){
    if (b < a){
        a = b;
        return true;
    }
    return false;
}

template<class T>
bool chmax(T& a,T b){
    if (a < b){
        a = b;
        return true;
    }
    return false;
}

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

#endif 


void solve(){
    const ll mod = 998244353;
    int n,m;
    cin >> n >>m;
    vector<pair<ll,pair<int,int>>> e(m);

    for(int i = 0; i < m; i++){
        int u,v;
        ll w;
        cin >> u >>v >> w;
        e[i] = {w,{u,v}};
    }
    sort(all(e));
    vector<int> dp(n+1);
    vector<ll> cnt(n+1,1);
    vector<int> best(n+1,-1);
    vector<ll> way(n+1);
    vector<int> touched;
    int i = 0;
    while(i<m){
        int j=i;
        while(j<m && e[j].ff ==e[i].ff){
            int u = e[j].ss.ff;
            int v = e[j].ss.ss;
            int len =dp[u] +1;

            if(best[v] == -1){
                touched.pb(v);
            }
            if(len > best[v]){
                best[v] = len;
                way[v] = cnt[u];
            }
            else if(len == best[v]){
                way[v] += cnt[u];
                way[v] %= mod;
            }
            len = dp[v]+ 1;

            if(best[u] == -1){
                touched.pb(u);
            }
            if(len > best[u]){
                best[u] = len;
                way[u] = cnt[v];
            }
            else if(len == best[u]){
                way[u] += cnt[v];
                way[u] %= mod;
            }
            j++;
        }
        for(int x :touched){
            if(best[x] > dp[x]){
                dp[x] = best[x];
                cnt[x] = way[x];
            }
            else if(best[x] == dp[x]){
                cnt[x] += way[x];
                cnt[x] %= mod;
            }
            best[x] = -1;
            way[x] = 0;
        }
        touched.clear();
        i =j;
    }


    int ans=0;
    for(int i=1; i <= n; i++){
        ans = max(ans,dp[i]);
    }
    ll ways = 0;

    for(int i = 1; i <= n; i++){
        if(dp[i] == ans){
            ways += cnt[i];
            ways %= mod;
        }
    }
    cout << ans << ' ' <<ways<< endl;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
}