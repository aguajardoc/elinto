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

struct Point {
	int x, y;
	
	bool operator<(const auto& oth) const {
		return make_pair(x, y) < make_pair(oth.x, oth.y);
	}
};

struct Dependency {
	Point loc;
	int num_dep;
	string dep1, dep2;
	int fdep1, fdep2;
};

struct Item {
	string name;
	vector<Dependency> deps;
};

map<string, Point> item_to_loc;
map<string, int> item_to_idx;
map<Point, string> loc_to_item;
map<string, vector<int>> dep_map;
vector<Item> items;
map<string, int> touched;
queue<Item> q;

pair<int, int> get_loc(string s) {
	string cur;
	string x, y;
	s += ',';
	for (auto& c : s) {
		if (c == ',') {
			if (x.empty()) x = cur;
			else y = cur;
			cur.clear();
		}
		else cur += c;
	}
	
	return {stoi(x), stoi(y)};
}

void parse(string s) {
	string cur;
	s += ' ';
	string item;
	Point loc;
	string dep1, dep2;
	int type = -1;
	
	for (auto& c : s) {
		if (c == ' ') {
			if (item.empty()) {
				item = cur;
			}
			else if (cur == "is") {
				
			}
			else if (type == -1) {
				if (cur == "at") type = 0;
				else if (cur == "between") type = 2;
				else {
					type = 1;
					auto [x, y] = get_loc(cur);
					loc.x = x;
					loc.y = y;
				}
			}
			else if (type == 0) {
				auto [x,y] = get_loc(cur);
				loc.x = x;
				loc.y = y;
			}
			else if (type == 1) {
				if (cur == "from") {}
				else dep1 = cur;
			}
			else if (type == 2) {
				if (dep1.empty()) dep1 = cur;
				else if (cur == "and") {}
				else if (dep2.empty()) dep2 = cur;
			}
			cur.clear();
		}
		else cur += c;
	}
	
	if (item_to_idx.count(item)) {
		int idx = item_to_idx[item];
		items[idx].deps.pb({loc, type, dep1, dep2, 0, 0});
		dep_map[dep1].pb(idx);
		dep_map[dep2].pb(idx);
	}
	else {
		Item new_item = {item, {{loc, type, dep1, dep2, 0, 0}}};
		item_to_idx[item] = items.size();
		dep_map[dep1].pb(items.size());
		dep_map[dep2].pb(items.size());
		
		items.pb(new_item);
		if (!type) {
			q.push(new_item);
		}
	}
	
	if (type == 1) {
		if (item_to_idx.count(dep1)) {
			int idx = item_to_idx[dep1];
			items[idx].deps.pb({{-loc.x, -loc.y}, type, item, dep2, 0, 0});
			dep_map[item].pb(idx);
			dep_map[dep2].pb(idx);
		}
		else {
			Item new_item_2 = {dep1, {{{-loc.x, -loc.y}, type, item, dep2, 0, 0}}};
			item_to_idx[dep1] = items.size();
			dep_map[item].pb(items.size());
			dep_map[dep2].pb(items.size());
			items.pb(new_item_2);
		}
	}
}

void free_deps(Item u) {
	for (auto& idx : dep_map[u.name]) {
		Item& v = items[idx];
		if (touched[v.name]) continue;
		
		bool poss = false;
		for (auto& x : v.deps) {
			if (poss) break;
			if (x.num_dep == 1) {
				q.push(v);
				poss = true;
			}
			else if (x.num_dep == 2) {
				if (x.dep1 == u.name) x.fdep1 = 1;
				else if (x.dep2 == u.name) x.fdep2 = 1;
				
				if (x.fdep1 and x.fdep2) q.push(v);
			}
		}
	}
}

void solve() {
    string s;
    while (getline(cin, s)) {
    	parse(s);
    }
    
    int n = items.size();
    
    while (!q.empty()) {
    	Item u = q.front();
    	q.pop();
    	if (touched[u.name]) continue;
    	
    	touched[u.name] = true;
    	
    	for (auto& x : u.deps) {
	    	if (!x.num_dep) {
	    		item_to_loc[u.name] = x.loc;
	    		loc_to_item[item_to_loc[u.name]] = u.name;
	    	}
	    	else if (x.num_dep == 1) {
	    		if (!item_to_loc.count(x.dep1)) continue;
	    		Point ref = item_to_loc[x.dep1];
	    		item_to_loc[u.name] = {ref.x + x.loc.x, ref.y + x.loc.y};
	    		loc_to_item[item_to_loc[u.name]] = u.name;
	    	}
	    	else {
	    		if (!item_to_loc.count(x.dep1)) continue;
	    		if (!item_to_loc.count(x.dep2)) continue;
	    		Point r1 = item_to_loc[x.dep1];
	    		Point r2 = item_to_loc[x.dep2];
	    		Point avg = {(r1.x+r2.x)/2, (r1.y+r2.y)/2};
	    		item_to_loc[u.name] = avg;
	    		loc_to_item[item_to_loc[u.name]] = u.name;
	    	}
    	}
    	
    	
    	free_deps(u);
    }
    
    Point shovel = item_to_loc["NH"];
    
    cout << shovel.x<<","<<shovel.y << ln;
    
    vector<pair<int, int>> dir = {{-1, -1}, {-1, 1}, {1, -1}, {1, 1}};
    
    vector<int> v,vx,vy;
    
    for (auto& i : items) {
    	vx.pb(item_to_loc[i.name].x);
    	vy.pb(item_to_loc[i.name].y);
    }
    
    sort(v.begin(), v.end());
    v.resize(unique(v.begin(), v.end()) - v.begin());
    
    sort(vx.begin(), vx.end());
    vx.resize(unique(vx.begin(), vx.end()) - vx.begin());
    
    sort(vy.begin(), vy.end());
    vy.resize(unique(vy.begin(), vy.end()) - vy.begin());
    
    
    int m = 215;
    vector<vector<int>> grid(m, vector<int>(m, 0));
    
    for (auto& i : items) {
    	auto& p = item_to_loc[i.name];
    	// p.x = lower_bound(vx.begin(), vx.end(), p.x) - vx.begin();
    	// p.y = lower_bound(vy.begin(), vy.end(), p.y) - vy.begin();
    	
    	// if (i.name == "PJ") {
			// dbg(i.name);
			if (p.x and p.y)dbg(p.x, p.y);
    	// }
    	// grid[p.x][p.y] = 1;
    }
	
	
	// for (auto& i : grid) {
		// for (auto& j : i) {
			// cout << j << " ";
		// }
		// cout << ln;
	// }    
    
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
