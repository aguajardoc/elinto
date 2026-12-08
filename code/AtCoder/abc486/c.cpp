// Problem: C - Skip Lighting
// Contest: AtCoder - AtCoder Beginner Contest 486
// URL: https://atcoder.jp/contests/abc486/tasks/abc486_c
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
    int n, k; cin >> n >> k;
    string s; cin >> s;
    vector<int> buckets(k, 0);
    for (int i = 0; i < k; i++) {
    	int state = 0;
    	for (int j = i; j < n; j += k) {
    		if (!state) {
    			if (s[j] == 'o') {
    				state = 1;
    				buckets[i]++;
    			}
    		}
    		else {
    			if (s[j] == '.') {
    				state = 0;
    			}
    		}
    	}
    }
    
    int ans = 0;
    for (auto& i : buckets) ans += i;
    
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
