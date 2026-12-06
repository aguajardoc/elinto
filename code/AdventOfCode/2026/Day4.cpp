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

int ans = 0;

void solve(string s) {
    int n = s.length();
    
    // Check all lengths from 1 to n
    // Find first where mod buckets all contain same
    for (int len = 1; len <= n; len++) {
    	vector<char> buckets(len, '?');
    	bool poss = true;
    	for (int i = 0; i < n; i++) {
    		if (s[i] == '?') continue;
    		if (buckets[i%len] == '?') {
    			buckets[i%len] = s[i];
    		}
    		else if (buckets[i%len] != s[i]) poss = false;
    	}
    	
    	if (poss) {
    		ans += len;
    		return;
    	}
    }
}

signed main() {
    fast_cin();
    
    int T = 1;
    // cin >> T;
    string s;
    for (int i = 1; i <= T; i++) {
    	string t;
    	while (cin >> t) s += t; 
    }
    
    solve(s);
    cout << ans << ln;

    return 0;
}
// g++ A.cpp && ./a.out <input.in>output.out
