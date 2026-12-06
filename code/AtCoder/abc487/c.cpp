// Problem: C - Melonpan
// Contest: AtCoder - AtCoder Beginner Contest 487
// URL: https://atcoder.jp/contests/abc487/tasks/abc487_c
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
// #define int ll
#define ld long double
#define pb push_back

const ll INF = INT32_MAX / 4;
const ld PI = acos(-1);
const int MOD = 1000000007;
const double eps = 1e-9;

struct State {
	int x, y, turn;
};
int dist[501][501][3];
vector<pair<int, int>> dir = {{0, 1}, {0, -1}, {-1, 0}, {1, 0}};

void solve() {
    int n; cin >> n;
    vector<vector<int>> mat(n, vector<int> (n, 0));
    for (auto& i : mat) for (auto& j : i) cin >> j;
    
    queue<State> q;
    State start = {0,0,1};
    fill_n(&dist[0][0][0], 501*501*3, INF);
    dist[0][0][1] = 1;
    q.push(start);
    
    while (!q.empty()) {
    	State u = q.front();
    	q.pop();
    	
    	for (auto& [dx, dy] : dir) {
    		int nx = u.x + dx;
    		int ny = u.y + dy;
    		int nt = (u.turn + 1) % 2;
    		if (nx < 0 or nx >= n or ny < 0 or ny >= n) continue;
    		
    		if (!nt and mat[nx][ny] >= mat[u.x][u.y]) continue;
    		if (nt and mat[nx][ny] <= mat[u.x][u.y]) continue;
    		if (dist[nx][ny][nt] != INF) continue;
    		
    		dist[nx][ny][nt] = dist[u.x][u.y][u.turn] + 1;
    		q.push({nx, ny, nt});
    	}
    }
    
    int ans = min(dist[n-1][n-1][0], dist[n-1][n-1][1]);
    if (ans == INF) ans = -1;
    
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
