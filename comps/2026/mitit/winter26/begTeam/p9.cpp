#include <bits/stdc++.h>
using namespace std;
using ll = long long;
ll mod = 998244353;
template <class T>
struct BIT {
    int size;
    vector<T> data;

    void init(int len) {
        size = len;
        data.assign(size, T{});
    }

    void add(int idx, T val) {
        for (++idx; idx <= size; idx += idx & -idx) {
            data[idx - 1] += val;
        }
    }

    T sum(int end) const {
        T total{};
        for (; end > 0; end -= end & -end) {
            total += data[end - 1];
        }
        return total;
    }

    T sum(int left, int right) const {
        return sum(right + 1) - sum(left);
    }

    int lower_bound(T target) const {
        if (target <= T{}) return -1;

        int pos = 0;
        int step = 1;
        while (step <= size / 2) step <<= 1;

        for (; step > 0; step >>= 1) {
            if (step > size - pos) continue;

            int next = pos + step;
            if (data[next - 1] < target) {
                target -= data[next - 1];
                pos = next;
            }
        }
        return pos;
    }
};

#define all(x) (x).begin(),(x).end()
void solve(){
	//assume distance = inf
	//find the sum to determine how many cycles   mod20?
	ll n, len, time;
	cin >> n >> len >> time;
	ll period = 2* len;
	vector<pair<ll, ll>> ball(n);
	vector<int> start(n), rem(n);
	for(int i = 0; i < n; i++){
		ll pos, speed;
		cin >> pos >> speed;
		ll finish = speed*time + pos;
		ball[i] = {finish, -pos};
		start[i] = pos;
		rem[i] = finish % period;
	}
	sort(all(ball));
	sort(all(start));
	sort(all(rem));
	
	ll ans = 0;
	ll l = 0;
	ll r = n-1;
	while(l < r){
		if(rem[l] + rem[r] >= period){
			ans += r - l;
			r--;
		}
		else l++;
	}
/*	for(int i = 0; i<n; i++){
		for(int j = i+1; j<n;j++){
			if(rem[i] + rem[j] >= period){
				ans++;
			}
		}
	}*/
	BIT<int> sbit, rbit;
	sbit.init(n);
	rbit.init(rem.size());



	ll prefix = 0;
	for(int i = 0; i < n; i++){
		auto[finish, neg] = ball[i];
		ll quotient = finish / period % mod;
		ll extra = finish % period;
		ll pos = -neg;
		ll r1 = lower_bound(all(rem), extra) - rem.begin();
		ll r2 = lower_bound(all(start), pos) - start.begin();
		ll same = i - sbit.sum(r2 +1);
		ll borrow = i - rbit.sum(r1+1);
		


		ans+=(n-1LL) * quotient;
		ans+= i*quotient - prefix + same - borrow;
		ans%=mod;
		prefix = (prefix+quotient) % mod;
		rbit.add(r1, 1);
		sbit.add(r2,1);
	}
	cout<< (ans+mod)%mod << endl;
}

int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int t; cin>>t;
	while(t--) solve();
}
