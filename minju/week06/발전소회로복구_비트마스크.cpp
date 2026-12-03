#include <bits/stdc++.h>
using namespace std;

/*
 * [풀이 2] BFS 거리표 + 비트마스크 DP  (내가 푼 방식)
 *
 * 1단계: BFS로 패널 사이 거리표 만들기
 *  - 모든 층의 구조가 같으므로 BFS는 층마다 할 필요 없이
 *    "엘리베이터에서 1번 + 패널마다 1번"만 돌리면 된다.
 *  - 같은 층:   패널 i → 패널 j  = BFS 거리 그대로
 *  - 다른 층:   패널 i → 엘리베이터 + 층 차이 + 엘리베이터 → 패널 j
 *
 * 2단계: 비트마스크 DP
 *  - dp[mask][last] = mask에 있는 패널들을 켰고, 마지막에 last를 켠 상태의 최소 시간
 *  - 1 2 4 3 과 2 1 4 3 처럼 "켠 패널 집합 + 지금 서 있는 패널"이 같으면
 *    앞으로 할 일이 완전히 똑같으므로 더 짧은 것 하나만 기억하면 된다.
 *    → 15! 개의 순서가 2^15 × 15 ≈ 50만 개의 상태로 줄어든다.
 *  - 선행 조건: required[j] = j 전에 켜져 있어야 하는 패널들(비트)
 *    (required[j] & mask) == required[j] 이면 j를 켤 수 있다.
 *
 * 참고: mask를 1, 2, 3, ... 순서로 도는 이유
 *  - 다음 상태의 mask는 항상 지금 mask보다 크다(비트를 하나 더 켜니까).
 *  - 그래서 mask 오름차순은 상태 그래프의 "위상정렬 순서"가 된다.
 *    → 어떤 상태를 볼 때 그 상태로 오는 모든 경우가 이미 계산되어 있다.
 *
 * 시간: BFS (k+1)번 O(k·n·m) + DP O(2^k · k²)
 */

const int INF = 1000000000;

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
            if (grid[nextRow][nextCol] == '#') continue;          // 벽
            if (distance[nextRow][nextCol] != INF) continue;     // 이미 방문

            distance[nextRow][nextCol] = distance[row][col] + 1;
            q.push({nextRow, nextCol});
        }
    }
    return distance;
}

int solution(int h, vector<string> grid, vector<vector<int>> panels, vector<vector<int>> seqs) {
    int rows = grid.size();
    int cols = grid[0].size();
    int panelCount = panels.size();

    // 엘리베이터 위치
    int elevatorRow = 0, elevatorCol = 0;
    for (int r = 0; r < rows; r++)
        for (int c = 0; c < cols; c++)
            if (grid[r][c] == '@') { elevatorRow = r; elevatorCol = c; }

    // 패널 위치 (행, 열은 0부터)
    vector<int> panelFloor(panelCount), panelRow(panelCount), panelCol(panelCount);
    for (int i = 0; i < panelCount; i++) {
        panelFloor[i] = panels[i][0];
        panelRow[i]   = panels[i][1] - 1;
        panelCol[i]   = panels[i][2] - 1;
    }

    // BFS: 엘리베이터에서 1번 + 패널마다 1번
    vector<vector<int>> distFromElevator = bfs(grid, elevatorRow, elevatorCol);
    vector<vector<vector<int>>> distFromPanel(panelCount);
    for (int i = 0; i < panelCount; i++)
        distFromPanel[i] = bfs(grid, panelRow[i], panelCol[i]);

    // 패널 from → to 이동 시간표
    vector<vector<int>> travelTime(panelCount, vector<int>(panelCount, INF));
    for (int from = 0; from < panelCount; from++) {
        for (int to = 0; to < panelCount; to++) {
            if (panelFloor[from] == panelFloor[to]) {
                travelTime[from][to] = distFromPanel[from][panelRow[to]][panelCol[to]];
            } else {
                int toElevator   = distFromElevator[panelRow[from]][panelCol[from]];
                int fromElevator = distFromElevator[panelRow[to]][panelCol[to]];
                int floorGap     = abs(panelFloor[from] - panelFloor[to]);
                if (toElevator < INF && fromElevator < INF)
                    travelTime[from][to] = toElevator + floorGap + fromElevator;
            }
        }
    }

    // 선행 조건 비트
    vector<int> required(panelCount, 0);
    for (auto& seq : seqs)
        required[seq[1] - 1] |= (1 << (seq[0] - 1));

    int allOn = (1 << panelCount) - 1;
    vector<vector<int>> minTime(1 << panelCount, vector<int>(panelCount, INF));

    // 시작: 1번 패널 자리에 서 있고 아직 아무것도 안 켬
    //       → 선행 조건이 없는 패널을 첫 번째로 켤 수 있다
    for (int first = 0; first < panelCount; first++)
        if (required[first] == 0 && travelTime[0][first] < INF)
            minTime[1 << first][first] = travelTime[0][first];

    for (int onMask = 1; onMask <= allOn; onMask++) {
        for (int lastPanel = 0; lastPanel < panelCount; lastPanel++) {
            int timeSoFar = minTime[onMask][lastPanel];
            if (timeSoFar >= INF) continue;

            for (int nextPanel = 0; nextPanel < panelCount; nextPanel++) {
                if (onMask & (1 << nextPanel)) continue;                              // 이미 켬
                if ((required[nextPanel] & onMask) != required[nextPanel]) continue;  // 선행 조건 미충족
                if (travelTime[lastPanel][nextPanel] >= INF) continue;                // 갈 수 없음

                int nextMask = onMask | (1 << nextPanel);
                minTime[nextMask][nextPanel] = min(minTime[nextMask][nextPanel],
                                                   timeSoFar + travelTime[lastPanel][nextPanel]);
            }
        }
    }

    // 전부 켠 상태 중 최솟값
    int answer = INF;
    for (int lastPanel = 0; lastPanel < panelCount; lastPanel++)
        answer = min(answer, minTime[allOn][lastPanel]);
    return answer;
}
