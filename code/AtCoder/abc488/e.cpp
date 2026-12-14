// Problem: E - High Average Segments
// Contest: AtCoder - AtCoder Beginner Contest 488
// URL: https://atcoder.jp/contests/abc488/tasks/abc488_e
// Memory Limit: 1024 MB
// Time Limit: 2000 ms
// 
// Powered by CP Editor (https://cpeditor.org)

#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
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

using namespace __gnu_pbds;

template <typename T>
using ordered_set = tree<
    T,
    null_type,
    less<T>,
    rb_tree_tag,
    tree_order_statistics_node_update
>;

bool f(int x, vector<int> a, int n, int k) {
	for (auto& i : a) i -= x;
	vector<int> p(n + 1, 0);
	for (int i = 0; i < n; i++) {
		p[i+1] = p[i] + a[i];
	}
	
	int res = 0;
	ordered_set<pair<int, int>> os;
	for (int i = n - 1; i >= 0; i--) {
		int base = p[i];
		os.insert({p[i+1], i});
		int g = os.order_of_key({base, -1});
		res += g;
	}
	
	return (res >= k);
}

void solve() {
    int n, k; cin >> n >> k;
    vector<int> a(n); for (auto& i : a) cin >> i;
	int l = 0, r = 1e10;
	int ans = INF;
	while (l <= r) {
		int m = (l + r) / 2;
		
		bool fm = f(m, a, n, k);
		
		if (fm) {
			ans = min(ans, m);
			r = m - 1;
		} 
		else {
			l = m + 1;
		}
	}
	
	cout << ans - 1 << ln;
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
