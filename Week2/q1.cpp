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
        const int WIN_LINES[8][3] = {
        {0,1,2}, {3,4,5}, {6,7,8},  // rows
        {0,3,6}, {1,4,7}, {2,5,8},  // cols
        {0,4,8}, {2,4,6}            // diagonals
        };

        for(int i=0; i<8; i++){
            int a = WIN_LINES[i][0];
            int b = WIN_LINES[i][1];
            int c = WIN_LINES[i][2];

            if(board[a] != '0' && board[a]==board[b] && board[b]==board[c]) return true;
        }
        return false;
    }

    bool is_draw() const {
        // TODO (optional): is the current board a draw?
        for(int i=0; i<9; i++){
            if (board[i] == '0') return false;
        }

        if(is_win()) return false;
        else return true;
    }

    vector<int> get_valid_actions() const {
        // TODO (optional): return the empty squares of the board

        vector<int> a;

        for(int i=0; i<9; i++){
            if (board[i]=='0') a.push_back(i);
        }
        return a;
    }

    bool is_terminal_history() const {
        // TODO (optional): is this a terminal history?
        return is_win() || is_draw();
    }

    double get_utility_given_terminal_history() const {
        // TODO (optional): utility for player x at a terminal history
        if (is_draw()) return 0;
        else if (history.size() % 2 == 0) return -1;
        else return 1;
    }

    History update_history(int action) const {
        // TODO (optional): return a new History with `action` appended
        
        History h(*this);

        h.history.push_back(action);
        h.board[action] = player;
        h.player = h.current_player();
        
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
    
    int action = -1;
    int value = 0;

    if(history_obj.is_terminal_history()) return history_obj.get_utility_given_terminal_history();

    if(history_obj.current_player() == 'x'){

    int best_val = -10;
    int best_act = -1;

    for(int x : history_obj.get_valid_actions()){
        History h = history_obj.update_history(x);
        int val = backward_induction(h);
        if (val > best_val) { best_val = val; best_act = x; }
        if(best_val==val) best_act = x;
        }
        action = best_act;
        value = best_val;
    }

    if(history_obj.current_player() == 'o'){

    int best_val = 10;
    int best_act = -1;

    for(int x : history_obj.get_valid_actions()){
        History h = history_obj.update_history(x);
        int val = backward_induction(h);
        if (val < best_val) { best_val = val; best_act = x; }
        if(best_val==val) best_act = x;
        }
        action = best_act;
        value = best_val;   
    }

    map<string, double> probs;

    for(int i=0; i<9; i++){
        probs[to_string(i)] = (i == action) ? 1.00 : 0.00;
    }

    if(history_obj.current_player() == 'o') strategy_dict_o[history_obj.key()] = probs;
    else strategy_dict_x[history_obj.key()] = probs;


    return value;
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
