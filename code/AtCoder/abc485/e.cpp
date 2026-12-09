// Problem: E - Colorful Route
// Contest: AtCoder - AtCoder Beginner Contest 485
// URL: https://atcoder.jp/contests/abc485/tasks/abc485_e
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

void solve() {
    int n, m; cin >> n >> m;
    vector<set<pair<int, int>>> AL(n);
    for (int i = 0; i < m; i++) {
    	int u, v, w; cin >> u >> v >> w;
    	u--, v--;
    	AL[u].insert({v, w});
    }
    
    queue<pair<int, int>> q;
    q.push({0, -1});
    map<pair<int, int>, int> dist;
    dist[{0, -1}] = 0;
    int ans = INF;
    while (!q.empty()) {
    	auto& [u, color] = q.front();
    	q.pop();
    	
    	int d = dist[{u, color}];
    	
    	set<pair<int, int>> survived;
    	
    	for (auto& [v, c] : AL[u]) {
    		if (dist.count({v, c})) continue;
    		if (color == c) {
    			survived.insert({v, c});
    			continue;
    		}
    		
    		dist[{v, c}] = d + 1;
    		q.push({v, c});
    		if (v == n - 1) {
    			cout << d + 1 << ln;
    			return;
    		}
    	}
    	
    	AL[u] = survived;
    }
    
    cout << -1 << ln;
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
