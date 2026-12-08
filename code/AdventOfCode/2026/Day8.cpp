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
    string seed; cin >> seed >> seed;
    string fake;
    int start, len; 
    cin >> fake >> fake >> start;
    cin >> fake >> fake >> len;
    start--;
    
    int cur = 0, slen = 1;
    while (seed.length() < start + len) {
    	string t = seed.substr(cur, slen);
    	reverse(t.begin(), t.end());
    	seed += t;
    	cur++;
    	slen++;
    }
    
    cout << seed.substr(start, len) << ln;
    
    map<string, int> seen;
    map<string, int> last;
    for (int i = 0; i + len < seed.length(); i++) {
    	string t = seed.substr(i, len);
    	if (seen.count(t)) {
    		int p = seen[t];
    		if (p == 54949) {
	    		dbg(p, i);
	    		int d = i - last[t];
	    		dbg(d);
	    		cout << ln;
	    		// cout << t << ln << ln;
    		}
    	}
    	else seen[t] = i;
    	
    	last[t] = i;
    }
    
    for (auto& [t, p] : seen) {
    	// if (last[t] != p)cout << p << ln;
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
