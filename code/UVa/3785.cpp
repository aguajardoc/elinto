// Problem: 12363 - Hedge Mazes
// Contest: UVa Online Judge
// URL: https://onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&category=16&page=show_problem&problem=3785
// Memory Limit: 32 MB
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

vector<vector<int>> AL;
vector<int> num, low, arti, par;
int timer;

vector<pair<int, int>> bridges;

void dfs(int u) {
	num[u] = low[u] = ++timer;
	
	for (auto& v : AL[u]) {
		if (num[v] == 0) {
			par[v] = u;
			dfs(v);
			
			if (num[u] < low[v]) {
				bridges.pb({min(u, v), max(u, v)});
			}
			low[u] = min(low[u], low[v]);
		}
		else if (v != par[u]) {
			low[u] = min(low[u], num[v]);
		}
	}
}

void solve() {
    int n, m, k;
    while (cin >> n >> m >> k and (n or m or k)) {
    	AL.assign(n, vector<int>());
    	num.assign(n, 0);
    	low.assign(n, 0);
    	arti.assign(n, 0);
    	par.assign(n, -1);
    	bridges.clear();
    	timer = 0;
    	
    	for (int i = 0; i < m; i++) {
    		int u, v; cin >> u >> v; u--, v--;
    		AL[u].pb(v);
    		AL[v].pb(u);
    	}
    	
    	for (int i = 0; i < n; i++) {
    		if (!num[i]) dfs(i);
    	}
    	
    	sort(bridges.begin(), bridges.end());
    	num.assign(n, INF);
    	vector<int> comp(n, -1);
    	
    	for (int s = 0; s < n; s++) {
    		if (num[s] != INF) continue;
	    	queue<int> q;
			q.push(s);
			
			num[s] = 0;
			comp[s] = s;
			
			while (!q.empty()) {
				int u = q.front();
				q.pop();
				
				for (auto& v : AL[u]) {
					if (num[v] != INF) continue;
					
					pair<int, int> edge = {min(u, v), max(u, v)};
					if (!binary_search(bridges.begin(), bridges.end(), edge)) continue;
					
					num[v] = num[u] + 1;
					comp[v] = comp[u];
					q.push(v);
				}
			}
		}
    	
    	while(k--) {
    		int s, t; cin >> s >> t;
    		s--, t--;
    		
    		if (comp[s] == comp[t]) {
    			cout << "Y" << ln;
    		}
    		else cout << "N" << ln;
    	}
    	
    	cout << '-' << ln;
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
