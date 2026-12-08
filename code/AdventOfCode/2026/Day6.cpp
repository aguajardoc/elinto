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

pair<int, vector<int>> parse(string s) {
	string cur;
	int u;
	vector<int> ALu;
	s += ',';
	
	for (auto& c : s) {
		if (c == '-') {
			u = stoi(cur);
			cur.clear();
		}
		else if (c == ',') {
			ALu.pb(stoi(cur));
			cur.clear();
		}
		else cur += c;
	}
	
	return {u, ALu};
}

void locate(vector<vector<int>> grid) {
	int root = grid.size();
	int x[3], y[3];
	for (int i = 0; i < root; i++) {
    	for (int j = 0; j < root; j++) {   
    		
    		if (grid[i][j] <= 3) {
    			x[grid[i][j]-1] = i;
    			y[grid[i][j]-1] = j;
    		}
    		
    		if (grid[i][j] == 2026) {
    			dbg(i, j);
    		}
    	}
    	// cout << ln;
    }
    
    if (x[0] > x[1] and x[0] < x[2] and x[1] < x[2] and y[0] < y[1] and y[0] < y[2] and y[1] > y[2]) {
	    for (int i = 0; i < 3; i++) {
	    	cout << x[i] << " " << y[i] << ln;
	    }
	    cout << ln;
    }
    
}

vector<vector<int>> flip(vector<vector<int>> grid) {
	vector<vector<int>> grid2 = grid;
	int n = grid.size();
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < n; j++) {
			grid2[i][j] = grid[i][n-j-1];
		}
	}
	
	return grid2;
}

vector<vector<int>> rotate(vector<vector<int>> grid, int times) {
	int n = grid.size();
	for (int t = 0; t < times; t++) {
		vector<vector<int>> grid2 = grid;
		
		for (int i = 0; i < n; i++) {
			for (int j = 0; j < n; j++) {
				grid2[i][j] = grid[n-j-1][i];
			}
		}
		
		grid = grid2;
	}
	
	return grid;
}

void solve() {
    string s;
    int n = 2500;
    vector<vector<int>> AL(n);
    while (cin >> s) {
    	pair<int, vector<int>> ALu = parse(s);
    	for (auto& v : ALu.second) {
    		AL[ALu.first].pb(v);
    		AL[v].pb(ALu.first);
    	}
    }
    
    queue<int> q;
    
    int ans = 0, best = 0, ct = 0;
    int alive = 0;
    for (int i = 0; i < n; i++) {
    	// ct += AL[i].size();
    	// // dbg(i);
    	// alive += AL[i].size() > 0;
    	// // dbg(AL[i].size());
    	// if (AL[i].size() > best) {
    		// best = AL[i].size();
    		// ans = i;
    	// }
    	
    	if (AL[i].size() == 2) {
    		
    		
    		vector<int> taken(n, 0);
		    int root = 41;
		    vector<vector<int>> grid(root, vector<int> (root, 0));
		    q.push(i);
		    vector<int> dist(n, INF);
    		dist[i] = 0;
		    grid[0][0] = q.front();
		    
		    while (!q.empty()) {
		    	int u = q.front();
		    	q.pop();
		    	
		    	for (auto& v : AL[u]) {
		    		if (dist[v] != INF) continue;
		    		
		    		dist[v] = dist[u] + 1;
		    		
		    		int y = dist[v];
		    		int d = y - root + 1;
		    		if (d > 0) y = root - 1;
		    		else d = 0;
		    		
		    		y -= taken[dist[v]];
		    		int x = taken[dist[v]] + d;
		    		
		    		
		    		// dbg(dist[v]);
		    		// dbg(x, y);
		    		grid[x][y] = v;
		    		taken[dist[v]]++;
		    		
		    		q.push(v);
		    	}
		    }
		    
		    dbg(i);
		    locate(grid);
		    locate(rotate(grid, 1));
		    locate(rotate(grid, 2));
		    locate(rotate(grid, 3));
		    
		    locate(flip(grid));
		    locate(flip(rotate(grid, 1)));
		    locate(flip(rotate(grid, 2)));
		    locate(flip(rotate(grid, 3)));
    		
	    		
    	}
    }
    
    
    
    // locate(grid);
    // locate(rotate(grid, 1));
    // locate(rotate(grid, 2));
    // locate(rotate(grid, 3));
    
    // locate(flip(grid));
    // locate(flip(rotate(grid, 1)));
    // locate(flip(rotate(grid, 2)));
    // locate(flip(rotate(grid, 3)));
    
    
    
    
    
    // for (int i = 0; i < n; i++) {
    	// if (dist[i] == INF) continue;
    	// if (dist[i] > best) {
    		// best = dist[i];
//     		
    	// }
    // }
    
    cout << ans << ln;
    dbg(alive);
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
