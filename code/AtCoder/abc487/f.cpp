// Problem: F - Uninchet
// Contest: AtCoder - AtCoder Beginner Contest 487
// URL: https://atcoder.jp/contests/abc487/tasks/abc487_f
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

const int MAXN = 205000;

int dp[MAXN][2], c[MAXN], n, k;
vector<int> AL[MAXN];

void recurse(int u, int p=-1) {
	// 0: min cost if everything is done by parent
	// 1: min cost of the subtree and us painting the edge
	int base = 0;
	for (auto& v : AL[u]) {
		if (v != p) {
			recurse(v, u);
			base += dp[v][1];
		}
	}
	
	vector<int> gains;
	for (auto& v : AL[u]) {
		if (v!=p) {
			gains.pb(dp[v][1] - dp[v][0]);
		}
	}
	
	sort(gains.rbegin(), gains.rend());
	
	dp[u][0] = base;
	dp[u][1] = base + c[u];
	
	int sog = 0;
	for (int i = 0; i < gains.size(); i++) {
		int x = i + 1;
		int cost0 = (x/k + min(1ll, x%k)) * c[u];
		int cost1 = ((x+1)/k + min(1ll, (x+1)%k)) * c[u];
		sog += gains[i];
		dp[u][0] = min(dp[u][0], base - sog + cost0);
		dp[u][1] = min(dp[u][1], base - sog + cost1);
	}
}

void solve() {
    cin >> n >> k;
    for (int i = 0; i < n - 1; i++) {
    	int u, v; cin >> u >> v; u--, v--;
    	AL[u].pb(v);
    	AL[v].pb(u);
    }
    for (int i = 0; i < n; i++) cin >> c[i];
    
    fill_n(&dp[0][0], MAXN*2, INF);
    recurse(0);
    
    cout << dp[0][0] << ln;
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
