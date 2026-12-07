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

using ll = long long;

#define sz(x) std::size(x)

void solve(){
    int n,m;
    cin>>n>>m;
    vector<ll>arr(n),brr(m);
    for(int i = 0; i<n; i++) cin>>arr[i];
    for(int i = 0; i<m; i++) cin>>brr[i];
    if(m>n){
        swap(n,m);
        swap(arr,brr);
    }
    arr.back()+=2e9;
    arr.push_back(4e9);
    arr.push_back(8e9);
    arr.push_back(2e10);
    arr.push_back(4e10);
    n=size(arr);
    vector<ll>ax,ay;
    ax.push_back(0);
    ay.push_back(0);
    {
        ll xp=0,yp=0;
        for(int i = 0; i<n; i+=2){
            if((i/2)%2){
                xp-=arr[i];
            }else{
                xp+=arr[i];
            }
            ax.push_back(xp);
        }
        for(int i = 1; i<n; i+=2){
            if(((i-1)/2)%2){
                yp-=arr[i];
            }else{
                yp+=arr[i];
            }
            ay.push_back(yp);
        }
    }

    bool good=1;

    auto inr = [&](ll l, ll r, ll val) -> bool {
        //needs strictly in range
        if(r<l) swap(l,r);
        return (l<val && val<r);
    }; 
    {
        ll xp=0,yp=0,idx=0;
        for(int i = 0; i<m; i+=2){
            if((i/2)%2){
                xp+=brr[i];
            }else{
                xp-=brr[i];
            }
            if(i==m-1){
                if(!inr(ax[idx+1],ax[idx+2],xp)) good=0;
                continue;
            }
            if(!inr(ax[idx],ax[idx+2],xp)) good=0;
            idx++;
        }
        idx=0;
        for(int i = 1; i<m; i+=2){
            if(((i-1)/2)%2){
                yp+=brr[i];
            }else{
                yp-=brr[i];
            }
            if(i==m-1){
                if(!inr(ay[idx+1],ay[idx+2],yp)) good=0;
                continue;
            }
            if(!inr(ay[idx],ay[idx+2],yp)) good=0;
            idx++;
        }
    }
    if(good){
        cout<<"NO\n";
    }else{
        cout<<"YES\n";
    }
}

int main(){
    cin.tie(0)->sync_with_stdio(0);
    cin.exceptions(ios::failbit);
    int t;
    cin>>t;
    while(t--) solve();
}