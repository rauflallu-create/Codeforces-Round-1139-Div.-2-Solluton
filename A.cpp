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
typedef int in64;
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
const ll LINF = 1e18;

void solve() {
    in64 n;
    cin>>n;
    string s;
    cin >> s;
    in64 ans = 1;
    for(in64 i = 1; i < n; ++i){
    	if(s[i] == s[0]){
    		ans++;
    	}else{
    		break;
    	}
    }
    cout<<ans<<"\n";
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