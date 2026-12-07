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
    int n;
    cin>>n;
    vector<ll> het(n);
    for (int i=0; i<n; i++) cin>>het[i];

    vector<int> hill(n,0);

    int total = 0;
    for (int i=1; i<n-1; i++) {
        if (het[i]>het[i-1] && het[i]>het[i+1]){
            hill[i] =1;
        }
        if (het[i]<het[i-1] && het[i]<het[i+1]){
            hill[i]=1;
        }
        total+= hill[i];
    }


    int tt=total;
    for (int i=0; i<n; i++) {
        int before=0;

        for (int j = i-1; j<=i+1; j++) {
            if (j>=1 && j<n-1) {
                before +=hill[j];
            }
        }

        ll old=het[i];

        if (i>0) {
            het[i] = het[i-1];

            int after = 0;
            for (int j=i-1; j<=i+1; j++) {
                if (j>=1 && j<n-1) {
                    if (het[j]>het[j-1] && het[j] >het[j+1]) after++;
                    else if (het[j] < het[j-1] && het[j ]<het[j +1])after++;
                }
            }

            tt =min(tt,total-before+after);
        }

        
        het[i]=old;
        if (i+1<n) {
            het[i] = het[i+1];

            int after= 0;
            for (int j=i-1; j<=i+1; j++) {
                if (j>=1 && j<n-1) {
                    if (het[j]>het[j-1] && het[j]>het[j+1]) after++;
                    else if (het[j]<het[j-1] && het[j]<het[j+1]) after++;
                }
            }
            tt = min(tt, total-before+after);
        }

        het[i]=old;
    }
    cout<<tt<<endl;
}




int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t; cin>>t;
    while (t--) solve();
}