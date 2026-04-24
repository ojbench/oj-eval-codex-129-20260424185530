#include <bits/stdc++.h>
using namespace std;

struct Value {
    // 0 -> int, 1 -> string
    int type; 
    long long iv; 
    string sv;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;
    string line;
    getline(cin, line); // consume end of line after n

    // scopes: stack of unordered_map<string, Value>
    vector<unordered_map<string, Value>> scopes;
    scopes.reserve(128);
    scopes.push_back({}); // global scope

    auto findVar = [&](const string &name) -> const Value* {
        for (int i = (int)scopes.size() - 1; i >= 0; --i) {
            auto it = scopes[i].find(name);
            if (it != scopes[i].end()) return &it->second;
        }
        return nullptr;
    };

    auto findVarMutable = [&](const string &name) -> Value* {
        for (int i = (int)scopes.size() - 1; i >= 0; --i) {
            auto it = scopes[i].find(name);
            if (it != scopes[i].end()) return &it->second;
        }
        return nullptr;
    };

    string cmd;

    auto invalid = [&]() {
        cout << "Invalid operation\n";
    };

    auto parseInt = [&](const string &s, long long &out) -> bool {
        // s is guaranteed to be an integer token when expected; still parse robustly
        // Allow optional leading '-'.
        if (s.empty()) return false;
        int i = 0;
        bool neg = false;
        if (s[0] == '-') { neg = true; i = 1; if (i == (int)s.size()) return false; }
        long long val = 0;
        for (; i < (int)s.size(); ++i) {
            if (s[i] < '0' || s[i] > '9') return false;
            val = val * 10 + (s[i] - '0');
        }
        out = neg ? -val : val;
        return true;
    };

    auto parseStringLiteral = [&](const string &s, string &out) -> bool {
        if (s.size() >= 2 && s.front() == '"' && s.back() == '"') {
            out = s.substr(1, s.size() - 2);
            return true;
        }
        return false;
    };

    auto splitTokens = [&](const string &s) {
        vector<string> tok;
        tok.reserve(8);
        int i = 0, L = (int)s.size();
        while (i < L) {
            while (i < L && isspace((unsigned char)s[i])) ++i;
            if (i >= L) break;
            if (s[i] == '"') {
                int j = i + 1;
                while (j < L && s[j] != '"') ++j;
                // take from i to j inclusive if j<L else to end
                if (j < L) {
                    tok.emplace_back(s.substr(i, j - i + 1));
                    i = j + 1;
                } else {
                    tok.emplace_back(s.substr(i));
                    i = L;
                }
            } else {
                int j = i;
                while (j < L && !isspace((unsigned char)s[j])) ++j;
                tok.emplace_back(s.substr(i, j - i));
                i = j;
            }
        }
        return tok;
    };

    for (int i = 0; i < n; ++i) {
        if (!getline(cin, line)) return 0;
        if (line.empty()) { --i; continue; }
        auto toks = splitTokens(line);
        if (toks.empty()) { continue; }
        cmd = toks[0];

        if (cmd == "Indent") {
            scopes.push_back({});
        } else if (cmd == "Dedent") {
            if (scopes.size() <= 1) {
                invalid();
            } else {
                scopes.pop_back();
            }
        } else if (cmd == "Declare") {
            // Declare [type] [variable_name] [value]
            if (toks.size() < 4) { invalid(); continue; }
            string type = toks[1], var = toks[2], valTok = toks[3];

            // variable must not already exist in current scope
            if (scopes.back().count(var)) {
                invalid();
                continue;
            }

            if (type == "int") {
                long long v;
                if (!parseInt(valTok, v)) {
                    invalid();
                    continue;
                }
                scopes.back()[var] = Value{0, v, string()};
            } else if (type == "string") {
                string sv;
                if (!parseStringLiteral(valTok, sv)) {
                    invalid();
                    continue;
                }
                scopes.back()[var] = Value{1, 0, sv};
            } else {
                invalid();
            }
        } else if (cmd == "Add") {
            // Add [result] [value1] [value2]
            if (toks.size() < 4) { invalid(); continue; }
            string r = toks[1], a = toks[2], b = toks[3];
            Value *pr = findVarMutable(r);
            const Value *pa = findVar(a);
            const Value *pb = findVar(b);
            if (!pr || !pa || !pb || pr->type != pa->type || pr->type != pb->type) {
                invalid();
                continue;
            }
            if (pr->type == 0) {
                pr->iv = pa->iv + pb->iv;
            } else {
                pr->sv = pa->sv + pb->sv;
            }
        } else if (cmd == "SelfAdd") {
            // SelfAdd [variable_name] [value]
            if (toks.size() < 3) { invalid(); continue; }
            string var = toks[1], valTok = toks[2];
            Value *pv = findVarMutable(var);
            if (!pv) {
                invalid();
                continue;
            }
            if (pv->type == 0) {
                long long x;
                if (!parseInt(valTok, x)) { invalid(); continue; }
                pv->iv += x;
            } else {
                string sv;
                if (!parseStringLiteral(valTok, sv)) { invalid(); continue; }
                pv->sv += sv;
            }
        } else if (cmd == "Print") {
            if (toks.size() < 2) { invalid(); continue; }
            string var = toks[1];
            const Value *pv = findVar(var);
            if (!pv) {
                invalid();
                continue;
            }
            cout << var << ":";
            if (pv->type == 0) {
                cout << pv->iv << "\n";
            } else {
                cout << pv->sv << "\n";
            }
        } else {
            // Should not happen per problem guarantees
            invalid();
        }
    }

    return 0;
}
