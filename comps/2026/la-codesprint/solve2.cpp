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


using cd = complex<double>;
double PI=acos(-1.0);
//fly, determines frequency fast transform
void fourier(vector<cd>& arr,bool inv){
    int lenArr=sz(arr);

    for(int i=1,j=0; i<lenArr; i++){
        int bit=lenArr/2;
        while(j & bit){
            j^=bit;
            bit/=2;
        }
        j^=bit;
        if (i<j) swap(arr[i],arr[j]);
    }

    for(int i=2; i<=lenArr; i*=2){
        double angle=2*PI/i*(inv ? -1:1);
        cd olen(cos(angle),sin(angle));

        for(int j=0; j<lenArr; j+=i){
            cd omg=1;

            for(int k=0; k<i/2; k++){
                cd left=arr[j+k];
                cd right=arr[j+k+i/2]*omg;

                arr[j+k]=left+right;
                arr[j+k+i/2]=left-right;
                omg*=olen;
            }
        }
    }

    if (inv){
        for(cd& val:arr) val/=lenArr;
    }
}

vector<int> convo(vector<int>& markA,vector<int>& markB,int lengthF){
    vector<cd> ca(lengthF),cb(lengthF); //complex

    for(int i=0; i<sz(markA); i++){
        ca[i]=markA[i];
    }
    for(int i=0; i<sz(markB); i++){
        cb[i]=markB[i];
    }
    fourier(ca,false);//normal
    fourier(cb,false);
    for(int i=0; i<lengthF; i++){
        ca[i]*=cb[i];
    }

    fourier(ca,true);//inverse
    vector<int> matches(sz(markA)+sz(markB)-1);

    for(int i=0; i<sz(matches); i++){
        matches[i]=round(ca[i].real());
    }
    return matches;
}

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

    int lengthF=1;
    while (lengthF<M+N) lengthF*=2;

    vector<vector<int>> markA(k,vector<int>(M,0));
    vector<vector<int>> markB(k,vector<int>(N,0));

    for(int i=0; i<M; i++){
        markA[a[i]][i]=1;
    }

    for(int i=0; i<N; i++){
        markB[b[i]][N-1-i]=1;
    }

    vector<vector<int>> cnt(start,vector<int>(k,0));

    for(int i= 0; i<k; i++){ 
        for(int j=0; j<k; j++){
            vector<int> matches=convo(markA[i],markB[j],lengthF);
            int result=(i+j)%k;
            for(int p=0; p<start; p++){
                cnt[p][result]+=matches[p+N-1];
            }
        }
    }
//ts too slow hlep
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