#pragma GCC optimize("O3")
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef unsigned long long ull;
typedef double ls;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
typedef vector<int> vi;
typedef vector<ll> vl;
typedef vector<ls> vls;
typedef vector<pii> vpii;
typedef vector<pll> vpll;

#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
#define pb push_back
#define eb emplace_back
#define mp make_pair
#define ff first
#define ss second
#define sz(x) (int)(x).size()
#define endl '\n'

#define forn(i, n) for (int i = 0; i < (int)(n); ++i)
#define for1(i, n) for (int i = 1; i <= (int)(n); ++i)
#define rfor(i, n) for (int i = (int)(n) - 1; i >= 0; --i)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)

#define cinv(v, n) vi v(n); forn(i, n) cin >> v[i];
#define cinvl(v, n) vl v(n); forn(i, n) cin >> v[i];
#define coutv(v) for (auto x : v) cout << x << ' '; cout << '\n';

#define minv(v) *min_element(all(v))
#define maxv(v) *max_element(all(v))
#define sumv(v) accumulate(all(v), 0LL)
#define unq(v) sort(all(v)); v.erase(unique(all(v)), v.end());

#define yes cout << "YES\n"
#define no cout << "NO\n"
#define setbits(x) __builtin_popcountll(x)

#ifndef ONLINE_JUDGE
#define dbg(x) cerr << #x << " = " << (x) << '\n';
#else
#define dbg(x)
#endif

const int MOD = 1e9 + 7;
const int INF = 1e9;
const ll LINF = 1e18;

vi get_dists(int start, int n, const vector<vector<int>>& adj) {
    vi dist(n + 1, -1);
    queue<int> q;
    dist[start] = 0;
    q.push(start);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int v : adj[u]) {
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                q.push(v);
            }
        }
    }
    return dist;
}

int solve_even_no_leaf(int u, int v, int n, const vector<vector<int>>& adj,
                       const vi& distU, const vi& distV) {
    int total_dist = distU[v];
    if (total_dist == 0) return 0;
    if (total_dist % 2 != 0) return INF;

    int D = total_dist / 2;
    int m = -1;
    for1(i, n) {
        if (distU[i] == D && distV[i] == D) {
            m = i;
            break;
        }
    }

    vi parent(n + 1, 0), order;
    vi distM(n + 1, 0);
    queue<int> q;
    q.push(m);
    order.push_back(m);
    while (!q.empty()) {
        int curr = q.front();
        q.pop();
        for (int nxt : adj[curr]) {
            if (nxt != parent[curr]) {
                parent[nxt] = curr;
                distM[nxt] = distM[curr] + 1;
                q.push(nxt);
                order.push_back(nxt);
            }
        }
    }

    vi max_depth(n + 1, 0);
    for (int i = n - 1; i >= 0; --i) {
        int curr = order[i];
        for (int nxt : adj[curr]) {
            if (nxt != parent[curr]) {
                max_depth[curr] = max(max_depth[curr], max_depth[nxt] + 1);
            }
        }
    }

    int res = INF;
    if (adj[m].size() >= 3) {
        res = min(res, D);
    } else {
        for (int start_dir : adj[m]) {
            int curr = start_dir;
            while (true) {
                if (adj[curr].size() >= 3) {
                    if (max_depth[curr] >= D) {
                        res = min(res, distM[curr] + D);
                    }
                    break;
                }
                if (adj[curr].size() == 1) break;
                for (int nxt : adj[curr]) {
                    if (nxt != parent[curr]) {
                        curr = nxt;
                        break;
                    }
                }
            }
        }
    }
    return res;
}

void solve() {
    int n, a, b;
    cin >> n >> a >> b;
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        cin >> u >> v;
        adj[u].pb(v);
        adj[v].pb(u);
    }

    vi distA = get_dists(a, n, adj);
    vi distB = get_dists(b, n, adj);

    int ans = solve_even_no_leaf(a, b, n, adj, distA, distB);

    int best_leaf_a = -1, min_da = INF;
    int best_leaf_b = -1, min_db = INF;

    for1(l, n) {
        if (adj[l].size() == 1) {
            int d1 = min(distA[l], distB[l]);
            int d2 = max(distA[l], distB[l]);
            ans = min(ans, d2);

            if (distA[l] < distB[l]) {
                if (d1 < min_da) {
                    min_da = d1;
                    best_leaf_a = l;
                }
            } else {
                if (d1 < min_db) {
                    min_db = d1;
                    best_leaf_b = l;
                }
            }
        }
    }

    for (int l : {best_leaf_a, best_leaf_b}) {
        if (l == -1) continue;
        int d1 = min(distA[l], distB[l]);
        int d2 = max(distA[l], distB[l]);
        int far_start = (distA[l] >= distB[l]) ? a : b;
        const vi& distFar = (distA[l] >= distB[l]) ? distA : distB;

        int rem = d2 - d1;
        int extra = rem % 2;
        int steps_to_l = d1 + extra;
        int target_dist_from_l = rem - extra;

        if (target_dist_from_l == 0) {
            ans = min(ans, steps_to_l);
        } else {
            vi distL = get_dists(l, n, adj);
            int u = -1;
            for1(i, n) {
                if (distL[i] == target_dist_from_l && distFar[i] == steps_to_l) {
                    u = i;
                    break;
                }
            }
            if (u != -1) {
                vi distU = get_dists(u, n, adj);
                ans = min(ans, steps_to_l + solve_even_no_leaf(l, u, n, adj, distL, distU));
            }
        }
    }

    cout << ans << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

    int t = 1;
    cin >> t;
    while (t--) {
        solve();
    }

    return 0;
}
