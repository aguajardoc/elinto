// Problem: Problem 3. Cow Navigation
// Contest: USACO - USACO 2017 January Contest, Gold
// URL: https://usaco.org/index.php?page=viewproblem2&cpid=695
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
    freopen("cownav.in", "r", stdin); \
    freopen("cownav.out", "w", stdout)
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

struct State {
	int x1, y1, d1, x2, y2, d2;
	bool operator==(const auto& oth) const {
		return make_tuple(x1,y1,d1,x2,y2,d2) == make_tuple(oth.x1, oth.y1, oth.d1, oth.x2, oth.y2, oth.d2);
	}
};

int dist[21][21][6][21][21][6];
int dx[4] = {-1, 0, 1, 0};
int dy[4] = {0, -1, 0, 1};
int n;
vector<string> mat;
// up, left, down, right
// d1 default = 0
// d2 default = 3

State turn_left(State u) {
	State v = u;
	if (v.d1 != 5)
	v.d1 = ((v.d1+1) % 4 + 4) % 4;
	if (v.d2 != 5)
	v.d2 = ((v.d2+1) % 4 + 4) % 4;
	
	return v;
}

State turn_right(State u) {
	State v = u;
	if (v.d1 != 5)
	v.d1 = ((v.d1-1) % 4 + 4) % 4;
	if (v.d2 != 5)
	v.d2 = ((v.d2-1) % 4 + 4) % 4;
	
	return v;
}

State move_forward(State u) {
	State v = u;
	
	if (v.d1 != 5) {
		v.x1 += dx[u.d1];
		v.y1 += dy[u.d1];
		
		v.x1 = max(0ll, v.x1);
		v.x1 = min(n-1, v.x1);
	
		v.y1 = max(0ll, v.y1);
		v.y1 = min(n-1, v.y1);
		
		if (mat[v.x1][v.y1] == 'H') {
			v.x1 = u.x1;
			v.y1 = u.y1;
		}
		
		if (v.x1 == 0 and v.y1 == n - 1) v.d1 = 5;
	}
	
	if (v.d2 != 5) {
		v.x2 += dx[u.d2];
		v.y2 += dy[u.d2];
		
		v.x2 = max(0ll, v.x2);
		v.x2 = min(n-1, v.x2);
		
		v.y2 = max(0ll, v.y2);
		v.y2 = min(n-1, v.y2);
		
		if (mat[v.x2][v.y2] == 'H') {
			v.x2 = u.x2;
			v.y2 = u.y2;
		}
		
		if (v.x2 == 0 and v.y2 == n - 1) v.d2 = 5;
	}
	
	return v;
}

void solve() {
    cin >> n;
    mat.resize(n);
    for (auto& i : mat) cin >> i;
    fill_n(&dist[0][0][0][0][0][0], 21*21*6*21*21*6, INF);
    
    queue<State> q;
    q.push({n-1,0,0,n-1,0,3});
    dist[n-1][0][0][n-1][0][3] = 0;
    
    while (!q.empty()) {
    	State u = q.front();
    	q.pop();
    	
    	int d = dist[u.x1][u.y1][u.d1][u.x2][u.y2][u.d2];
    	
    	// Turn left
    	State v1 = turn_left(u);
    	
    	// Turn right
    	State v2 = turn_right(u);
    	
    	// Move forward
    	State v3 = move_forward(u);
    	
    	State v[3] = {v1, v2, v3};
    	for (int i = 0; i < 3; i++) {
    		if (u == v[i]) continue;
    		if (dist[v[i].x1][v[i].y1][v[i].d1][v[i].x2][v[i].y2][v[i].d2] != INF) continue;
    		
    		dist[v[i].x1][v[i].y1][v[i].d1][v[i].x2][v[i].y2][v[i].d2] = d + 1;
    		q.push(v[i]);
    	}
    }
    
    int ans = dist[0][n-1][5][0][n-1][5];
    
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
