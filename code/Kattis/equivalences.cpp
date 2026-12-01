// Problem: Proving Equivalences
// Contest: Kattis
// URL: https://open.kattis.com/problems/equivalences
// Memory Limit: 1024 MB
// Time Limit: 5000 ms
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
vector<int> visited, S, scc_id, scc_indeg, scc_outdeg;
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
    AL.assign(n, vector<int>());
    ALT.assign(n, vector<int>());
    visited.assign(n, 0);
    scc_id.assign(n, 0);
    scc_indeg.assign(n, 0);
    scc_outdeg.assign(n, 0);
    scc = 0;
    S.clear();
    
    for (int i = 0; i < m; i++) {
    	int u, v; cin >> u >> v;
    	u--, v--;
    	AL[u].pb(v);
    	ALT[v].pb(u);
    }
    
    for (int u = 0; u < n; u++) {
    	if (!visited[u]) dfs(u, 0);
    }
    
    visited.assign(n, 0);
    for (int u = n - 1; u >= 0; u--) {
    	if (!visited[S[u]]) {
    		dfs(S[u], 1);
    		scc++;
    	}
    }
    
    for (int u = 0; u < n; u++) {
    	for (auto& v : AL[u]) {
    		if (scc_id[u] == scc_id[v]) continue;
    		
    		scc_indeg[scc_id[v]]++;
    		scc_outdeg[scc_id[u]]++;
    	}
    }
    
    int sources = 0, sinks = 0;
    for (int i = 0; i < scc; i++) {
    	if (!scc_indeg[i]) sources++;
    	if (!scc_outdeg[i]) sinks++;
    }
    
    if (scc == 1) cout << 0 << ln;
    else cout << max(sources, sinks) << ln;
    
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
