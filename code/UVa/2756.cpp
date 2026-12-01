// Problem: 11709 - Trust groups
// Contest: UVa Online Judge
// URL: https://onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&page=show_problem&problem=2756
// Memory Limit: 32 MB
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
vector<int> visited, S;
map<string, int> pmap;

void dfs(int u, int pass) {
	visited[u] = true;
	
	auto& L = (pass ? ALT:AL);
	for (auto& v : L[u]) {
		if (visited[v]) continue;
		dfs(v, pass);
	}
	
	S.pb(u);
}

void solve() {
    int n, m;
    while(cin >> n >> m and n) {
    	cin.ignore();
    	AL.assign(n, vector<int>());
    	ALT.assign(n, vector<int>());
    	visited.assign(n, 0);
    	S.clear();
    	pmap.clear();
    	
    	for (int i = 0; i < n; i++) {
    		string s; getline(cin, s);
    		if (!pmap.count(s)) pmap[s] = pmap.size();
    	}
    	
    	for (int i = 0; i < m; i++) {
    		string s, t; getline(cin, s); getline(cin, t);
    		int u = pmap[s];
    		int v = pmap[t];
    		AL[u].pb(v);
    		ALT[v].pb(u);
    	}
    	
    	for (int i = 0; i < n; i++) {
    		if (!visited[i]) dfs(i, 0);
    	}
    	
    	visited.assign(n, 0);
    	int scc = 0;
    	for (int i = n - 1; i >= 0; i--) {
    		if (!visited[S[i]]) {
    			dfs(S[i], 1); scc++;
    		}
    	}
    	
    	cout << scc << ln;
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
