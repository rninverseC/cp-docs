#include <iostream>
#include <vector>
using namespace std;

void solve() {
    int N,K,X,Y;
    cin >>N>>K>>X>>Y;

    vector<int> a(K+1);
    for (int i=1; i<=K; i++) {
        cin >> a[i];
    }

    vector<int> pref(K+1, 0);
    for (int i=1; i<=K; i++) {
        pref[i] = pref[i - 1] + a[i];
        if (pref[i] >= N) {
            pref[i] %= N;
        }
    }

    int c = (Y-X+N) %N;
    int S = pref[K];

    int INF = K+5;

    vector<int> firstOcc(N, INF);
    for (int i=1; i<=K; i++) {
        if (firstOcc[pref[i]] == INF) {
            firstOcc[pref[i]] = i;

        }
    }
    vector<int> nextPos(N,INF);
    vector<int> F(K+2, 0);

    F[K+1]=c;

    for (int t=K; t>=1; t--) {
        nextPos[pref[t]]=t;
        int target = pref[t-1]-c;
        if (target < 0) {
            target += N;
        }
        int j = nextPos[target];
        if (j == INF) {
            int val = c+S-pref[t-1];
            val%=N;
            if (val<0) {
                val += N;
            }
            F[t] =val;
        } else {
            F[t]= F[j+1];
        }
    }

    bool first=true;
    for (int i=0; i<N; i++) {
        if (i ==X) {
            continue;
        }
        int z=i-X;
        if (z<0) {
            z+=N;
        }
        int target = N-z;
        if (target==N) {
            target=0;
        }
        int ansRel;
        if (firstOcc[target]==INF) {
            ansRel =z+S;
            ansRel%=N;
        } else {
            ansRel=F[firstOcc[target]+1];
        }
        int ans = X+ansRel;
        ans%=N;
        if (!first) {
            cout << " ";
        }
        first=false;
        cout<<ans;
    }
    cout << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
}