#include <bits/stdc++.h>
using namespace std;
const int INF = 1e9;
int n, m;
vector<string> g;

vector<int> bfs(int start) {                 // 칸 번호 = r*m + c
    vector<int> d(n * m, INF);
    queue<int> q; d[start] = 0; q.push(start);
    int dr[] = {-1, 1, 0, 0}, dc[] = {0, 0, -1, 1};
    while (!q.empty()) {
        int cur = q.front(); q.pop();
        int r = cur / m, c = cur % m;
        for (int t = 0; t < 4; t++) {
            int nr = r + dr[t], nc = c + dc[t], nxt = nr * m + nc;
            if (nr < 0 || nr >= n || nc < 0 || nc >= m || g[nr][nc] == '#' || d[nxt] != INF) continue;
            d[nxt] = d[cur] + 1; q.push(nxt);
        }
    }
    return d;
}

int solution(int h, vector<string> grid, vector<vector<int>> panels, vector<vector<int>> seqs) {
    g = grid; n = g.size(); m = g[0].size();
    int k = panels.size(), E = 0;
    for (int i = 0; i < n * m; i++) if (g[i / m][i % m] == '@') E = i;

    vector<int> fl(k), pos(k);
    for (int i = 0; i < k; i++) { fl[i] = panels[i][0]; pos[i] = (panels[i][1] - 1) * m + panels[i][2] - 1; }

    vector<int> de = bfs(E);
    vector<vector<int>> dist(k, vector<int>(k, INF));
    for (int i = 0; i < k; i++) {
        vector<int> d = bfs(pos[i]);
        for (int j = 0; j < k; j++) {
            if (fl[i] == fl[j]) dist[i][j] = d[pos[j]];
            else if (de[pos[i]] < INF && de[pos[j]] < INF)
                dist[i][j] = de[pos[i]] + abs(fl[i] - fl[j]) + de[pos[j]];
        }
    }

    vector<int> pre(k, 0);
    for (auto& s : seqs) pre[s[1] - 1] |= 1 << (s[0] - 1);

    int FULL = (1 << k) - 1;
    vector<vector<int>> dp(1 << k, vector<int>(k, INF));
    for (int j = 0; j < k; j++) if (!pre[j]) dp[1 << j][j] = dist[0][j];

    for (int mask = 1; mask <= FULL; mask++)
        for (int last = 0; last < k; last++) {
            if (dp[mask][last] >= INF) continue;
            for (int nx = 0; nx < k; nx++) {
                if ((mask >> nx & 1) || (pre[nx] & mask) != pre[nx] || dist[last][nx] >= INF) continue;
                int& t = dp[mask | 1 << nx][nx];
                t = min(t, dp[mask][last] + dist[last][nx]);
            }
        }
    return *min_element(dp[FULL].begin(), dp[FULL].end());
}
