// Problem: D. Palindromic characteristics
// Contest: Codeforces - Codeforces Round 427 (Div. 2)
// URL: https://codeforces.com/contest/835/problem/D
// Memory Limit: 256 MB
// Time Limit: 3000 ms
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

typedef uint64_t ull;
struct H {
	ull x; H(ull x=0) : x(x) {}
	H operator+ (H o) { return x + o.x + (x + o.x < x); }
	H operator- (H o) { return *this + ~o.x; }
	H operator* (H o) { auto m = (__uint128_t)x * o.x;
	    return H((ull)m) + (ull)(m >> 64); }
	ull get() const { return x + !~x; }
	bool operator==(H o) const { return get() == o.get(); }
	bool operator< (H o) const { return get() < o.get(); }
};

static const H C = (ll)1e11+3;

struct HashInterval {
	vector<H> ha, pw;
	HashInterval() {}
	HashInterval(string &str) : ha(str.size() + 1), pw(ha) {
		pw[0] = 1;
		for (int i = 0; i < str.size(); i++) {
			ha[i+1] = ha[i] * C + str[i];
			pw[i+1] = pw[i] * C;
		}
	}
	H hashInterval(int a, int b) { // [a, b)
		return ha[b] - ha[a] * pw[b-a];
	}
	void extend(int oldsz, string& str) {
		ha.resize(str.size() + 1);
		pw.resize(str.size() + 1);
		for (int i = oldsz; i < str.size(); i++) {
			ha[i+1] = ha[i] * C + str[i];
			pw[i+1] = pw[i] * C;
		}
	}
};

int n;
string s, rs;
HashInterval HS, HRS;

bool is_pal(int l, int r) {
	int revl = n - 1 - r;
	int revr = n - 1 - l;
	
	return (HS.hashInterval(l, r).x == HRS.hashInterval(revl, revr).x);
}

int get_palindromicity(int l, int r) {
	if (l == r) return 0;
	
	int len = (r - l + 1) / 2;
	int L1 = l;
	int R1 = l + len - 1;
	int L2 = r - len + 1;
	int R2 = r;
	
	if (HS.hashInterval(L1, R1).x != HS.hashInterval(L2, R2).x) return 0;
	if (!is_pal(L1, R1) or !is_pal(L2, R2)) return 0;
	
	return get_palindromicity(L1, R1) + 1;
}


void solve() {
    cin >> s;
    n = s.length();
    HS = HashInterval(s);
    rs = s;
    reverse(rs.begin(), rs.end());
    HRS = HashInterval(rs);
    
    vector<int> ans(n, 0);
    
    for (int i = 0; i < n; i++) {
    	for (int j = i; j < n; j++) {
    		if (!is_pal(i, j)) continue;
    		int p = get_palindromicity(i, j) + 1;
    		
    		for (int k = 0; k < p; k++) ans[k]++;
    	}	
    }
    
    for (auto& i : ans) {
    	cout << i << " ";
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
