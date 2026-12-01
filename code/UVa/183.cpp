// Problem: 247 - Calling Circles
// Contest: UVa Online Judge
// URL: https://onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&category=24&page=show_problem&problem=183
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

vector<vector<int>> AL, ALT, SCC;
vector<int> visited, S;
map<string, int> pmap;
map<int, string> inv;
int scc;

void dfs(int u, int pass) {
	visited[u] = true;
	auto& L = (pass ? ALT:AL);
	for (auto& v : L[u]) {
		if (visited[v]) continue;
		dfs(v, pass);
	}
	S.pb(u);
	if (pass) {
		SCC[scc].pb(u);
	}
}

void solve() {
    int n, m, dataset = 1;
    while (cin >> n >> m and (n or m)) {
    	if (dataset > 1) cout << ln;
    	S.clear(); pmap.clear();
    	AL.assign(n, vector<int>());
    	ALT.assign(n, vector<int>());
    	visited.assign(n, 0);
    	SCC.clear();
    	
    	for (int i = 0; i < m; i++) {
    		string s, t; cin >> s >> t;
    		if (!pmap.count(s)) pmap[s] = pmap.size();
    		if (!pmap.count(t)) pmap[t] = pmap.size();
    		
    		int u = pmap[s];
    		int v = pmap[t];
    		AL[u].pb(v);
    		ALT[v].pb(u);
    		
    		inv[u] = s;
    		inv[v] = t;
    	}
    	
    	for (int i = 0; i < n; i++) {
    		if (!visited[i]) dfs(i, 0);
    	}
    	
    	visited.assign(n, 0);
    	scc = 0;
    	for (int i = n - 1; i >= 0; i--) {
    		if (!visited[S[i]]) {
    			SCC.pb(vector<int>());
    			dfs(S[i], 1); scc++;
    		}
    	}
    	
    	cout << "Calling circles for data set " << dataset++ << ":\n";
    	for (int i = 0; i < scc; i++) {
    		int k = SCC[i].size();
    		for (int j = 0; j < k; j++) {
    			cout << inv[SCC[i][j]] << ",\n"[j == k - 1];
    			if (j != k - 1) cout << " ";
    		}
    	}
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
