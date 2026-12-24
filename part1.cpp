// Part 1: only the white ball may strike, and every struck ball must be potted
// by that same shot.
//
// A state is (white cell, set of balls left). One shot pots at most one ball,
// so shots = 8 + (shots that pot nothing). We go through the number k of such
// "positioning" shots in increasing order and keep the least distance used to
// reach every state. The first k that clears the table is optimal.
#include <algorithm>
#include <array>
#include <iostream>
#include <vector>
using namespace std;

const int BALLS = 8, FULL = (1 << BALLS) - 1, INF = 1e9;
int N, M, budget;  // budget = 2X, the total distance allowed

bool inside(int r, int c) { return r >= 0 && r < N && c >= 0 && c < M; }
bool pocket(int r, int c) { return (r == 0 || r == N - 1) && (c == 0 || c == M - 1); }

int solve(int white, const array<int, BALLS>& ball) {
    vector<int> id(N * M, -1);
    for (int i = 0; i < BALLS; i++) id[ball[i]] = i;

    // best[mask][cell] = least distance found so far. A list entry is
    // {cell, distance}: it keeps its own distance because best may already hold
    // a smaller one that needs an extra shot.
    using List = vector<pair<int, int>>;
    vector<vector<int>> best(1 << BALLS, vector<int>(N * M, INF));
    vector<List> cur(1 << BALLS), nxt(1 << BALLS);
    best[FULL][white] = 0;
    cur[FULL].push_back({white, 0});

    for (int k = 0;; k++) {
        bool any = false;
        // Potting removes a bit, so decreasing masks are processed in order.
        for (int mask = FULL; mask > 0; mask--) {
            auto& list = cur[mask];
            sort(list.begin(), list.end());  // cheapest entry of a cell first
            int left = __builtin_popcount(mask);

            auto relax = [&](int m, int cell, int cost, vector<List>& to) {
                // Each ball still on the table needs a distance of at least 2.
                if (cost + 2 * __builtin_popcount(m) > budget || cost >= best[m][cell]) return;
                best[m][cell] = cost;
                to[m].push_back({cell, cost});
            };

            int last = -1;
            for (auto [cell, used] : list) {
                if (cell == last) continue;
                last = cell;
                for (int d = 0; d < 9; d++) {
                    int dr = d / 3 - 1, dc = d % 3 - 1;
                    if (!dr && !dc) continue;
                    int r = cell / M, c = cell % M;
                    // Two passes over the line visit everything reachable.
                    for (int dist = 1; dist <= 2 * M && used + dist + 2 * (left - 1) <= budget; dist++) {
                        if (!inside(r + dr, c + dc)) dr = -dr, dc = -dc;
                        r += dr, c += dc;
                        if (pocket(r, c)) break;  // white would be potted
                        int b = id[r * M + c];
                        if (b >= 0 && (mask >> b & 1)) {
                            // The struck ball needs a clear run to a pocket. If it
                            // rests against a cushion it rebounds at once; a later
                            // bounce would only bring it back to the white ball.
                            if (!inside(r + dr, c + dc)) dr = -dr, dc = -dc;
                            int x = r + dr, y = c + dc, run = 1;
                            while (inside(x, y) && !pocket(x, y) &&
                                   !(id[x * M + y] >= 0 && (mask >> id[x * M + y] & 1)))
                                x += dr, y += dc, run++;
                            if (inside(x, y) && pocket(x, y))
                                relax(mask ^ (1 << b), r * M + c, used + dist + run, cur);
                            break;
                        }
                        relax(mask, r * M + c, used + dist, nxt);
                    }
                }
            }
            list.clear();
            any |= !nxt[mask].empty();
        }
        if (!cur[0].empty()) return BALLS + k;
        if (!any) return -1;
        swap(cur, nxt);
    }
}

int main() {
    int T;
    cin >> T;
    while (T--) {
        cin >> N >> M;
        int r, c, X;
        cin >> r >> c;
        int white = r * M + c;
        array<int, BALLS> ball;
        for (int& b : ball) cin >> r >> c, b = r * M + c;
        cin >> X;
        budget = 2 * X;
        cout << solve(white, ball) << "\n";
    }
}
