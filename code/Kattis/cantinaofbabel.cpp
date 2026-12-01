// Problem: Cantina of Babel
// Contest: Kattis
// URL: https://open.kattis.com/problems/cantinaofbabel
// Memory Limit: 1024 MB
// Time Limit: 1000 ms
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

vector<vector<int>> AL, ALT, can_understand;
vector<int> can_speak, S, visited, scc_size;
map<string, int> pmap, lmap;
int scc, mx_scc;

void parse_input() {
	string s; getline(cin, s);
	string cur;
	string name;
	vector<string> langs;
	
	s += ' ';
	for (auto& c : s) {
		if (c == ' ') {
			if (cur.empty()) continue;
			
			if (name.empty()) {
				name = cur;
			}
			else langs.pb(cur);
			cur.clear();
		}
		else cur += c;
	}
	
	
	pmap[name] = pmap.size();
	for (auto& l : langs) {
		if (!lmap.count(l)) lmap[l] = lmap.size();
	}
	
	int u = pmap[name];
	
	can_speak[u] = lmap[langs[0]];
	for (int i = 0; i < langs.size(); i++) {
		can_understand[lmap[langs[i]]].pb(u);
	}
	
}

void dfs(int u, int pass) {
	visited[u] = true;
	if (pass) scc_size[scc]++;
	
	auto& L = (pass ? ALT:AL);
	for (auto& v : L[u]) {
		if (visited[v]) continue;
		dfs(v, pass);
	}
	
	S.pb(u);
}

void solve() {
    int n; cin >> n;
    int ML = n * 21;
    AL.assign(n, vector<int>());
    ALT.assign(n, vector<int>());
    can_understand.assign(ML, vector<int>());
    can_speak.assign(n, -1);
    S.clear();
    visited.assign(n, 0);
    scc_size.clear();
    scc = 0, mx_scc = 0;
    cin.ignore();
    
    for (int i = 0; i < n; i++) {
    	parse_input();
    }
    
    for (int u = 0; u < n; u++) {
    	// Check who can understand this lang and connect
    	int lang = can_speak[u];
    	for (auto& v : can_understand[lang]) {
    		if (v != u) {
    			AL[u].pb(v);
    			ALT[v].pb(u);
    		}
    	}
    }
    
    for (int i = 0; i < n; i++) {
    	if (!visited[i]) dfs(i, 0);
    }
    
    visited.assign(n, 0);
    for (int i = n - 1; i >= 0; i--) {
    	if (!visited[S[i]]) {
    		scc_size.pb(0);
    		dfs(S[i], 1);
    		
    		mx_scc = max(mx_scc, scc_size.back());
    		scc++;
    	}
    }
    
    cout << n - mx_scc << ln;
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
