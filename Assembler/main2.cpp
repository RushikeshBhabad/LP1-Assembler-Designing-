#include<bits/stdc++.h>
using namespace std;

unordered_map<int, int>SymbolTable;
unordered_map<int, int>LiteralTable;
map<string, pair<string, string>> opcodeTable = {
    {"STOP", {"IS", "00"}}, {"ADD", {"IS", "01"}}, {"SUB", {"IS", "02"}}, {"MULT", {"IS", "03"}},
    {"MOVER", {"IS", "04"}}, {"MOVEM", {"IS", "05"}}, {"COMP", {"IS", "06"}}, {"BC", {"IS", "07"}},
    {"DIV", {"IS", "08"}}, {"READ", {"IS", "09"}}, {"PRINT", {"IS", "10"}}, {"START", {"AD", "01"}},
    {"END", {"AD", "02"}}, {"ORIGIN", {"AD", "03"}}, {"EQU", {"AD", "04"}}, {"LTORG", {"AD", "05"}},
    {"DC", {"DL", "01"}}, {"DS", {"DL", "02"}}
};

map<string, int> registers = { { "AREG", 1 }, { "BREG", 2 }, { "CREG", 3 }, { "DREG", 4 } };

pair<string, int> parseToken(string tok) {
    if(tok.size() < 3) return {"", -1};

    if(tok.front() == '(' && tok.back() == ')') {
        string inner = tok.substr(1, tok.size() - 2);
        auto comma = inner.find(',');

        if(comma != string::npos) {  // IS , 01
            string type = inner.substr(0, comma);
            string code = inner.substr(comma + 1);

            if(all_of(code.begin(), code.end(), ::isdigit)){
                return {type, stoi(code)};
            }
        }else{  // (01)
            if(all_of(inner.begin(), inner.end(), ::isdigit)){
                return {"NUM", stoi(inner)};
            }
        }
    }else{
        if(all_of(tok.begin(), tok.end(), ::isdigit)){
                return {"NUM", stoi(tok)};
        }
    }

    return {"", - 1};
}

int main() {
    ifstream sym("symbol_table.txt");
    ifstream lit("literal_table.txt");

    string index = "", name = "", addr = "";
    sym >> index >> name >> addr;

    while(sym >> index >> name >> addr) {
        SymbolTable[stoi(index)] = stoi(addr);
    }

    string inde = "", val = "", address = "";
    lit >> inde >> val >> address;
    while(lit >> inde >> val >> address) {
        LiteralTable[stoi(inde)] = stoi(address);
    }

    ifstream ic("intermediate.txt");
    ofstream machine("machine.txt");
    string line;

    while(getline(ic, line)) {
        if(line.empty()) continue;
        stringstream ss(line);

        string lc = "", Optoken = "", op1 = "", op2 = "";
        ss >> lc >> Optoken >> op1 >> op2; 

        auto parsedtok = parseToken(Optoken);
        string optype = parsedtok.first;
        int opcode = parsedtok.second;

        if(optype == "AD") {
            continue;
        }else if(optype == "DL"){
            auto opparse = parseToken(op1);
            cout << lc <<endl ;
            if(opparse.first == "C" || opparse.first == "NUM"){
                machine << lc << "\t" << to_string(opparse.second) << "\n"; 
            }else {
                machine << lc << "\t" << "\t" << "\n";
            }
            continue;
        }else if(optype == "IS") {
            string opc = to_string(opcode);
            string regcode = "",  memaddr = "";

            auto parseop1 = parseToken(op1);
            if(parseop1.first == "NUM") {
                regcode = to_string(parseop1.second);
            }

            auto parseop2 = parseToken(op2);
            if(parseop2.first == "S"){
                if(SymbolTable.count((parseop2.second))){
                    cout<<"Yes"<<endl;
                    memaddr = to_string(SymbolTable[parseop2.second]);
                }
            }
            if(parseop2.first == "L"){
                if(LiteralTable.count(parseop2.second)){
                    memaddr = to_string(LiteralTable[parseop2.second]);
                }
            }else if(parseop2.first == "NUM"){
                memaddr = to_string(parseop2.second);
            }
            cout<<memaddr<<endl;
            machine << lc << "\t" << opc << "\t" << regcode << "\t"<< memaddr << "\n"; 
        }
    }
    cout << "Pass 2 completed: machine_code.txt generated successfully.\n";
}