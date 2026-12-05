#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

const int NEG_INF = -1e9;

void solve() {
    int n, k;
    cin >> n >> k;
    string c;
    cin >> c;

    vector<vector<int>> adj(n);
    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        cin >> u >> v;
        --u; --v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // Handle k = 0 separately in O(n) for maximum speed
    if (k == 0) {
        vector<bool> vis(n, false);
        int spyro = 1;
        for (int i = 0; i < n; ++i) {
            if (!vis[i]) {
                int cnt = 0;
                vector<int> q = {i};
                vis[i] = true;
                for (int idx = 0; idx < (int)q.size(); ++idx) {
                    int u = q[idx];
                    cnt++;
                    for (int v : adj[u]) {
                        if (!vis[v] && c[v] == c[u]) {
                            vis[v] = true;
                            q.push_back(v);
                        }
                    }
                }
                spyro = max(spyro, cnt);
            }
        }
        cout << spyro << "\n";
        return;
    }

    auto weight = [&](int from, int to) {
        return (c[from] - c[to] + 26) % 26;
    };

    // Merge two knapsack arrays A and B with edge cost w
    auto merge = [&](const vector<int>& A, const vector<int>& B, int w) {
        vector<int> res = A;
        int maxA = k, maxB = k;
        while (maxA >= 0 && A[maxA] < 0) maxA--;
        while (maxB >= 0 && B[maxB] < 0) maxB--;
        if (maxA < 0 || maxB < 0) return res;

        for (int i = 0; i <= maxA; ++i) {
            if (A[i] < 0) continue;
            int limit = min(maxB, k - w - i);
            for (int j = 0; j <= limit; ++j) {
                if (B[j] >= 0) {
                    res[i + j + w] = max(res[i + j + w], A[i] + B[j]);
                }
            }
        }
        return res;
    };

    vector<vector<int>> children(n);
    vector<vector<int>> down(n, vector<int>(k + 1, NEG_INF));

    // 1. Bottom-up DFS
    auto dfs_down = [&](auto& self, int u, int p) -> void {
        down[u][0] = 1;
        for (int v : adj[u]) {
            if (v == p) continue;
            children[u].push_back(v);
            self(self, v, u);
            down[u] = merge(down[u], down[v], weight(u, v));
        }
    };

    dfs_down(dfs_down, 0, -1);

    vector<vector<int>> up(n, vector<int>(k + 1, NEG_INF));
    up[0][0] = 1;

    // 2. Top-down Rerooting DFS
    auto dfs_up = [&](auto& self, int u) -> void {
        int m = children[u].size();
        if (m == 0) return;

        vector<vector<int>> pref(m + 1, vector<int>(k + 1, NEG_INF));
        pref[0] = up[u];
        for (int i = 0; i < m; ++i) {
            int v = children[u][i];
            pref[i + 1] = merge(pref[i], down[v], weight(u, v));
        }

        vector<int> suff(k + 1, NEG_INF);
        suff[0] = 1;

        for (int i = m - 1; i >= 0; --i) {
            int v = children[u][i];
            // Combine pref[i] (has up[u] + first i children) and suff (has remaining children)
            // Subtract 1 because u is counted in both pref[i] and suff
            vector<int> without_v(k + 1, NEG_INF);
            int maxP = k, maxS = k;
            while (maxP >= 0 && pref[i][maxP] < 0) maxP--;
            while (maxS >= 0 && suff[maxS] < 0) maxS--;

            for (int a = 0; a <= maxP; ++a) {
                if (pref[i][a] < 0) continue;
                int limit = min(maxS, k - a);
                for (int b = 0; b <= limit; ++b) {
                    if (suff[b] >= 0) {
                        without_v[a + b] = max(without_v[a + b], pref[i][a] + suff[b] - 1);
                    }
                }
            }

            // Transition to up[v] using edge v -> u
            int w_up = weight(v, u);
            up[v][0] = 1;
            for (int j = 0; j + w_up <= k; ++j) {
                if (without_v[j] >= 0) {
                    up[v][j + w_up] = max(up[v][j + w_up], 1 + without_v[j]);
                }
            }

            suff = merge(suff, down[v], weight(u, v));
        }

        for (int v : children[u]) {
            self(self, v);
        }
    };

    dfs_up(dfs_up, 0);

    // 3. Combine down[u] and up[u] for every vertex u
    int spyro = 1;
    for (int u = 0; u < n; ++u) {
        // Compute prefix max of up[u] for O(k) combination
        vector<int> pref_up(k + 1, NEG_INF);
        pref_up[0] = up[u][0];
        for (int j = 1; j <= k; ++j) {
            pref_up[j] = max(pref_up[j - 1], up[u][j]);
        }
        for (int j = 0; j <= k; ++j) {
            if (down[u][j] >= 0 && pref_up[k - j] >= 0) {
                spyro = max(spyro, down[u][j] + pref_up[k - j] - 1);
            }
        }
    }

    cout << spyro << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}
