// Problem: 10765 - Doves and bombs
// Contest: UVa Online Judge
// URL: https://onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&page=show_problem&problem=1706
// Memory Limit: 32 MB
// Time Limit: 3000 ms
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

vector<int> num, visited, low, par, arp, comp;
vector<vector<int>> AL;
int timer;

void dfs(int u) {
	num[u] = low[u] = timer++;
	
	for (auto& v : AL[u]) {
		if (!num[v]) {
			par[v] = u;
			dfs(v);
			
			if (low[v] >= num[u]) {
				comp[u]++;
			}
			
			low[u] = min(low[u], low[v]);
		}
		else if (v != par[u]) {
			low[u] = min(low[u], num[v]);
		}
	}
}

void solve() {
    int n, m;
    while (cin >> n >> m and (n or m)) {
    	num.assign(n, 0);
    	par.assign(n, -1);
    	visited.assign(n, 0);
    	low.assign(n, 0);
    	arp.assign(n, 0);
    	comp.assign(n, 1);
    	AL.assign(n, vector<int>());
    	timer = 1;
    	
    	int u, v;
    	while (cin >> u >> v and (u >= 0 and v >= 0)) {
    		AL[u].pb(v);
    		AL[v].pb(u);
    	}
    	
    	comp[0] = 0;
    	dfs(0);
    	
    	vector<pair<int, int>> ans(n);
    	
    	for (int u = 0; u < n; u++) {
    		ans[u] = {comp[u], -u};
    	}
    	
    	sort(ans.rbegin(), ans.rend());
    	for (int i = 0; i < m; i++) {
    		cout << -ans[i].second << " " << ans[i].first << ln;
    	}
    	cout << ln;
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
