// Problem: D - Two stamps
// Contest: AtCoder - AtCoder Beginner Contest 487
// URL: https://atcoder.jp/contests/abc487/tasks/abc487_d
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

vector<int> cover;
vector<pair<int, int>> s, t;
int covered, n, m, fake;

pair<int, int> touch_points(int pivot, int o) {
	int tpivot =(o ? m-1:0);
	int ox = t[tpivot].first - s[pivot].first;
	int oy = t[tpivot].second - s[pivot].second;
	
	for (auto& [x, y] : s) {
		
		pair<int, int> check = {ox + x, oy + y};
		
		// dbg(x, y);
		// dbg(ox+x, oy+y);
		// cout << ln;
		
		auto it = lower_bound(t.begin(), t.end(), check);
		if (it != t.end() and *it == check) {
			if (!cover[it-t.begin()]) {
				cover[it-t.begin()] = 1;
				covered++;
			}
		}
		else fake = true;
	}
	
	return {ox, oy};
}

void solve() {
	cin >> n >> m;
	s.resize(n), t.resize(m);
	cover.assign(m, 0);
	for (int i = 0; i < n; i++) {
		cin >> s[i].first >> s[i].second;
	}
	for (int i = 0; i < m; i++) {
		cin >> t[i].first >> t[i].second;
	}
    // if |T| > 2*|S|, impossible
    if (m > 2 * n) {
    	cout << -1 << ln;
    	return;
    }
    
    sort(s.begin(), s.end());
    sort(t.begin(), t.end());
    
    fake = 0;
    auto [o1, o2] = touch_points(0, 0);
    if (covered == m and !fake) {
    	cout << 1 << ln;
    	cout << o1 << " " << o2 << ln;
    	return;
    }
    fake = 0;
    covered = 0;
    cover.assign(m,0);
    
    auto [o3, o4] = touch_points(n-1, 1);
    if (covered == m and !fake) {
    	cout << 1 << ln;
    	cout << o3 << " " << o4 << ln;
    	return;
    }
    
    fake = 0;
    covered = 0;
    cover.assign(m,0);
    
    // Align each, and cover
    auto [o5, o6] = touch_points(0, 0);
    auto [o7, o8] = touch_points(n-1, 1);
    if (covered == m and !fake) {
    	cout << 2 << ln;
    	cout << o5 << " " << o6 << ln;
    	cout << o7 << " " << o8 << ln;
    	return;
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
