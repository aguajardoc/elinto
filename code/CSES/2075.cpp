// Problem: Reversal Sorting
// Contest: CSES - CSES Problem Set
// URL: https://cses.fi/problemset/task/2075
// Memory Limit: 512 MB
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

// Usage: rng();
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

struct Node {
	int y = rng();
	int v, mx = INF;
	int sz = 1;
	int rev = 0;
	Node* left{};
	Node* right{};
	
	Node (int v) : v(v), mx(v) {}
};

int size(Node* cur) {
	return (cur ? cur->sz:0);
}

int max(Node* cur) {
	return (cur ? cur->mx:0);
}

void push(Node* cur) {
	if (!cur or !cur->rev) return;
	swap(cur->left, cur->right);
	if (cur->left) cur->left->rev ^= 1;
	if (cur->right) cur->right->rev ^= 1;
	
	cur->rev = 0;
}

void update(Node* cur) {
	cur->sz = size(cur->left) + size(cur->right) + 1;
	cur->mx = max({max(cur->left), max(cur->right), cur->v});
}

void print(Node* cur) {
	if (!cur) return;
	push(cur);
	print(cur->left);
	cout << cur->v << " ";
	print(cur->right);
}

Node* merge(Node* a, Node* b) {
	if (!a) return b;
	if (!b) return a;
	
	push(a);
	push(b);
	
	if (a->y > b->y) {
		a->right = merge(a->right, b);
		update(a);
		return a;
	}
	
	b->left = merge(a, b->left);
	update(b);
	return b;
}

pair<Node*, Node*> cut(Node* cur, int k) {
	if (!k) return {nullptr, cur};
	
	push(cur);
	
	if (size(cur->left) < k) {
		auto aux = cut(cur->right, k - size(cur->left) - 1);
		cur->right = aux.first;
		update(cur);
		return {cur, aux.second};
	}
	
	auto aux = cut(cur->left, k);
	cur->left= aux.second;
	update(cur);
	return {aux.first, cur};
}

int dfs(Node* cur, int target) {
	push(cur);
	if (cur->v == target) {
		return size(cur->left);
	}
	
	if (max(cur->left) == target) {
		return dfs(cur->left, target);
	}
	return size(cur->left) + 1 + dfs(cur->right, target);
}

void solve() {
    int n; cin >> n;
    vector<int> a(n); for (auto& i : a) cin >> i;
    
    Node* top = new Node(a[0]);
    for (int i = 1; i < n; i++) {
    	top = merge(top, new Node(a[i]));
    }
    
    vector<pair<int, int>> ans;
    
    for (int i = n - 1; i > 0; i--) {
    	int l = 0, r = i;
    	auto [valid, invalid] = cut(top, i + 1);
    	int res = dfs(valid, i + 1);
    	
    	// dbg(i, res);
    	
    	top = merge(valid, invalid);
    	if (res != i and i) {
    		ans.pb({res, i});
    		
    		auto [x, right] = cut(top, i + 1);
    		auto [left, mid] = cut(x, res);
    		
    		if (mid) mid->rev ^= 1;
    		top = merge(merge(left, mid), right);
    	}
    	
    	// dbg(i);
    	// print(top);
    	// cout << ln;
    }
    
    cout << ans.size() << ln;
    for (auto& [x, y] : ans) {
    	cout << x + 1 << " " << y + 1 << ln;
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
