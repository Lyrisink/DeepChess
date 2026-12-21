#include <vector>
#include <algorithm>
#include <climits>
using namespace std;

const int INF = 1e9;

// i = current index in array, diff = (P1_score - P2_score) so far
int alphabeta(int i, int diff, int alpha, int beta, bool isMax, const vector<int>& a) {
    int n = a.size();
    if (i == n) return diff; // Base case: array empty, return final score difference

    if (isMax) {
        int best = -INF;
        // Move 1: Player 1 takes 1 number, Move 2: takes 2 numbers (if available)
        for (int take = 1; take <= 2 && i + take <= n; take++) {
            int gain = (take == 1) ? a[i] : (a[i] + a[i + 1]);
            int val = alphabeta(i + take, diff + gain, alpha, beta, false, a);
            
            best = max(best, val);
            alpha = max(alpha, best);     // <-- 1. Max raises the guaranteed floor
            if (alpha >= beta) break;     // <-- 2. Beta cutoff: Min above won't allow this
        }
        return best;
    } else {
        int best = INF;
        // Move 1: Player 2 takes 1 number, Move 2: takes 2 numbers (if available)
        for (int take = 1; take <= 2 && i + take <= n; take++) {
            int gain = (take == 1) ? a[i] : (a[i] + a[i + 1]);
            int val = alphabeta(i + take, diff - gain, alpha, beta, true, a);
            
            best = min(best, val);
            beta = min(beta, best);       // <-- 3. Min lowers the guaranteed ceiling
            if (alpha >= beta) break;     // <-- 4. Alpha cutoff: Max above won't pick this
        }
        return best;
    }
}