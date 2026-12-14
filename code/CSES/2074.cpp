// Problem: Reversals and Sums
// Contest: CSES - CSES Problem Set
// URL: https://cses.fi/problemset/task/2074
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
	int v = 0;
	int sum = 0;
	bool rev = 0;
	int sz = 1;
	Node* left{};
	Node* right{};
	
	Node(int v) : v(v), sum(v) {}
};

int size(Node* cur) {
	return (cur ? cur->sz:0);
}

int sum(Node* cur) {
	return (cur ? cur->sum:0);
}

void update(Node* cur) {
	cur->sz = size(cur->left) + size(cur->right) + 1; 
	cur->sum = sum(cur->left) + sum(cur->right) + cur->v;
}

void push(Node* cur) {
	if (!cur or !cur->rev) return;
	swap(cur->left, cur->right);
	if (cur->left) cur->left->rev ^= 1;
	if (cur->right) cur->right->rev ^= 1;
	cur->rev = 0;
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
	cur->left = aux.second;
	update(cur);
	return {aux.first, cur};
}

void solve() {
    int n, m; cin >> n >> m;
    vector<int> a(n); for (auto& i : a) cin >> i;
    
    Node* top = new Node(a[0]);
    for (int i = 1; i < n; i++) {
    	top = merge(top, new Node(a[i]));
    }
    
    while (m--) {
    	int type; cin >> type;
    	int l, r; cin >> l >> r;
    	
    	auto [x, right] = cut(top, r);
    	auto [left, mid] = cut(x, l - 1);
    	
    	if (type == 1) {
    		if (mid) mid->rev ^= 1;
    	}
    	else {
    		cout << mid->sum << ln;
    	}
    	
    	top = merge(merge(left, mid), right);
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
