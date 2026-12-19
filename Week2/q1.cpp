// CS 240 : Lab 11 (C++ version) - Q1: Backward Induction for Tic-Tac-Toe
// Compile: g++ -std=c++17 -O2 -o q1 q1.cpp
#include <array>
#include <fstream>
#include <iostream>
#include <map>
#include <string>
#include <vector>
#include <ctime>
#include <cstdio>

using namespace std;

static void log_info(const string &msg) {
    time_t t = time(nullptr);
    char buf[32];
    strftime(buf, sizeof(buf), "%d-%b-%y %H:%M:%S", localtime(&t));
    cerr << "INFO - " << buf << " - " << msg << endl;
}

// Mapping from history key (e.g. "0425") -> (action "0".."8" -> probability)
using Strategy = map<string, map<string, double>>;

// Global variables in which you need to store player strategies (these are used for evaluation)
Strategy strategy_dict_x;
Strategy strategy_dict_o;

class History {
public:
    /*
     * history : sequence of actions played since the beginning of the game, e.g. {0, 4, 2, 5}.
     *   Each action is an integer 0-8 representing the square to play in:
     *        0 | 1 | 2
     *        3 | 4 | 5
     *        6 | 7 | 8
     * board   : '0' = empty, otherwise 'x' or 'o'. e.g. {'x','0','x','0','o','o','0','0','0'}
     * player  : 'x' or 'o' (whose turn it is), or '\0' if the game is over by move count (9 moves).
     */
    vector<int> history;
    array<char, 9> board;
    char player;

    History() : history(), player('x') {
        board.fill('0');
    }

    explicit History(const vector<int> &h) : history(h) {
        board = get_board();
        player = current_player();
    }

    // Player function: 'x' or 'o' (or '\0' if 9 moves have been played)
    char current_player() const {
        int n = (int)history.size();
        if (n < 9) return (n % 2 == 0) ? 'x' : 'o';
        return '\0';
    }

    // Play out self.history and return the corresponding board
    array<char, 9> get_board() const {
        array<char, 9> b;
        b.fill('0');
        for (size_t i = 0; i < history.size(); i++)
            b[history[i]] = (i % 2 == 0) ? 'x' : 'o';
        return b;
    }

    // Key used in the strategy dictionaries, e.g. {0,4,2,5} -> "0425"
    string key() const {
        string s;
        for (int a : history) s += to_string(a);
        return s;
    }

    // ---- Helper functions: feel free to implement/modify these in any way you need ----
    bool is_win() const {
        // TODO (optional): is the current board a win for either player?
        return false;
    }

    bool is_draw() const {
        // TODO (optional): is the current board a draw?
        return false;
    }

    vector<int> get_valid_actions() const {
        // TODO (optional): return the empty squares of the board
        return {};
    }

    bool is_terminal_history() const {
        // TODO (optional): is this a terminal history?
        return false;
    }

    double get_utility_given_terminal_history() const {
        // TODO (optional): utility for player x at a terminal history
        return 0;
    }

    History update_history(int action) const {
        // TODO (optional): return a new History with `action` appended
        (void)action;
        History h(*this);
        return h;
    }
};

/*
 * param  history_obj : History object
 * return best achievable utility (double) for the current history_obj
 */
double backward_induction(History &history_obj) {
    // TODO implement
    // (1) Implement backward induction for tic-tac-toe.
    // (2) Update the global variables strategy_dict_x or strategy_dict_o, which map histories to a
    //     probability distribution over actions.
    // (2a) Keys are the string representation of the history, e.g. history {0, 4, 2, 5} -> "0425".
    //      Each value is a map with keys "0".."8" (strings) and values doubles (probability of
    //      choosing that action).
    //      Example: strategy_dict_x["0452"] = {{"0",0},{"1",0},{"2",0},{"3",0},{"4",0},{"5",0},
    //                                         {"6",1},{"7",0},{"8",0}};
    // (2b) Tic-tac-toe is a PIEFG, so an optimal deterministic strategy (SPE) exists:
    //      put probability 1 on one of the best actions and 0 on the rest.
    (void)history_obj;
    return -2;
    // TODO implement
}

void write_strategy(const Strategy &s, const string &path) {
    ofstream f(path);
    f << "{";
    bool first_h = true;
    for (const auto &h : s) {
        if (!first_h) f << ", ";
        first_h = false;
        f << "\"" << h.first << "\": {";
        bool first_a = true;
        for (const auto &a : h.second) {
            if (!first_a) f << ", ";
            first_a = false;
            f << "\"" << a.first << "\": " << a.second;
        }
        f << "}";
    }
    f << "}";
}

pair<Strategy, Strategy> solve_tictactoe() {
    History root;
    backward_induction(root);
    write_strategy(strategy_dict_x, "./policy_x.json");
    write_strategy(strategy_dict_o, "./policy_o.json");
    return {strategy_dict_x, strategy_dict_o};
}

int main() {
    log_info("Start");
    solve_tictactoe();
    log_info("End");
    return 0;
}
