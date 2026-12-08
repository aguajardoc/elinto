// Problem: D - Monsters
// Contest: AtCoder - AtCoder Beginner Contest 486
// URL: https://atcoder.jp/contests/abc486/tasks/abc486_d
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

const int MAXN = 6001;

int dp[MAXN][MAXN], n, l[MAXN], p[MAXN];

int recurse(int idx, int level) {
	if (idx == n) return 0;
	
	if (dp[idx][level] != -1) return dp[idx][level];
	
	int res = INF;
	// Fight
	if (level >= l[idx]) {
		res = min(res, recurse(idx + 1, level + 1) + p[idx]);
	}
	// Skip, only if this is not last
	if (idx < n - 1) {
		res = min(res, recurse(idx + 1, level));
	}
	
	return dp[idx][level] = res;
}

void solve() {
    cin >> n;
    for (int i = 0; i < n; i++) {
    	cin >> l[i] >> p[i];
    }
    
    fill_n(&dp[0][0], MAXN*MAXN, -1);
    
    int ans = recurse(0, 1);
    if (ans >= INF) ans = -1;
    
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
