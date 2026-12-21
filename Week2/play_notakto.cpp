// CS 240 : Lab 11 (C++ version) - play Notakto in the terminal against YOUR q2.cpp.
// This file #includes q2.cpp (keep both in the same folder) and the bot picks its moves using
// your alpha_beta_pruning / maxmin values. If your implementation is wrong, the bot will blunder.
//
// Compile: g++ -std=c++17 -O2 -o play_notakto play_notakto.cpp
// Usage:   ./play_notakto --BotPlayer 1|2 [--Solver alpha_beta|maxmin|builtin]
//   --Solver alpha_beta (default): bot uses your alpha_beta_pruning
//   --Solver maxmin              : bot uses your maxmin
//   --Solver builtin             : bot uses a built-in reference solver (not your code), to cross-check
// Only 2 boards are supported. Do not submit this file.
//
// Rules: both players place 'x'. A board with three in a row is dead. The player who cannot move
// (only dead boards left) wins, i.e. completing the last three in a row loses.
// Values are from player 1's view: +1 player 1 wins, -1 player 2 wins.

#define main q2_main      // avoid clashing with q2.cpp's own main()
#include "q2.cpp"
#undef main

#include <cstdlib>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

namespace play {  // own namespace so helper names never clash with anything in q2.cpp

using std::string; using std::vector; using std::cout; using std::cerr; using std::cin;
using Board = std::array<char, 9>;
using Boards = vector<Board>;

const int N = 2;

bool dead(const Board &b) { return History::is_board_win(b); }

vector<int> actions(const Boards &bs) {
    static const int order[9] = {4, 0, 2, 6, 8, 1, 3, 5, 7};
    vector<int> r;
    for (int o : order)
        for (size_t i = 0; i < bs.size(); i++)
            if (!dead(bs[i]) && bs[i][o] == '0') r.push_back(9 * (int)i + o);
    return r;
}

// ---------- built-in reference solver (not your code) ----------
std::unordered_map<string, int> memo;
string key(const Boards &bs) {
    string s;
    for (auto &b : bs) s.append(b.begin(), b.end());
    return s;
}
int ref_value(Boards &bs, int mover) {
    string k = key(bs);
    auto it = memo.find(k);
    if (it != memo.end()) return it->second;
    auto A = actions(bs);
    int best;
    if (A.empty()) best = (mover == 1) ? 1 : -1;
    else {
        best = (mover == 1) ? -2 : 2;
        for (int a : A) {
            bs[a / 9][a % 9] = 'x';
            int v = ref_value(bs, 3 - mover);
            bs[a / 9][a % 9] = '0';
            if (mover == 1) { if (v > best) best = v; }
            else            { if (v < best) best = v; }
        }
    }
    return memo[k] = best;
}

// ---------- value of the position after `hist`, from player 1's view, by chosen solver ----------
string solver = "alpha_beta";

double child_value(const vector<int> &hist, Boards &bs, int child_mover) {
    if (solver == "builtin") return ref_value(bs, child_mover);
    History h(N, hist);
    bool max_flag = (child_mover == 1);
    if (solver == "maxmin") return maxmin(h, max_flag);
    visited_histories_list.clear();               // keep memory small between calls
    double v = alpha_beta_pruning(h, -INF, INF, max_flag);
    visited_histories_list.clear();
    return v;
}

int bot_move(const vector<int> &hist, Boards &bs, int mover) {
    double want = (mover == 1) ? 1 : -1;
    int fallback = -1;
    for (int a : actions(bs)) {
        if (fallback < 0) fallback = a;
        bs[a / 9][a % 9] = 'x';
        vector<int> nh = hist; nh.push_back(a);
        double v = child_value(nh, bs, 3 - mover);
        bs[a / 9][a % 9] = '0';
        if (v != 1 && v != -1) {
            cout << "Error: your " << solver << " returned " << v
                 << " (expected +1 or -1). Is it implemented?" << std::endl;
            exit(1);
        }
        if (v == want) return a;
    }
    return fallback;  // lost position (per your values): any move
}

void show(const Boards &bs) {
    cout << "\n";
    for (int i = 0; i < N; i++) cout << "  Board " << i + 1 << (dead(bs[i]) ? " (dead)" : "       ") << "      ";
    cout << "\n";
    for (int r = 0; r < 3; r++) {
        for (int i = 0; i < N; i++) {
            cout << "  ";
            for (int c = 0; c < 3; c++) {
                int idx = 9 * i + 3 * r + c;
                string cell = (bs[i][3 * r + c] == 'x') ? "x" : std::to_string(idx);
                cout << (cell.size() == 1 ? " " + cell + " " : cell + " ") << (c < 2 ? "|" : "");
            }
            cout << "     ";
        }
        cout << "\n";
        if (r < 2) { for (int i = 0; i < N; i++) cout << "  ---+---+---     "; cout << "\n"; }
    }
    cout << "\n";
}

int run(int argc, char **argv) {
    int bot = 0;
    for (int i = 1; i + 1 < argc; i += 2) {
        string k = argv[i];
        if (k == "--BotPlayer") bot = atoi(argv[i + 1]);
        else if (k == "--Solver") solver = argv[i + 1];
    }
    if ((bot != 1 && bot != 2) || (solver != "alpha_beta" && solver != "maxmin" && solver != "builtin")) {
        cerr << "Usage: " << argv[0] << " --BotPlayer 1|2 [--Solver alpha_beta|maxmin|builtin]" << std::endl;
        return 1;
    }
    int human = 3 - bot;
    while (true) {
        Boards bs(N);
        for (auto &b : bs) b.fill('0');
        vector<int> hist;
        int mover = 1;
        while (true) {
            show(bs);
            if (actions(bs).empty()) {
                cout << "Player " << mover << " cannot move and wins! (" << (mover == bot ? "Bot" : "You") << ")\n";
                break;
            }
            int a = -1;
            if (mover == bot) {
                a = bot_move(hist, bs, mover);
                cout << "Bot (player " << bot << ") plays " << a << "\n";
            } else {
                while (true) {
                    cout << "Your move (player " << human << "), enter 0-" << 9 * N - 1 << ": ";
                    if (!(cin >> a)) return 0;
                    if (a >= 0 && a < 9 * N && !dead(bs[a / 9]) && bs[a / 9][a % 9] == '0') break;
                    cout << "Invalid move.\n";
                }
            }
            bs[a / 9][a % 9] = 'x';
            hist.push_back(a);
            mover = 3 - mover;
        }
        cout << "Play again? y/n: ";
        char c;
        if (!(cin >> c) || c != 'y') break;
    }
    return 0;
}

}  // namespace play

int main(int argc, char **argv) { return play::run(argc, argv); }
