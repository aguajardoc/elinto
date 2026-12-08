// Problem: E - D//v//sible
// Contest: AtCoder - AtCoder Beginner Contest 487
// URL: https://atcoder.jp/contests/abc487/tasks/abc487_e
// Memory Limit: 1024 MB
// Time Limit: 2000 ms
// 
// Powered by CP Editor (https://cpeditor.org)

#include <bits/stdc++.h>
using namespace std;

#define ln "\n"
#define fast_cin() \
    ios_base::sync_with_stdio(false); \
    cin.tie(NULL)
#define iofiles() \
    freopen("input.in", "r", stdin); \
    freopen("output.out", "w", stdout)
#define dbg(...) __f(#__VA_ARGS__, __VA_ARGS__)
template <typename Arg1>
void __f(const char *name, Arg1 &&arg1) { cout << name << ": " << arg1 << endl; }
template <typename Arg1, typename... Args>
void __f(const char *names, Arg1 &&arg1, Args &&... args) {
    const char *comma = strchr(names + 1, ',');
    cout.write(names, comma - names) << ": " << arg1 << " |";
    __f(comma + 1, args...);
}

#define ll long long
#define int ll
#define ld long double
#define pb push_back

const ll INF = LLONG_MAX / 4;
const ld PI = acos(-1);
const int MOD = 998244353;
const double eps = 1e-9;

__int128 binexp(__int128 a, __int128 b, __int128 m) {
	__int128 res = 1;
	while(b) {
		if (b&1) {
			res = (a * res) % m;
		}
		a = (a * a) % m;
		b >>= 1;
	}
	
	return res;
}

void solve() {
    int a, b, k; cin >> a >> b >> k;

    int cur = 0;
    int cycle_a = 0;
    int LCM = lcm(a, b);
    for (int i = 1; i <= 2*a; i++) {
    	cur *= 10;
    	cur += 9;
    	cur %= LCM;
    	
    	if (!(cur%a) and cur%b) {
    		cycle_a = i;
    		break;
    	}
    }
    
    // Never disivible by a (and not by b)
    if (!cycle_a) {
    	cout << -1 << ln;
    	return;
    }
    
    int cycle_b = 0;
    for (int j = cycle_a, p = 0; p <= 2*b; j += cycle_a, p++) {
    	cur = binexp(10, j, LCM);
    	cur--;
    	cur = ((cur % LCM) + LCM) % LCM;
    	
    	if (!(cur%b)) {
    		cycle_b = j;
    		break;
    	}
    }
    
    __int128 nines;
    int ans;
    
    // When is it not divisible by both 
    if (!cycle_b) {
    	nines = (__int128)k * cycle_a;
    }
    else {    
	    int mult = cycle_b / cycle_a;
	    
	    // i think this should never run
	    if (mult == 1) {
	    	cout << -1 << ln;
	    	return;
	    }
	    
	    int fullCycles = k / (mult - 1);
	    nines = ((__int128)(fullCycles) * (cycle_b)) ;
	    
	    cur = binexp(10, nines, LCM);
	    cur--;
	    cur = ((cur % LCM) + LCM) % LCM;
	    int rk = k % (mult - 1);
	    
	    if (rk == 0) {
	    	nines -= cycle_a;
	    }
	    
	    for (int j = cycle_a; rk; j += cycle_a) {
	    	cur *= 10;
	    	cur += 9;
	    	cur %= LCM;
	    	nines += cycle_a;
	    	
	    	if (cur%b) {
	    		rk--;
	    	}
	    }
    }
    
    ans = binexp(10, nines, MOD);
    ans--;
    ans = ((ans % MOD) + MOD) % MOD;
    cout << ans << ln;
}

signed main() {
    fast_cin();
    
    int T = 1;
    // cin >> T;
    for (int i = 1; i <= T; i++) {
        solve(  );
    }

    return 0;
}
// g++ A.cpp && ./a.out <input.in>output.out
