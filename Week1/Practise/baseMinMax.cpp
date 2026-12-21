int alphabeta(int depth, int idx, int alpha, int beta, bool isMax,
              int maxDepth, const vector<int>& leaves) {

    // 1. Base case: if we reached the leaves row
    if (depth == maxDepth) {
        leavesVisited++;
        return leaves[idx];
    }

    // 2. Max player's turn
    if (isMax) {
        int best = -1e9;
        for (int i = 0; i < 2; i++) {
            int val = alphabeta(depth++, 2*idx+i, alpha, beta, !isMax, maxDepth, leaves);
            best = max(best, val);
        }
        return best;
    } 
    // 3. Min player's turn
    else {
        int best = 1e9;
        for (int i = 0; i < 2; i++) {
            int val = alphabeta(depth++, 2*idx+i, alpha, beta, !isMax, maxDepth, leaves);
            best = min(best, val);
        }
        return best;
    }
}