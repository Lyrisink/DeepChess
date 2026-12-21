#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int INF = 1e9;
int leavesVisited = 0;

// depth: current depth (starts at 0, leaves are at maxDepth)
// idx:   index of current node at this level (left child = idx*2, right child = idx*2 + 1)
// isMax: true if Max's turn, false if Min's turn
int alphabeta(int depth, int idx, int alpha, int beta, bool isMax,
              int maxDepth, const vector<int>& leaves) {
    
    // TODO 1: Base case
    // If depth == maxDepth, increment leavesVisited and return leaves[idx].

    if(depth==maxDepth){
        leavesVisited++;
        return leaves[idx];
    }

    // TODO 2: Max player's turn
    // Loop over the 2 children (i = 0, 1 -> child index is idx * 2 + i)
    // Recursively call alphabeta, update best and alpha, and break if alpha >= beta.

    if(isMax){
        int best = -INF;
        for(int i=0; i<2; i++){
            int val = alphabeta(depth + 1, 2*idx + i, alpha, beta, !isMax, maxDepth, leaves);
            best = max(val, best);
            alpha = max(best, alpha);

            if(alpha>=beta) break;
        }
        return best;
    }

    // TODO 3: Min player's turn
    // Same loop over the 2 children
    // Recursively call alphabeta, update best and beta, and break if alpha >= beta.

    else {
        int best = INF;
        for(int i=0; i<2; i++){
            int val = alphabeta(depth + 1, 2*idx + i, alpha, beta, !isMax, maxDepth, leaves);
            best = min(val, best);
            beta = min(best, beta);

            if (alpha>=beta) break;
        }
        return best;
    }

}

void runTest(string name, const vector<int>& leaves, int expectedVal, int expectedVisited) {
    leavesVisited = 0;
    int val = alphabeta(0, 0, -INF, INF, true, 3, leaves);
    cout << name << " -> Value: " << val << " (expected " << expectedVal << ")"
         << " | Leaves visited: " << leavesVisited << "/8 (expected " << expectedVisited << ")\n";
}

int main() {
    // Test 1: Exact tree from Lecture 20 (gt2.pdf)
    runTest("Test 1", {3, 5, 6, 9, 1, 2, 0, -1}, 5, 5);

    // Test 2: Pruning happens on BOTH left and right halves of the tree
    runTest("Test 2", {4, 2, 5, 1, 8, 9, 10, 6}, 9, 6);

    return 0;
}