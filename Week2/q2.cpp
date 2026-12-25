// CS 240 : Lab 11 (C++ version) - Q2: Alpha-Beta Pruning for Notakto
// Compile: g++ -std=c++17 -O2 -o q2 q2.cpp
#include <array>
#include <cmath>
#include <ctime>
#include <iostream>
#include <limits>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

static void log_info(const string &msg) {
    time_t t = time(nullptr);
    char buf[32];
    strftime(buf, sizeof(buf), "%d-%b-%y %H:%M:%S", localtime(&t));
    cerr << "INFO - " << buf << " - " << msg << endl;
}

const double INF = numeric_limits<double>::infinity();

// Global: visited board positions. Key = History::get_boards_str(), value = maxmin value.
unordered_map<string, double> board_positions_val_dict;
// Global: histories visited during alpha-beta pruning.
vector<vector<int>> visited_histories_list;

class History {
public:
    /*
     * history : sequence of actions, each an integer in 0..(9n-1). With n = 2 boards:
     *     Board 1            Board 2
     *     0 |  1 |  2        9 | 10 | 11
     *     3 |  4 |  5       12 | 13 | 14
     *     6 |  7 |  8       15 | 16 | 17
     * boards  : n boards, each a 9-char array; '0' = empty, 'x' = occupied.
     * active_board_stats : active_board_stats[i] = 1 if board i has no three in a row, else 0.
     * current_player     : 1 or 2 (player 1 moves first and is the maximizer).
     */
    int num_boards;
    vector<int> history;
    vector<array<char, 9>> boards;
    vector<int> active_board_stats;
    int current_player;

    explicit History(int n = 2, const vector<int> &h = {}) : num_boards(n), history(h) {
        boards = get_boards();
        active_board_stats = check_active_boards();
        current_player = get_current_player();
    }

    // Play out self.history and return the boards
    vector<array<char, 9>> get_boards() const {
        vector<array<char, 9>> b(num_boards);
        for (auto &bd : b) bd.fill('0');
        for (int a : history) b[a / 9][a % 9] = 'x';
        return b;
    }

    // 1 for boards that are still alive, 0 for boards with three in a row
    vector<int> check_active_boards() const {
        vector<int> stat;
        for (int i = 0; i < num_boards; i++)
            stat.push_back(is_board_win(boards[i]) ? 0 : 1);
        return stat;
    }

    static bool is_board_win(const array<char, 9> &b) {
        for (int i = 0; i < 3; i++) {
            if (b[3 * i] != '0' && b[3 * i] == b[3 * i + 1] && b[3 * i + 1] == b[3 * i + 2]) return true;
            if (b[i] != '0' && b[i] == b[i + 3] && b[i + 3] == b[i + 6]) return true;
        }
        if (b[0] != '0' && b[0] == b[4] && b[4] == b[8]) return true;
        if (b[2] != '0' && b[2] == b[4] && b[4] == b[6]) return true;
        return false;
    }

    int get_current_player() const {
        return (history.size() % 2 == 0) ? 1 : 2;
    }

    // Key for board_positions_val_dict, e.g. "0000x0000000000000" for n = 2
    string get_boards_str() const {
        string s;
        for (int i = 0; i < num_boards; i++)
            for (char c : boards[i]) s += c;
        return s;
    }

    // ---- Helper functions: feel free to implement/modify these in any way you need ----
    bool is_win() const {
        // TODO (optional)
        for(int x : check_active_boards())
        if (x) return false;
        return true;
    }

vector<int> get_valid_actions() const {
    // TODO (optional)
    static const int ORDER[9] = {4, 0, 2, 6, 8, 1, 3, 5, 7};
    vector<int> vec;
    for (int sq : ORDER) {
        for (int b = 0; b < num_boards; b++) {
            if (active_board_stats[b] == 1 && boards[b][sq] == '0') {
                vec.push_back(b * 9 + sq);
            }
        }
    }
    return vec;
}

    bool is_terminal_history() const {
        // TODO (optional)
        if(is_win()) return true;
        return false;
    }

    double get_value_given_terminal_history() const {
        // TODO (optional): value for player 1 (maximizer) at a terminal history
        if(history.size() % 2 == 0) return 1;
        else return -1;
    }
};

/*
 * Maxmin value of a History using alpha-beta pruning. Use the move ordering
 * (center, corners, then remaining squares) for more pruning.
 * param alpha: -INF initially, beta: INF initially, max_player_flag: true if maximizer plays
 */


double alpha_beta_pruning(History &history_obj, double alpha, double beta, bool max_player_flag) {
    visited_histories_list.push_back(history_obj.history);

    if (history_obj.is_terminal_history())
        return history_obj.get_value_given_terminal_history();

    double best = max_player_flag ? -INF : INF;

    for (int x : history_obj.get_valid_actions()) {
        vector<int> next_h = history_obj.history;
        next_h.push_back(x);
        History child(history_obj.num_boards, next_h);
        double val = alpha_beta_pruning(child, alpha, beta, !max_player_flag);

        if (max_player_flag) {
            best = (val > best) ? val : best;
            alpha = (best > alpha) ? best : alpha;
        } else {
            best = (val < best) ? val : best;
            beta = (best < beta) ? best : beta;
        }

        if (alpha >= beta) break;
    }

    return best;
}


/*
 * Maxmin value of a History using the maxmin rule. Store values of already visited board
 * positions (board_positions_val_dict, keyed by get_boards_str()) to avoid recursing on
 * different histories that reach the same board position.
 */
double maxmin(History &history_obj, bool max_player_flag) {
    if(history_obj.is_terminal_history()) return history_obj.get_value_given_terminal_history();

    string key = history_obj.get_boards_str();
    auto it = board_positions_val_dict.find(key);
    if (it != board_positions_val_dict.end()) return board_positions_val_dict[key];

    double best = max_player_flag ? -INF : INF;

    for (int x : history_obj.get_valid_actions()) {
        vector<int> next_h = history_obj.history;
        next_h.push_back(x);
        History child(history_obj.num_boards, next_h);
        double val = maxmin(child, !max_player_flag);

        if (max_player_flag) {
            best = (val > best) ? val : best;
            } 
        else {
            best = (val < best) ? val : best;
            }
    }
    
    board_positions_val_dict[key] = best;
    return best;
    // TODO implement
}

pair<double, vector<vector<int>>> solve_alpha_beta_pruning(History &history_obj, double alpha, double beta,
                                                           bool max_player_flag) {
    double val = alpha_beta_pruning(history_obj, alpha, beta, max_player_flag);
    return {val, visited_histories_list};
}

int main() {
    log_info("start");
    log_info("alpha beta pruning");
    History h(2, {});
    auto res = solve_alpha_beta_pruning(h, -INF, INF, true);
    log_info("maxmin value " + to_string(res.first));
    log_info("Number of histories visited " + to_string(res.second.size()));
    log_info("maxmin memory");
    History h2(2, {});
    log_info("maxmin value " + to_string(maxmin(h2, true)));
    log_info("end");
    return 0;
}
