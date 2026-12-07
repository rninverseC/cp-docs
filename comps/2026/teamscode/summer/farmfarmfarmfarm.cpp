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
    int a,b;
    ll c;
    cin >> a >>b>>c;
    vector<string> ans;
    if(c == 0){
        ans.pb("FILL A W");
        ans.pb("SUBMIT A");
    }
    else if(c == 1000000000){
        ans.pb("FILL A T");
        ans.pb("SUBMIT A");
    }
    else if(a == 1 && b == 1000 && c%1000000 == 0){
        int tea = c/1000000;
        for(int i = 0; i < tea; i++){
            ans.pb("FILL A T");
            ans.pb("POUR A B");
        }
        for(int i = tea; i < 1000; i++){
            ans.pb("FILL A W");
            ans.pb("POUR A B");
        }
        ans.pb("SUBMIT B");
    }
    else if(a == 1 && b == 2){
        ld cur = (ld)c/1000000000.0L;
        vector<int> bit;
        for(int i = 0; i < 31; i++){
            if(cur <= 0.5L){
                bit.pb(0);
                cur *= 2;
            }
            else{
                bit.pb(1);
                cur = cur*2-1;
            }
        }

        reverse(all(bit));
        ans.pb("FILL B W");
        for(int x : bit){
            ans.pb("POUR B A");
            ans.pb("DUMP A");
            if(x){
                ans.pb("FILL B T");
            }
            else{
                ans.pb("FILL B W");
            }
        }
        ans.pb("SUBMIT B");
    }
    else{
        cout << 0 << endl;
        return;
    }
    cout << sz(ans) << endl;
    for(string x : ans){
        cout << x << endl;
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
}