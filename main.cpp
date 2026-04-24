// Problem 104 - 采购 (ACMOJ 1028)
// Approach: BFS on grid with one mandatory waypoint (shop=4).
// Compute shortest path from start (2) to every cell and from end/home (3) to every cell.
// The answer is min over all shop cells s: distStart[s] + distEnd[s].
// Obstacles (1) are blocked. Zero-cost transitions on 4? No: standard 4-neighbor grid, cost 1 per move.
// If unreachable, print -1.

#include <bits/stdc++.h>
using namespace std;

static const int INF = 1e9;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m; // columns, rows (as per statement: first n, then m lines)
    if (!(cin >> n >> m)) {
        return 0;
    }
    vector<vector<int>> a(m, vector<int>(n));
    pair<int,int> st{-1,-1}, ed{-1,-1};
    vector<pair<int,int>> shops;
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) {
            int x; cin >> x; a[i][j] = x;
            if (x == 2) st = {i,j};
            else if (x == 3) ed = {i,j};
            else if (x == 4) shops.push_back({i,j});
        }
    }

    auto bfs = [&](pair<int,int> src) {
        vector<vector<int>> dist(m, vector<int>(n, INF));
        if (src.first < 0) return dist; // no source found
        deque<pair<int,int>> dq;
        dist[src.first][src.second] = 0;
        dq.push_back(src);
        static int dx[4] = {1,-1,0,0};
        static int dy[4] = {0,0,1,-1};
        while (!dq.empty()) {
            auto [x,y] = dq.front(); dq.pop_front();
            for (int dir = 0; dir < 4; ++dir) {
                int nx = x + dx[dir];
                int ny = y + dy[dir];
                if (nx < 0 || nx >= m || ny < 0 || ny >= n) continue;
                if (a[nx][ny] == 1) continue; // blocked building
                if (dist[nx][ny] > dist[x][y] + 1) {
                    dist[nx][ny] = dist[x][y] + 1;
                    dq.emplace_back(nx, ny);
                }
            }
        }
        return dist;
    };

    auto dS = bfs(st);
    auto dE = bfs(ed);

    long long ans = LLONG_MAX;
    for (auto &s : shops) {
        int x = s.first, y = s.second;
        if (dS[x][y] >= INF || dE[x][y] >= INF) continue;
        ans = min(ans, (long long)dS[x][y] + dE[x][y]);
    }
    if (ans == LLONG_MAX) cout << -1 << '\n';
    else cout << ans << '\n';
    return 0;
}

