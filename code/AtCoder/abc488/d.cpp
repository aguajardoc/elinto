// Problem: D - Moving Rooms
// Contest: AtCoder - AtCoder Beginner Contest 488
// URL: https://atcoder.jp/contests/abc488/tasks/abc488_d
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

vector<vector<int>> AL, ALT;
vector<int> visited, par, cycles, lens;
int n;

void dfs(int u) {
	visited[u] = 1;
	
	for (auto& v : AL[u]) {
		if (visited[v] == 1) {
			// v is in cycle
			cycles.pb(v);
		}
		else if (!visited[v]) {
			par[v] = u;
			dfs(v);
		}
	}
	
	visited[u] = 2;
}

void solve() {
    cin >> n;
    AL.resize(n+1);
    ALT.resize(n+1);
    visited.assign(n+1, 0);
    par.assign(n+1,-1);
    cycles.clear();
    lens.clear();
    for (int i = 1; i <= n; i++) {
    	int x; cin >> x;
    	AL[i].pb(x);
    	ALT[x].pb(i);
    }
    
    for (int i = 1; i <= n; i++) {
    	if (!visited[i]) dfs(i);
    }
    
    int ans = 0;
    
    // For each cycle, find their lengths
    for (auto& u : cycles) {
    	int len = 1;
    	int v = AL[u][0];
    	while (v != u) {
    		len++;
    		v = AL[v][0];
    	}
    	
    	lens.pb(len);
    }
    
    // For each cycle, bfs on the transpose and bucket on dist%len
    vector<int> dist(n + 1, INF);
    for (int i = 0; i < cycles.size(); i++) {
    	int start = cycles[i];
    	vector<int> buckets(lens[i], 0);
    	
    	queue<int> q;
    	q.push(start);
    	dist[start] = 0;
    	buckets[0]++;
    	
    	while (!q.empty()) {
    		int u = q.front();
    		q.pop();
    		
    		for (auto& v : ALT[u]) {
    			if (dist[v] != INF) continue;
    			
    			dist[v] = dist[u] + 1;
    			buckets[dist[v]%lens[i]]++;
    			q.push(v);
    		}
    	}
    	
    	for (auto& b : buckets) {
    		ans += ((b-1)*b)/2;
    	}
    }
    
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
