#include <bits/stdc++.h>
using namespace std;

/*
 * [풀이 1] BFS로만 쭉 풀기 (상태 공간 BFS)
 *
 * 아이디어
 *  - "지금 몇 층, 어느 칸에 서 있고, 어떤 패널들을 켰는가"를 하나의 상태로 본다.
 *      상태 = (층, 행, 열, mask)
 *  - 한 번 움직이면 항상 1초 걸린다.
 *      · 같은 층에서 상하좌우 한 칸 이동 (벽 '#' 제외)
 *      · 엘리베이터 칸 '@'에서 한 층 위/아래로 이동
 *    그래서 모든 간선 비용이 1이고, 그냥 BFS로 최단 시간을 구할 수 있다.
 *  - 패널 칸에 도착했고 선행 패널이 다 켜져 있으면 그 자리에서 바로 켠다(0초).
 *    켤 수 있는데 안 켜고 지나가는 게 이득인 경우는 없다.
 *    (켠 패널이 많을수록 나중에 켤 수 있는 패널도 많아지기 때문)
 *  - 처음으로 mask == 전부 켬 이 되는 순간의 거리가 답이다.
 *
 * 장점: 거리표나 DP 없이 BFS 하나로 끝나서 가장 직관적이다.
 * 단점: 상태 수가 h × n × m × 2^k 라서, 판이 크거나 패널이 많으면
 *       메모리/시간이 크게 늘어난다. (정답 확인용 풀이로 좋다)
 */

const int INF = 1000000000;

int solution(int h, vector<string> grid, vector<vector<int>> panels, vector<vector<int>> seqs) {
    int rows = grid.size();
    int cols = grid[0].size();
    int panelCount = panels.size();
    int allOn = (1 << panelCount) - 1;

    // 칸 번호: 층(1~h), 행, 열을 숫자 하나로
    auto cellId = [&](int f, int row, int col) {
        return (f * rows + row) * cols + col;
    };
    int cellCount = (h + 1) * rows * cols;

    // 그 칸에 있는 패널 번호 (없으면 -1)
    vector<int> panelAt(cellCount, -1);
    for (int i = 0; i < panelCount; i++)
        panelAt[cellId(panels[i][0], panels[i][1] - 1, panels[i][2] - 1)] = i;

    // required[j] = j를 켜기 전에 켜져 있어야 하는 패널들 (비트)
    vector<int> required(panelCount, 0);
    for (auto& seq : seqs)
        required[seq[1] - 1] |= (1 << (seq[0] - 1));

    // 지금 칸에 켤 수 있는 패널이 있으면 켠다
    auto tryTurnOn = [&](int cell, int mask) {
        int p = panelAt[cell];
        if (p != -1 && !(mask & (1 << p)) && (required[p] & mask) == required[p])
            mask |= (1 << p);
        return mask;
    };

    // 방문 체크: (칸, mask) 쌍
    vector<bool> visited((long long)cellCount << panelCount, false);
    auto stateId = [&](int cell, int mask) {
        return ((long long)cell << panelCount) | mask;
    };

    // 시작: 1번 패널 자리
    int startFloor = panels[0][0], startRow = panels[0][1] - 1, startCol = panels[0][2] - 1;
    int startCell = cellId(startFloor, startRow, startCol);
    int startMask = tryTurnOn(startCell, 0);
    if (startMask == allOn) return 0;

    // 큐에 (층, 행, 열, mask)를 넣는다
    queue<array<int, 4>> q;
    visited[stateId(startCell, startMask)] = true;
    q.push({{startFloor, startRow, startCol, startMask}});

    int moveRow[4] = {-1, 1, 0, 0};
    int moveCol[4] = {0, 0, -1, 1};

    int time = 0;
    while (!q.empty()) {
        time++;
        int levelSize = q.size();          // 같은 시간대(같은 거리)인 상태들만 한 번에 처리
        while (levelSize--) {
            int curFloor = q.front()[0];
            int row      = q.front()[1];
            int col      = q.front()[2];
            int mask     = q.front()[3];
            q.pop();

            // 이번 상태에서 갈 수 있는 다음 위치들 모으기 {층, 행, 열}
            vector<array<int, 3>> nextPositions;
            for (int dir = 0; dir < 4; dir++) {
                int nextRow = row + moveRow[dir];
                int nextCol = col + moveCol[dir];
                if (nextRow < 0 || nextRow >= rows || nextCol < 0 || nextCol >= cols) continue;
                if (grid[nextRow][nextCol] == '#') continue;
                nextPositions.push_back({{curFloor, nextRow, nextCol}});
            }
            if (grid[row][col] == '@') {                            // 엘리베이터
                if (curFloor > 1) nextPositions.push_back({{curFloor - 1, row, col}});
                if (curFloor < h) nextPositions.push_back({{curFloor + 1, row, col}});
            }

            for (auto& pos : nextPositions) {
                int nextFloor = pos[0], nextRow = pos[1], nextCol = pos[2];
                int nextCell = cellId(nextFloor, nextRow, nextCol);
                int nextMask = tryTurnOn(nextCell, mask);
                if (nextMask == allOn) return time;                 // 처음 다 켠 순간 = 최단 시간

                long long id = stateId(nextCell, nextMask);
                if (visited[id]) continue;
                visited[id] = true;
                q.push({{nextFloor, nextRow, nextCol, nextMask}});
            }
        }
    }
    return INF;   // 전부 켜는 게 불가능한 경우
}
