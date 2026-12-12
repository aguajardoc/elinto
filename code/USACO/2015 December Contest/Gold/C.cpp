// Problem: Problem 3. Bessie's Dream
// Contest: USACO - USACO 2015 December Contest, Gold
// URL: https://usaco.org/index.php?page=viewproblem2&cpid=575
// Memory Limit: 256 MB
// Time Limit: 4000 ms
// 
// Powered by CP Editor (https://cpeditor.org)

#include <bits/stdc++.h>
using namespace std;

#define ln "\n"
#define fast_cin() \
    ios_base::sync_with_stdio(false); \
    cin.tie(NULL)
#define iofiles() \
    freopen("dream.in", "r", stdin); \
    freopen("dream.out", "w", stdout)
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

enum Color {
	RED = 0,
	PINK = 1,
	ORANGE = 2,
	BLUE = 3,
	PURPLE = 4
};

struct State {
	int d, x, y, smells;
	
	bool operator>(const auto& oth) const {
		return make_tuple(d, x, y, smells) > make_tuple(oth.d, oth.x, oth.y, oth.smells);
	}
};

int n, m, grid[1001][1001], dist[1001][1001][2];
vector<pair<int, int>> dir = {{-1, 0}, {1, 0}, {0, 1}, {0, -1}};

void solve() {
    cin >> n >> m;
    for (int i = 0; i < n; i++) {
    	for (int j = 0; j < m; j++) {
    		cin >> grid[i][j];
    	}
    }
    
    fill_n(&dist[0][0][0], 1001*1001*2, INF);
    priority_queue<State, vector<State>, greater<State>> pq;
    pq.push({0, 0, 0, 0});
    dist[0][0][0] = 0;
    
    while (!pq.empty()) {
    	auto u = pq.top();
    	pq.pop();
    	
    	if (u.d > dist[u.x][u.y][u.smells]) continue;
    	
    	for (auto& [dx, dy] : dir) {
    		int nx = u.x + dx;
    		int ny = u.y + dy;
    		if (nx < 0 or nx >= n or ny < 0 or ny >= m) continue;
    		
    		int ns = u.smells;
    		while (grid[nx][ny] == PURPLE) {
    			ns = 0;
    			int nnx = nx + dx;
    			int nny = ny + dy;
    			
    			// Check if we can move or this is the last one
    			if (nnx < 0 or nnx >= n or nny < 0 or nny >= m) break;
    			if (grid[nnx][nny] == RED or grid[nnx][nny] == BLUE) break;
    			
    			nx = nnx;
    			ny = nny;
    		}
    		
    		int nd = u.d + abs(nx - u.x) + abs(ny - u.y);
    		if (grid[nx][ny] == RED) continue;
    		if (grid[nx][ny] == ORANGE) ns = 1;
    		if (grid[nx][ny] == BLUE and !ns) continue;
    		
    		if (nd >= dist[nx][ny][ns]) continue;
    		
    		dist[nx][ny][ns] = nd;
    		
    		pq.push({nd, nx, ny, ns});
    	}
    }
    
    int ans = min(dist[n-1][m-1][0], dist[n-1][m-1][1]);
    if (ans == INF) ans = -1;
    cout << ans << ln;
}

signed main() {
    fast_cin();
    iofiles();
    
    int T = 1;
    // cin >> T;
    for (int i = 1; i <= T; i++) {
        solve(  );
    }

    return 0;
}
// g++ A.cpp && ./a.out <input.in>output.out
