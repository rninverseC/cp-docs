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
    int n;
    cin >>n;
    vector<int> a(n);
    for(int i=0; i<n; i++){
        cin >>a[i];
    }
    if(n==1){
        cout <<1<<endl;
        return;
    }

    vector<int> equal;
    for(int i=0; i<n; i++){
        if(a[i]==a[(i+ 1)%n]){
            equal.push_back(i);
        }
    }

    if(equal.empty()){
        cout <<1<<endl;
        return;
    }

    int ans = 0;
    for(int i=0; i<sz(equal); i++){
        int cur = equal[i];
        int next = equal[(i+1) % sz(equal)];

        int len = (next-cur +n) % n;
        if(len == 0) len=n;

        int l = (cur+1) % n;
        int r = next;

        if(len==1 || a[l]!=a[r]){
            ans++;
        }
        else{
            ans+=2;
        }
    }
    cout <<ans<<endl;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t; cin>>t;
    while(t--) solve();
}