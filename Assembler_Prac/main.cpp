#include <bits/stdc++.h>
using namespace std;

map<string, pair<string, string>> OpcodeTable = {
    {"STOP", {"IS", "00"}}, {"ADD", {"IS", "01"}}, {"SUB", {"IS", "02"}}, {"MULT", {"IS", "03"}},
    {"MOVER", {"IS", "04"}}, {"MOVEM", {"IS", "05"}}, {"COMP", {"IS", "06"}}, {"BC", {"IS", "07"}},
    {"DIV", {"IS", "08"}}, {"READ", {"IS", "09"}}, {"PRINT", {"IS", "10"}}, {"START", {"AD", "01"}},
    {"END", {"AD", "02"}}, {"ORIGIN", {"AD", "03"}}, {"EQU", {"AD", "04"}}, {"LTORG", {"AD", "05"}},
    {"DC", {"DL", "01"}}, {"DS", {"DL", "02"}}
};

map<string, int> registers = {
    {"AREG,", 1}, {"BREG,", 1}, {"CREG,", 1}, {"DREG,", 1}
};

struct symbol{
    string name;
    int addr;
};

struct literal{
    string val;
    int addr = -1;
};

vector<symbol>SymbolTable;
vector<literal>LiteralTable;
vector<int>poolTable = {0};
int LC = 0;

int searchSymbol(string sym) {
    for(int i = 0; i < SymbolTable.size(); i++){
        if(SymbolTable[i].name == sym) return i;
    }
    return -1;
}

int addSymbol(string sym) {
    int idx = searchSymbol(sym);
    if(idx == -1) {
        SymbolTable.push_back({sym, -1});
        return SymbolTable.size() - 1;
    }
    return idx;
}

int searchLiteral(string lit) {
    for(int i = poolTable.back(); i < LiteralTable.size(); i++){
        if(LiteralTable[i].val == lit) return i;
    }
    return -1;
}

int addLiteral(string lit) {
    int idx = searchLiteral(lit);
    if(idx == -1) {
        LiteralTable.push_back({lit, -1});
        return LiteralTable.size() - 1;
    }
    return idx;
}

void writeIc(ofstream &ic, string lc, string opcode, string op1, string op2) {
    ic << setw(4) << lc << setw(10) <<opcode << setw(8) << op1 <<setw(8) << op2 << "\n";
}

void assignLiteral(ofstream &ic) {
    for(int i = poolTable.back(); i < LiteralTable.size(); i++ ) {
        if(LiteralTable[i].addr == -1) {
            LiteralTable[i].addr = LC++;
            ic <<setw(4) << to_string(LC) << setw(10) << "(DL, 01)" << setw(8) << "(C," + LiteralTable[i].val << ")" << "\n";
        }
    }
    poolTable.push_back(LiteralTable.size());
}

bool isNumber(string s) {
    if(s.empty()) return 0;
    for(char c: s) if(!isdigit(c)) return 0;
    return 1;
}

int evalExpr(string exp) {
    auto pluspos = exp.find('+');
    auto minuspos = exp.find('-');

    if(pluspos != string::npos) {
        string sym = exp.substr(0, pluspos);
        string num = exp.substr(pluspos + 1);
        int adr;
        int idx = searchSymbol(sym);
        if(idx != -1) adr = SymbolTable[idx].addr;

        return stoi(num) + (adr);
    }
    if(minuspos != string::npos) {
        string sym = exp.substr(0, minuspos);
        string num = exp.substr(minuspos + 1);
        int adr;
        int idx = searchSymbol(sym);
        if(idx != -1) adr = SymbolTable[idx].addr;

        return adr - stoi(num);
    }
    else{
        if(isNumber(exp)) return stoi(exp);
        int idx = searchSymbol(exp);
        if(idx != -1) return SymbolTable[idx].addr;
        
    }
    return -1;
}

int main() {
    ifstream fin("input.txt");
    ofstream sym("symbol.txt");
    ofstream lit("literal.txt");
    ofstream ic("intermediate.txt");
    ofstream pool("pool.txt");

    ic  << setw(4) << "LC" << setw(10) << "Opcode" << setw(8) << "Op1" << setw(8) << "Op2" << "\n\n";
    string line;

    while(getline(fin, line)) {
        if(line.empty()) continue;

        stringstream ss(line);
        vector<string>tok;
        string temp;
        while(ss >> temp) tok.push_back(temp);


        string label = "", opcode = "", op1 = "", op2 =  "";
        if(tok.size() == 4) {
            label = tok[0];
            opcode = tok[1];
            op1 = tok[2];
            op2 = tok[3];
        }else if(tok.size() == 3) {
            if(OpcodeTable.count(tok[0])){
                opcode = tok[0];
                op1 = tok[1];
                op2 = tok[2];
            }else {
                label = tok[0];
                opcode = tok[1];
                op1 = tok[2];
            }
        }else if(tok.size() == 2) {
            opcode = tok[0];
            op1 = tok[1];
        }else {
            opcode = tok[0];
        }

        if(opcode == "START") {
            LC = op1.empty() ? 0 : stoi(op1);
            writeIc(ic, "-", "(AD, 01)", "(C, " + to_string(LC) + ")", "-");
            continue;
        }
        if(opcode == "END") {
            writeIc(ic, "-", "(AD, 02)", "-", "-");
            assignLiteral(ic);
            continue;
        }

        if(opcode == "ORIGIN") {
            int val = evalExpr(op1);
            writeIc(ic, "-", "(AD, 03)", "(C, " + to_string(val) + ")", "-");
            LC = val;
            continue;
        }
        if(opcode == "EQU") {
            int idx = searchSymbol(label);
            int val = evalExpr(op1);

            writeIc(ic, "-", "(AD, 04)", "(C, " + to_string(val) + ")", "-");

            SymbolTable[idx].addr = val;
            continue;
        }
        if(opcode == "LTORG") {
            writeIc(ic, "-", "(AD, 05)", "(C,03)", "-");
            assignLiteral(ic);
            continue;
        }
        if(!label.empty()) {
            int id = addSymbol(label);
            SymbolTable[id].addr = LC;
        }
        if(opcode == "DC" || opcode == "DS") {
            auto[cls, code] = OpcodeTable[opcode];
            string val = op1.empty() ? op2 : op1;
            if(opcode == "DC" && val.front() == '\'') val = val.substr(1, val.size() - 2);
            
            writeIc(ic, to_string(LC), "(" + cls + "," + code + ")", "(C, " + val + ")", "-");
            LC += (opcode == "DS") ? stoi(val) : 1;
            continue;
        }

        if(OpcodeTable.count(opcode) && OpcodeTable[opcode].first == "IS") {
            auto[cls, code] = OpcodeTable[opcode];

            string reg = "", addr = "";

            if(!op1.empty() && registers.count(op1)) {
                reg = "(" + to_string(registers[op1]) + ")";
            }

            if(!op2.empty()) {
                if(op2[0] == '=') {
                    int lid = addLiteral(op2);
                    addr = "(L, " + to_string(lid + 1) + ")";
                }else {
                    int sid = addSymbol(op2);
                    addr = "(S, " + to_string(sid + 1) + ")";
                }
            }
            cout<<addr;

            if(!op1.empty() && !registers.count(op1)) {
                if(op1[0] == '=') {
                    int lid = addLiteral(op2);
                    reg = "(L, " + to_string(lid) + ")";
                }else {
                    reg = "(1)";
                }
            }
            writeIc(ic, to_string(LC), "(" + cls + "," + code + ")", reg, addr);
            LC++;
        }
    }

    for(int i = 0; i < SymbolTable.size(); i++) 
        sym << (i + 1) <<"\t\t" << SymbolTable[i].name <<"\t\t" << SymbolTable[i].addr <<"\n";
    for(int i = 0; i < LiteralTable.size(); i++) 
        lit << (i + 1) <<"\t\t" << LiteralTable[i].val <<"\t\t" << LiteralTable[i].addr <<"\n";
    for (int i = 0; i < poolTable.size() - 1; ++i)
        pool << (i + 1) << "\t\t" << poolTable[i] << "\n";

}

// IS , 07 BC LT


