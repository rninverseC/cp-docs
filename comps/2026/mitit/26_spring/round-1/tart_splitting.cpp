#include <iostream>
#include <string>
using namespace std;

bool solve(string& s, int p) {
    int n = s.size();
    for (int i=0; i<n; i++) {
        char c=s[(p+ i)%n];
        if (i==0) {
            if (c!='M') return false;
        } else {
            if (c!= (i%2 ? 'I':'T')) return false;
        }
    }
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin>>T;

    while (T--) {
        int N;
        string s;
        cin >>N>>s;
        int p = 0;
        while (s[p]!='M') p++;
        if (solve(s,0)) cout << 0 << endl;
        else if (solve(s, p)) cout << 1 << endl;
        else cout << -1 << endl;
    }
}