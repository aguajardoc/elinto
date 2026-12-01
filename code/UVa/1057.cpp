// Problem: 10116 - Robot Motion
// Contest: UVa Online Judge
// URL: https://onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&page=show_problem&problem=1057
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

vector<int> visited, dist, AL;
int cycle_start, cycle_length;
int dir[128];

void dfs(int u, int depth) {
	visited[u] = 1;
	dist[u] = depth;
	
	int v = AL[u];
	if (v == -1) return;
	if (visited[v] == 0) {
		dfs(v, depth + 1);
	}
	else if (visited[v] == 1) {
		cycle_start = dist[v];
		cycle_length = depth - cycle_start + 1;
	}
}

void solve() {
    int n, m, start;
    while (cin >> n >> m >> start and (n or m or start)) {
    	dir['N'] = -m;
    	dir['S'] = +m;
    	dir['E'] = +1;
    	dir['W'] = -1;
    	
    	visited.assign(n*m+1, 0);
    	dist.assign(n*m+1, INF);
    	AL.assign(n*m+1, -1);
    	cycle_start = -1, cycle_length = -1;
    	start--;
    	
    	for (int i = 0; i < n; i++) {
    		string s; cin >> s;
    		for (int j = 0; j < m; j++) {
    			int node = i * m + j;
    			int new_node = node + dir[s[j]];
    			
    			if (
    				(j == 0 and s[j] == 'W') or 
    				(i == 0 and s[j] == 'N') or 
    				(i == n-1 and s[j] == 'S') or 
    				(j == m-1 and s[j] == 'E') 
    			) {
    				new_node = n * m;
    			}
    			
    			AL[node] = new_node;
    		}
    	}
    	
    	dfs(start, 0);
    	if (dist[n*m] != INF) {
    		cout << dist[n*m] << " step(s) to exit\n";
    	}
    	else {
    		cout << cycle_start << " step(s) before a loop of " << cycle_length << " step(s)\n";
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
