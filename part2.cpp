// Part 2: balls may strike each other (N, M <= 5).
//
// The numbers on the balls do not matter, so a state is (set of cells holding
// a numbered ball, white cell): at most 21 * (C(20,0) + ... + C(20,8)), about
// 5.5 million. One shot pots at most one ball, so
// shots = 8 + (shots that pot nothing). We go through the number k of such
// shots in increasing order and keep the least distance used to reach every
// state. The first k that clears the table is optimal.
#include <algorithm>
#include <cstdint>
#include <iostream>
#include <vector>
using namespace std;

const int BALLS = 8, WALL = -1, POCKET = -2;
const uint16_t INF = 65535;

int N, M, budget;       // budget = 2X, the total distance allowed
int cells;              // playable (non-pocket) cells, numbered 0..cells-1
int step_[21][8];       // neighbour in a direction, or WALL / POCKET
int dirR[8] = {-1, -1, -1, 0, 0, 1, 1, 1}, dirC[8] = {-1, 0, 1, -1, 1, -1, 0, 1};
vector<uint16_t> best;  // best[occupied * cells + white]

vector<int> buildBoard() {
    vector<int> id(N * M, POCKET);
    cells = 0;
    for (int r = 0; r < N; r++)
        for (int c = 0; c < M; c++)
            if (!((r == 0 || r == N - 1) && (c == 0 || c == M - 1))) id[r * M + c] = cells++;
    for (int r = 0; r < N; r++)
        for (int c = 0; c < M; c++)
            if (id[r * M + c] >= 0)
                for (int d = 0; d < 8; d++) {
                    int x = r + dirR[d], y = c + dirC[d];
                    bool in = x >= 0 && x < N && y >= 0 && y < M;
                    step_[id[r * M + c]][d] = in ? id[x * M + y] : WALL;
                }
    return id;
}

int solve(int white0, int occ0) {
    best.assign((size_t(1) << cells) * cells, INF);
    // Entries, grouped by balls left, are state << 16 | distance. They keep their
    // own distance because best may already hold a smaller one that needs an
    // extra shot.
    using List = vector<uint64_t>;
    vector<List> cur(BALLS + 1), nxt(BALLS + 1);
    best[size_t(occ0) * cells + white0] = 0;
    cur[BALLS].push_back(uint64_t(occ0 * cells + white0) << 16);

    auto relax = [&](int occ, int white, int cost, int left, List& to) {
        // Each ball still on the table needs a distance of at least 2.
        if (cost + 2 * left > budget) return;
        int s = occ * cells + white;
        if (cost >= best[s]) return;
        best[s] = cost;
        to.push_back(uint64_t(s) << 16 | cost);
    };

    // Plays every shot from every entry of cur[left], keeping either only the
    // shots that pot a ball or only those that do not.
    auto expand = [&](int left, bool potting) {
        for (uint64_t entry : cur[left]) {
            const int s = entry >> 16, used = entry & 0xffff;
            const int occStart = s / cells, start = s % cells;
            for (int d0 = 0; d0 < 8; d0++) {
                if (step_[start][d0] == WALL) continue;  // same as the opposite shot
                // `occ` and `white` describe the resting balls; the moving
                // ball is at `pos` (white == -1 while white is moving).
                int occ = occStart, white = -1, pos = start, d = d0;
                for (int cost = used + 1; cost + 2 * (left - 1) <= budget; cost++) {
                    if (step_[pos][d] == WALL) d = 7 - d;
                    pos = step_[pos][d];
                    bool whiteMoves = white == -1;
                    if (pos == POCKET) {
                        if (potting && !whiteMoves) relax(occ, white, cost, left - 1, cur[left - 1]);
                        break;
                    }
                    if (occ >> pos & 1) {  // a numbered ball is struck
                        if (whiteMoves) occ ^= 1 << pos, white = pos;
                        // otherwise one numbered ball replaces another
                    } else if (pos == white) {  // white is struck
                        occ |= 1 << pos, white = -1;
                    } else {
                        if (!potting) {
                            if (whiteMoves) relax(occ, pos, cost, left, nxt[left]);
                            else relax(occ | 1 << pos, white, cost, left, nxt[left]);
                        }
                        // Motion is reversible, so a cycle returns to the start.
                        int facing = step_[pos][d] == WALL ? 7 - d : d;
                        if (whiteMoves && occ == occStart && pos == start && facing == d0) break;
                    }
                }
            }
        }
    };

    for (int k = 0;; k++) {
        // Potting shots do not raise k. If they clear the table we are done and
        // skip the far more numerous positioning shots of this round.
        for (int left = BALLS; left > 0; left--) {
            auto& list = cur[left];
            sort(list.begin(), list.end());  // cheapest entry of a state first
            list.erase(unique(list.begin(), list.end(),
                              [](uint64_t a, uint64_t b) { return a >> 16 == b >> 16; }),
                       list.end());
            expand(left, true);
        }
        if (!cur[0].empty()) return BALLS + k;

        bool any = false;
        for (int left = BALLS; left > 0; left--) {
            expand(left, false);
            cur[left].clear();
            any |= !nxt[left].empty();
        }
        if (!any) return -1;
        swap(cur, nxt);
    }
}

int main() {
    int T;
    cin >> T;
    while (T--) {
        cin >> N >> M;
        vector<int> id = buildBoard();
        int r, c, X, occ = 0;
        cin >> r >> c;
        int white = id[r * M + c];
        for (int i = 0; i < BALLS; i++) cin >> r >> c, occ |= 1 << id[r * M + c];
        cin >> X;
        budget = 2 * X;
        cout << solve(white, occ) << "\n";
    }
}
