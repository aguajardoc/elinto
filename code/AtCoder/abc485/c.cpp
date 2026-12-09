// Problem: C - Different Neighbor
// Contest: AtCoder - AtCoder Beginner Contest 485
// URL: https://atcoder.jp/contests/abc485/tasks/abc485_c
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
const int MOD = 1000000007;
const double eps = 1e-9;

void solve() {
    int n;
    cin >> n;
    vector<int> new_c,a(n);
    int cur = -1;
    for (int i = 0; i < n; i++) {
    	int x; cin >> x;
    	a[i] = x;
    	if (cur != x) {
    		cur = x;
    		new_c.pb(i);
    	}
    }
    vector<int> new_c_rev;
    cur = -1;
    for (int i = n-1; i >= 0; i--) {
    	int x = a[i];
    	if (cur != x) {
    		cur = x;
    		new_c_rev.pb(i);
    	}
    }
	vector<int> ans(n, INF);
	
	int idx = -1;
	int n1 = new_c.size();
	for (int i = 0; i < n and idx != n1 - 1; i++) {
		if (idx < n1 - 1 and new_c[idx+1] == i) {
			idx++;
		}
		if (idx == n1 - 1) continue;
		
		int nxt = new_c[idx+1];
		int diff = nxt - i;
		// dbg(i, nxt);
		ans[i] = min(ans[i], diff);
	}
	// cout << ln;
	
	idx = -1;
	n1 = new_c_rev.size();
	for (int i = n - 1; i >= 0 and idx != n1 - 1; i--) {
		if (idx < n1 - 1 and new_c_rev[idx+1] == i) {
			idx++;
		}
		if (idx == n1 - 1) continue;
		
		int nxt = new_c_rev[idx+1];
		int diff = i - nxt;
		
		// dbg(i, nxt);
		
		ans[i] = min(ans[i], abs(diff));
	}
	
	for (auto& i : ans) {
		cout << i << " ";
	}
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
