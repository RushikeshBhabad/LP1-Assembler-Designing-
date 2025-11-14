#include <bits/stdc++.h>
using namespace std;

struct Symbol { string name; int address = -1; };
struct Literal { string value; int address = -1; };

map<string, pair<string, string>> opcodeTable = {
    {"STOP", {"IS", "00"}}, {"ADD", {"IS", "01"}}, {"SUB", {"IS", "02"}}, {"MULT", {"IS", "03"}},
    {"MOVER", {"IS", "04"}}, {"MOVEM", {"IS", "05"}}, {"COMP", {"IS", "06"}}, {"BC", {"IS", "07"}},
    {"DIV", {"IS", "08"}}, {"READ", {"IS", "09"}}, {"PRINT", {"IS", "10"}}, {"START", {"AD", "01"}},
    {"END", {"AD", "02"}}, {"ORIGIN", {"AD", "03"}}, {"EQU", {"AD", "04"}}, {"LTORG", {"AD", "05"}},
    {"DC", {"DL", "01"}}, {"DS", {"DL", "02"}}
};

map<string, int> registers = { { "AREG,", 1 }, { "BREG,", 2 }, { "CREG,", 3 }, { "DREG,", 4 } };

vector<Symbol> symbolTable;
vector<Literal> literalTable;
vector<int> poolTable = { 1 };
int LC = 0;

int searchSymbol(string sym) {
    for (int i = 0; i < symbolTable.size(); ++i)
        if (symbolTable[i].name == sym)
            return i;
    return -1;
}

int addSymbol(string sym) {
    int idx = searchSymbol(sym);
    if (idx == -1) {
        symbolTable.push_back({sym, -1});
        return symbolTable.size() - 1;
    }
    return idx;
}

int searchLiteral(string lit) {
    for (int i = 0; i < literalTable.size(); ++i)
        if (literalTable[i].value == lit)
            return i;
    return -1;
}

int addLiteral(string lit) {
    int idx = searchLiteral(lit);
    if (idx == -1) {
        literalTable.push_back({lit, -1});
        return literalTable.size() - 1;
    }
    return idx;
}

void assignLiterals() {
    for (int i = poolTable.back() - 1; i < literalTable.size(); ++i) {
        if (literalTable[i].address == -1) {
            literalTable[i].address = LC++;
        }
    }
    poolTable.push_back(literalTable.size() + 1);
}

void writeIC(ofstream& ic, string lc, string opcode, string op1, string op2) {
    ic << setw(4) << lc << "\t" << setw(10) << opcode << "\t" << setw(8) << op1 << "\t" << setw(8) << op2 << "\n";
}

bool isNumber(const string& s) {
    return !s.empty() && all_of(s.begin(), s.end(), ::isdigit);
}

int evaluateExpression(const string& expr) {
    auto signPos = expr.find('+');
    if (signPos == string::npos) signPos = expr.find('-');

    if (signPos != string::npos) {
        string sym = expr.substr(0, signPos);
        string num = expr.substr(signPos + 1);
        char sign = expr[signPos];
        int symAddr = -1;
        int symIdx = searchSymbol(sym);
        if (symIdx != -1) symAddr = symbolTable[symIdx].address;
        else {
            cout << "Undefined symbol in expression: " << sym << "\n";
            return -1;
        }
        return (sign == '+') ? symAddr + stoi(num) : symAddr - stoi(num);
    }
    else {
        if (isNumber(expr)) return stoi(expr);
        int symIdx = searchSymbol(expr);
        if (symIdx != -1) return symbolTable[symIdx].address;
        cout << "Undefined symbol or invalid expression: " << expr << "\n";
        return -1;
    }
}

int main() {
    ifstream input("input2.txt");
    ofstream ic("intermediate.txt");
    ofstream sym("symbol_table.txt");
    ofstream lit("literal_table.txt");
    ofstream pool("pool_table.txt");

    ic  << setw(4) << "LC" << setw(12) << "Opcode" << setw(10) << "Op1" << setw(12) << "Op2" << "\n\n";
    string line;

    while (getline(input, line)) {
        if (line.empty()) continue;

        string label = "", opcode = "", op1 = "", op2 = "";
        stringstream ss(line);
        vector<string> tokens;
        string temp;

        while (ss >> temp) tokens.push_back(temp);

        if (tokens.size() == 4) {
            label = tokens[0];
            opcode = tokens[1];
            op1 = tokens[2];
            op2 = tokens[3];
        }
        else if (tokens.size() == 3) {
            if (opcodeTable.count(tokens[0])) {
                opcode = tokens[0];
                op1 = tokens[1];
                op2 = tokens[2];
            } else {
                label = tokens[0];
                opcode = tokens[1];
                op1 = tokens[2];
            }
        }
        else if (tokens.size() == 2) {
            opcode = tokens[0];
            op1 = tokens[1];
        }
        else if (tokens.size() == 1) {
            opcode = tokens[0];
        }

        if (opcode == "START") {
            LC = op1.empty() ? 0 : stoi(op1);
            writeIC(ic, "-", "(AD,01)", "(C," + to_string(LC) + ")", "-");
            continue;
        }
        if (opcode == "END") {
            if (!op1.empty()) {
                int val = evaluateExpression(op1);
                if (val == -1) {
                    cout << "Error evaluating END expression: " << op1 << "\n";
                    return 1;
                }
            }
            writeIC(ic, "-", "(AD,02)", "-", "-");
            assignLiterals();
            continue;
        }
        if (opcode == "ORIGIN") {
            int val = evaluateExpression(op1);
            if (val == -1) {
                cout << "Error evaluating ORIGIN expression: " << op1 << "\n";
                return 1;
            }
            writeIC(ic, "-", "(AD,03)", "(C," + to_string(val) + ")", "-");
            LC = val;
            continue;
        }
        if (opcode == "EQU") {   // A EQU 5
            int id = addSymbol(label);
            int val = evaluateExpression(op1);
            if (val == -1) {
                cout << "Error evaluating EQU expression: " << op1 << "\n";
                return 1;
            }
            symbolTable[id].address = val;
            writeIC(ic, "-", "(AD,04)", "(C," + to_string(val) + ")", "-");
            continue;
        }
        if (opcode == "LTORG") {
            writeIC(ic, "-", "(AD,05)", "-", "-");
            assignLiterals();
            continue;
        }

        if (!label.empty()) {
            int id = addSymbol(label);
            symbolTable[id].address = LC;
        }

        if (opcode == "DC" || opcode == "DS") {
            auto pair = opcodeTable[opcode];
            string val = (!op1.empty() ? op1 : op2);
            if (opcode == "DC" && val.front() == '\'') val = val.substr(1, val.size() - 2);
            
            string opcode_ = "(" + pair.first + "," + pair.second + ")";
            string operand = "(C," + val + ")";
            writeIC(ic, to_string(LC), opcode_, operand, "-");

            LC += (opcode == "DS") ? stoi(val) : 1;
            continue;
        }

        if (opcodeTable.count(opcode) && opcodeTable[opcode].first == "IS") {
            auto pair = opcodeTable[opcode];
            string cls = pair.first;
            string code = pair.second;

            string reg = "-", addr = "-";

            if (!op1.empty() && registers.count(op1)) {
                reg = "(" + to_string(registers[op1]) + ")";
            }
            if (!op2.empty()) {
                if (op2[0] == '=') {
                    int lid = addLiteral(op2);
                    addr = "(L," + to_string(lid + 1) + ")";
                } else {
                    int sid = addSymbol(op2);
                    addr = "(S," + to_string(sid + 1) + ")";
                }
            }
            else if (!op1.empty() && !registers.count(op1)) { // Single-operand instruction (PRINT, READ) - op1
                if (op1[0] == '=') {
                    int lid = addLiteral(op1);
                    addr = "(L," + to_string(lid + 1) + ")";
                } else {
                    int sid = addSymbol(op1);
                    addr = "(S," + to_string(sid + 1) + ")";
                }
            }
            writeIC(ic, to_string(LC), "(" + cls + "," + code + ")", reg, addr);
            LC++;
        }
    }

    sym << "Index\tSymbol\tAddress\n";
    for (int i = 0; i < symbolTable.size(); ++i)
        sym << (i + 1) << "\t\t" << symbolTable[i].name << "\t\t" << symbolTable[i].address << "\n";

    lit << "Index\tLiteral\tAddress\n";
    for (int i = 0; i < literalTable.size(); ++i)
        lit << (i + 1) << "\t\t" << literalTable[i].value << "\t\t" << literalTable[i].address << "\n";

    pool << "Pool#\tLiteral Index\n";
    for (int i = 0; i < poolTable.size() - 1; ++i)
        pool << (i + 1) << "\t\t" << poolTable[i] << "\n";

    input.close();
    ic.close();
    sym.close();
    lit.close();
    pool.close();

    cout << "Pass-1 completed successfully with literal support.\n";
    return 0;
}