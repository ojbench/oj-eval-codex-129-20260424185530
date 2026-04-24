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
    string token;
    string name, t;
    string v1, v2, res;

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

    for (int i = 0; i < n; ++i) {
        if (!(cin >> cmd)) return 0;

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
            string type, var, valTok;
            cin >> type >> var >> valTok;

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
            string r, a, b;
            cin >> r >> a >> b;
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
            string var, valTok;
            cin >> var >> valTok;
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
            string var;
            cin >> var;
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

