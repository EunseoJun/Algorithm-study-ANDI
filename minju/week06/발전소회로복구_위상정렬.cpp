#include <bits/stdc++.h>
using namespace std;

/*
 * [풀이 3] BFS 거리표 + 위상정렬(진입차수) 백트래킹
 *
 * seqs [a, b] = "a를 켠 뒤에 b를 켤 수 있다" → a → b 간선
 * 패널을 켜는 순서 = 이 그래프의 위상정렬 순서 하나.
 *
 * 주의: 위상정렬을 그냥 한 번 돌리면 "조건을 지키는 순서" 하나만 나온다.
 *       그 순서가 가장 빠르다는 보장은 없다.
 *       (순서가 딱 하나로 정해지는 입력이라면 그걸로 끝)
 *       최솟값을 구하려면 가능한 위상정렬 순서를 전부 살펴봐야 한다.
 *
 * 방법: Kahn 알고리즘처럼 진입차수(inDegree)를 관리하면서 DFS로 모든 순서를 탐색
 *  - inDegree[j] == 0 이고 아직 안 켠 패널 = 지금 바로 켤 수 있는 패널
 *  - 그 패널을 켜면, 그 패널 뒤에 와야 하는 패널들의 진입차수를 1 줄인다
 *  - 다 돌아보고 나면 진입차수를 다시 되돌린다 (백트래킹)
 *
 * 가지치기 (이게 없으면 최악 15! 이라 시간 초과)
 *  1) 지금까지 걸린 시간 >= 지금까지 찾은 최솟값  → 더 볼 필요 없음
 *  2) best[mask][last]: 같은 패널들을 켜고 같은 패널에 서 있는 상태에
 *     예전에 더 빨리(또는 같게) 온 적이 있으면 → 더 볼 필요 없음
 *     (비트마스크 풀이에서 "겹치는 경우를 하나로" 본 것과 같은 생각)
 *  3) 가까운 패널부터 먼저 가 봐서 좋은 답을 일찍 찾는다 → 1)이 더 잘 걸린다
 *
 * 거리표 만드는 부분은 비트마스크 풀이와 똑같다.
 */

const int INF = 1000000000;

int panelCount;
vector<vector<int>> travelTime;   // 패널 → 패널 이동 시간
vector<vector<int>> nextOf;       // a → b 간선 (a 다음에 켤 수 있는 패널들)
vector<int> inDegree;             // 아직 안 켠 선행 패널 수
vector<vector<int>> best;         // best[mask][last] = 그 상태에 도착한 가장 빠른 시간
int answer;

void dfs(int mask, int last, int timeSoFar) {
    if (timeSoFar >= answer) return;                          // 가지치기 1
    if (mask == (1 << panelCount) - 1) {
        answer = timeSoFar;
        return;
    }

    // 지금 켤 수 있는 패널(진입차수 0)을 가까운 순으로
    vector<pair<int, int>> candidates;                        // {이동 시간, 패널}
    for (int next = 0; next < panelCount; next++) {
        if (mask & (1 << next)) continue;
        if (inDegree[next] != 0) continue;
        if (travelTime[last][next] >= INF) continue;
        candidates.push_back({travelTime[last][next], next});
    }
    sort(candidates.begin(), candidates.end());               // 가지치기 3

    for (auto& cand : candidates) {
        int cost = cand.first, next = cand.second;
        int nextMask = mask | (1 << next);
        int nextTime = timeSoFar + cost;
        if (nextTime >= best[nextMask][next]) continue;       // 가지치기 2
        best[nextMask][next] = nextTime;

        for (int after : nextOf[next]) inDegree[after]--;     // next를 켰으니 진입차수 감소
        dfs(nextMask, next, nextTime);
        for (int after : nextOf[next]) inDegree[after]++;     // 되돌리기
    }
}

vector<vector<int>> bfs(vector<string>& grid, int startRow, int startCol) {
    int rows = grid.size();
    int cols = grid[0].size();
    vector<vector<int>> distance(rows, vector<int>(cols, INF));

    int moveRow[4] = {-1, 1, 0, 0};
    int moveCol[4] = {0, 0, -1, 1};

    queue<pair<int, int>> q;
    distance[startRow][startCol] = 0;
    q.push({startRow, startCol});

    while (!q.empty()) {
        int row = q.front().first;
        int col = q.front().second;
        q.pop();
        for (int dir = 0; dir < 4; dir++) {
            int nextRow = row + moveRow[dir];
            int nextCol = col + moveCol[dir];
            if (nextRow < 0 || nextRow >= rows || nextCol < 0 || nextCol >= cols) continue;
            if (grid[nextRow][nextCol] == '#') continue;
            if (distance[nextRow][nextCol] != INF) continue;
            distance[nextRow][nextCol] = distance[row][col] + 1;
            q.push({nextRow, nextCol});
        }
    }
    return distance;
}

int solution(int h, vector<string> grid, vector<vector<int>> panels, vector<vector<int>> seqs) {
    int rows = grid.size();
    int cols = grid[0].size();
    panelCount = panels.size();

    // ---- 거리표 (비트마스크 풀이와 동일) ----
    int elevatorRow = 0, elevatorCol = 0;
    for (int r = 0; r < rows; r++)
        for (int c = 0; c < cols; c++)
            if (grid[r][c] == '@') { elevatorRow = r; elevatorCol = c; }

    vector<int> panelFloor(panelCount), panelRow(panelCount), panelCol(panelCount);
    for (int i = 0; i < panelCount; i++) {
        panelFloor[i] = panels[i][0];
        panelRow[i]   = panels[i][1] - 1;
        panelCol[i]   = panels[i][2] - 1;
    }

    vector<vector<int>> distFromElevator = bfs(grid, elevatorRow, elevatorCol);
    vector<vector<vector<int>>> distFromPanel(panelCount);
    for (int i = 0; i < panelCount; i++)
        distFromPanel[i] = bfs(grid, panelRow[i], panelCol[i]);

    travelTime.assign(panelCount, vector<int>(panelCount, INF));
    for (int from = 0; from < panelCount; from++) {
        for (int to = 0; to < panelCount; to++) {
            if (panelFloor[from] == panelFloor[to]) {
                travelTime[from][to] = distFromPanel[from][panelRow[to]][panelCol[to]];
            } else {
                int toElevator   = distFromElevator[panelRow[from]][panelCol[from]];
                int fromElevator = distFromElevator[panelRow[to]][panelCol[to]];
                if (toElevator < INF && fromElevator < INF)
                    travelTime[from][to] = toElevator + abs(panelFloor[from] - panelFloor[to]) + fromElevator;
            }
        }
    }

    // ---- 위상정렬용 그래프 ----
    // 같은 조건이 두 번 들어와도 진입차수가 두 번 세지지 않게 set으로 중복 제거
    set<pair<int, int>> edges;
    for (auto& seq : seqs) edges.insert({seq[0] - 1, seq[1] - 1});

    nextOf.assign(panelCount, {});
    inDegree.assign(panelCount, 0);
    for (auto& edge : edges) {
        nextOf[edge.first].push_back(edge.second);
        inDegree[edge.second]++;
    }

    // ---- 모든 위상정렬 순서 탐색 ----
    best.assign(1 << panelCount, vector<int>(panelCount, INF));
    answer = INF;
    dfs(0, 0, 0);   // 1번 패널 자리(0번)에 서 있고, 아직 아무것도 안 켬
    return answer;
}
