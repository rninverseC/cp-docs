#ifndef CP_TEMPLATE_ORZING
#define CP_TEMPLATE_ORZING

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
#include <complex>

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
    int M,N,k; cin>>M>>N>>k;

    vector<int> a(M),b(N);
    for(int i=0; i<M; i++) cin>>a[i];
    for(int i=0; i<N; i++) cin>>b[i];

    int start=M-N+1;
    if (N%k){
        cout<<0<<endl;
        return;
    }

    vector<vector<int>> posA(k),posB(k);

    for(int i=0; i<M; i++){
        posA[a[i]].pb(i);
    }

    for(int j=0; j<N; j++){
        posB[b[j]].pb(N-1-j);
    }

    vector<vector<int>> cnt(start,vector<int>(k,0));

    for(int poss_a=0; poss_a<k; poss_a++){
        for(int poss_b=0; poss_b<k; poss_b++){
            int result=(poss_a+poss_b)%k;

            for(int i:posA[poss_a]){
                for(int j:posB[poss_b]){
                    int idx=i+j;
                    int pos=idx-(N-1);

                    if (0<=pos && pos<start){
                        cnt[pos][result]++;
                    }
                }
            }
        }
    }

    vector<int> ans;
    for(int i=0; i<start; i++){
        bool pass=true;

        for(int j=0; j<k; j++){
            if (cnt[i][j]!=N/k){
                pass=false;
                break;
            }
        }
        if (pass){
            ans.pb(i+1);
        }
    }

    cout<<sz(ans)<<endl;
    for(int i=0; i<sz(ans); i++){
        if (i){
            cout<<" ";
        }
        cout<<ans[i];
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
}