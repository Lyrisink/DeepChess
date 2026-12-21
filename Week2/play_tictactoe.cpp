// CS 240 : Lab 11 (C++ version) - play Tic-Tac-Toe in the terminal against your computed policy.
// Compile: g++ -std=c++17 -O2 -o play_tictactoe play_tictactoe.cpp
// Usage:   ./play_tictactoe --BotPlayer x --BotStrategyFile policy_x.json
//          ./play_tictactoe --BotPlayer o --BotStrategyFile policy_o.json
// Do not modify this file for submission; it is only a testing aid.
#include <array>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <map>
#include <random>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

using Policy = map<string, map<string, double>>;

// Minimal parser for the policy format: {"hist": {"0": p, ..., "8": p}, ...}
static Policy load_policy(const string &path) {
    ifstream f(path);
    if (!f) { cerr << "Error: cannot open " << path << endl; exit(1); }
    stringstream ss; ss << f.rdbuf();
    string s = ss.str();
    Policy p;
    size_t i = 0;
    auto read_str = [&]() {
        size_t a = s.find('"', i);
        size_t b = s.find('"', a + 1);
        string r = s.substr(a + 1, b - a - 1);
        i = b + 1;
        return r;
    };
    i = s.find('{');
    i++;
    while (true) {
        size_t q = s.find('"', i);
        size_t close = s.find('}', i);
        if (q == string::npos || (close != string::npos && close < q && s.find('{', i) == string::npos)) break;
        string hist = read_str();
        i = s.find('{', i) + 1;
        while (true) {
            size_t nq = s.find('"', i), cb = s.find('}', i);
            if (cb < nq) { i = cb + 1; break; }
            string act = read_str();
            i = s.find(':', i) + 1;
            char *endp;
            double v = strtod(s.c_str() + i, &endp);
            i = endp - s.c_str();
            p[hist][act] = v;
        }
    }
    return p;
}

static const int LINES[8][3] = {{0,1,2},{3,4,5},{6,7,8},{0,3,6},{1,4,7},{2,5,8},{0,4,8},{2,4,6}};

static char winner(const array<char, 9> &b) {
    for (auto &l : LINES)
        if (b[l[0]] != '0' && b[l[0]] == b[l[1]] && b[l[1]] == b[l[2]]) return b[l[0]];
    return '0';
}

static void show(const array<char, 9> &b) {
    cout << "\n";
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            char ch = b[3 * r + c];
            cout << " " << (ch == '0' ? char('0' + 3 * r + c) : ch) << " ";
            if (c < 2) cout << "|";
        }
        cout << "\n";
        if (r < 2) cout << "---+---+---\n";
    }
    cout << "\n";
}

int main(int argc, char **argv) {
    string bot, file;
    for (int i = 1; i + 1 < argc; i += 2) {
        string k = argv[i];
        if (k == "--BotPlayer") bot = argv[i + 1];
        else if (k == "--BotStrategyFile") file = argv[i + 1];
    }
    if ((bot != "x" && bot != "o") || file.empty()) {
        cerr << "Usage: " << argv[0] << " --BotPlayer x|o --BotStrategyFile file.json" << endl;
        return 1;
    }
    Policy policy = load_policy(file);
    mt19937 rng(random_device{}());
    uniform_real_distribution<double> uni(0.0, 1.0);

    while (true) {
        array<char, 9> board; board.fill('0');
        string hist;
        int moves = 0;
        char turn = 'x';
        char human = (bot == "x") ? 'o' : 'x';
        char w = '0';
        while (w == '0' && moves < 9) {
            show(board);
            int a = -1;
            if (turn == bot[0]) {
                auto it = policy.find(hist);
                if (it == policy.end()) {
                    cout << "Error: Your policy does not contain history '" << hist << "'" << endl;
                    return 1;
                }
                double r = uni(rng), sum = 0;
                for (auto &kv : it->second) {
                    sum += kv.second;
                    if (r <= sum) { a = stoi(kv.first); break; }
                }
                if (a < 0 || board[a] != '0') {
                    cout << "Error: policy chose an invalid action at history '" << hist << "'" << endl;
                    return 1;
                }
                cout << "Bot (" << bot << ") plays " << a << "\n";
            } else {
                while (true) {
                    cout << "Your move (" << human << "), enter 0-8: ";
                    if (!(cin >> a)) return 0;
                    if (a >= 0 && a <= 8 && board[a] == '0') break;
                    cout << "Invalid move.\n";
                }
            }
            board[a] = turn;
            hist += to_string(a);
            moves++;
            w = winner(board);
            turn = (turn == 'x') ? 'o' : 'x';
        }
        show(board);
        if (w == '0') cout << "Draw!\n";
        else cout << (w == bot[0] ? "Bot" : "You") << " (" << w << ") win" << (w == bot[0] ? "s" : "") << "!\n";
        cout << "Play again? y/n: ";
        char c;
        if (!(cin >> c) || c != 'y') break;
    }
    return 0;
}
