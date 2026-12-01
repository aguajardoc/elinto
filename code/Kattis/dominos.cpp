// Problem: Dominos
// Contest: Kattis
// URL: https://open.kattis.com/problems/dominos
// Memory Limit: 1024 MB
// Time Limit: 1000 ms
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

vector<vector<int>> AL, ALT;
vector<int> visited, S, scc_id, scc_indeg;
int scc;

void dfs(int u, int pass) {
	visited[u] = true;
	if (pass) scc_id[u] = scc;
	
	auto& L = (pass ? ALT:AL);
	
	for (auto& v : L[u]) {
		if (visited[v]) continue;
		dfs(v, pass);
	}
	
	S.pb(u);
}

void solve() {
    int n, m; cin >> n >> m;
    int ans = 0;
    AL.assign(n, vector<int>());
    ALT.assign(n, vector<int>());
    vector<int> indeg(n, 0);
    visited.assign(n, 0);
    S.clear();
    scc = 0;
    scc_id.assign(n, 0);
    scc_indeg.assign(n, 0);
    for (int i = 0; i < m; i++) {
    	int u, v; cin >> u >> v;
    	u--, v--;
    	AL[u].pb(v);
    	ALT[v].pb(u);
    }
    
    for (int i = 0; i < n; i++) {
    	if (!visited[i]) dfs(i, 0);
    }
    
    visited.assign(n, 0);
    for (int i = n - 1; i >= 0; i--) {
    	if (!visited[S[i]]) {
    		dfs(S[i], 1);
    		scc++;
    	}
    }
    
    for (int i = 0; i < n; i++) {
    	for (auto& j : AL[i]) {
    		// dbg(i, j);
    		// dbg(scc_id[i]);
    		// dbg(scc_id[j]);
    		// cout << ln;
    		if (scc_id[i] != scc_id[j]) scc_indeg[scc_id[j]]++;
    	}
    }
    
    for (int i = 0; i < scc; i++) {
    	// dbg(scc_indeg[i]);
    	ans += (!scc_indeg[i]);
    }
    
    cout << ans << ln;
    
}

signed main() {
    fast_cin();
    
    int T = 1;
    cin >> T;
    for (int i = 1; i <= T; i++) {
        solve(  );
    }

    return 0;
}
// g++ A.cpp && ./a.out <input.in>output.out
