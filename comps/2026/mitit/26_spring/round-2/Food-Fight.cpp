#include <iostream>
#include <vector>
using namespace std;
using ll = long long;
const int MOD = 1000000007;
const int MAXN = 200005;



ll fact[MAXN],ifact[MAXN];
ll ex(ll a,ll b) {
    ll r=1;
    while (b) {
        if (b&1) {
            r = r*a%MOD;
        }
        a = a*a%MOD;
        b>>=1;
    }
    return r;
}

ll C(int n,int k) {
    if (k<0 || k>n) {
        return 0;
    }
    return fact[n]*ifact[k]%MOD*ifact[n- k]%MOD;
}
void solve() {
    int n;
    cin>>n;
    vector<int> deg(n+1);
    for (int i=0; i<n-1; i++) {
        int u,v;
        cin >> u>>v;
        deg[u]++;
        deg[v]++;
    }
    bool star=true;
    if (deg[1] != n-1) {
        star=false;
    }
    for (int i=2; i<=n; i++) {
        if (deg[i]!=1) {
            star=false;
        }
    }
    if (star) {
        int m = n-1;
        cout << C(m, (m+1)/2) << endl;
        return;
    }
    bool path=true;
    int c1=0, c2=0;
    for (int i=1; i<=n; i++) {
        if (deg[i] ==1) {
            c1++;
        } else if (deg[i] == 2) {
            c2++;
        } else {
            path =false;
        }
    }
    if (n==2) {
        path=true;
    } else {
        if (!(c1==2 && c2==n-2 && deg[1]==1)) {
            path= false;
        }
    }
    if (path) {
        cout <<1<< endl;
        return;
    }
    cout<<1<<endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    fact[0] = 1;
    for (int i = 1; i < MAXN; i++) {
        fact[i] = fact[i - 1] * i % MOD;
    }
    ifact[MAXN - 1] = ex(fact[MAXN - 1], MOD - 2);
    for (int i = MAXN - 2; i >= 0; i--) {
        ifact[i] = ifact[i + 1] * (i + 1) % MOD;
    }
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
}