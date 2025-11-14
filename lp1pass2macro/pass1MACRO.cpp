#include <iostream>
#include <fstream>
#include <vector>
#include <map>
#include <sstream>
#include <iomanip>
using namespace std;

// ─────────────────────────
// Structures
// ─────────────────────────
struct MNTEntry {
    string name;
    int pp, kp, mdtIndex, kpdtIndex;
    map<string, int> pntab;
};

struct KPEntry {
    string param;
    string defVal;
};

// ─────────────────────────
// Global Tables
// ─────────────────────────
vector<MNTEntry> MNT;
vector<KPEntry> KPDTAB;
vector<string> MDT;

// ─────────────────────────
// Trim spaces
// ─────────────────────────
string trim(string s) {
    size_t st = s.find_first_not_of(" \t");
    if (st == string::npos) return "";
    size_t ed = s.find_last_not_of(" \t");
    return s.substr(st, ed - st + 1);
}

// ─────────────────────────
// Parse Parameters from MACRO line    
/* 
    It separates the parameters of a MACRO definition into:

    Positional parameters → parameters without a default value
    Example: &A, &COUNT

    Keyword parameters → parameters with a default value
    Example: &B=10, &LIMIT=5


    &A, &B, &C=10, &D = 8
*/
// ─────────────────────────
void parseParams(string paramStr, vector<string>& pp, vector<pair<string,string>>& kp) {
    stringstream ss(paramStr);
    string tok;
    while (getline(ss, tok, ',')) {
        tok = trim(tok);
        if (tok[0] == '&') tok = tok.substr(1);

        size_t eq = tok.find('=');
        if (eq != string::npos) {
            kp.push_back({ tok.substr(0, eq), tok.substr(eq + 1) });
        } else {
            pp.push_back(tok);
        }
    }
}

// ─────────────────────────
// Replace &PARAM with (P,n)
/*
    This function scans a line of macro body (like ADD &A, &B)
    and replaces parameters (&A, &B) with their parameter number format (P,1), (P,2) using PNTAB.
*/
// ─────────────────────────

string replaceParams(string line, map<string,int>& pntab) { // pntab -> parameter, index(pos)
    string out;
    for (int i = 0; i < line.length(); i++) {
        if (line[i] == '&') {
            string p = "";
            i++;
            while (i < line.length() && (isalnum(line[i]) || line[i] == '_'))
                p += line[i++];

            if (pntab.count(p))
                out += "(P," + to_string(pntab[p]) + ")";
            else
                out += "&" + p;
            i--;
        }
        else out += line[i];
    }
    return out;
}

// ─────────────────────────
// Process MACRO definitions
// ─────────────────────────
void pass1(vector<string> src) {
    for (int i = 0; i < src.size(); i++) {
        if (trim(src[i]) == "MACRO") {
            
            // Step 1 get the macro and parameter
            string header = trim(src[++i]);

            string macro, params;
            stringstream ss(header);
            ss >> macro;
            getline(ss, params);


            // Step 2 : call Parse Params
            vector<string> pp;
            vector<pair<string,string>> kp;

            parseParams(trim(params), pp, kp);

            // Step 3 : build PNTAB with kp and pp
            map<string,int> pntab;
            int pos = 1;
            for (auto& p : pp) pntab[p] = pos++;
            for (auto& k : kp) pntab[k.first] = pos++;

            int mdtIndex = MDT.size() + 1;
            int kpdtIndex = (kp.size() > 0) ? KPDTAB.size() + 1 : 0;

            // Step 4 : Build KPDTAB
            for (auto& k : kp)
                KPDTAB.push_back({ k.first, k.second });

            // store macro in MNT
            MNT.push_back({ macro, (int)pp.size(), (int)kp.size(), mdtIndex, kpdtIndex, pntab });

            // store macro body in MDT
            while (trim(src[++i]) != "MEND")
                MDT.push_back(replaceParams(trim(src[i]), pntab));

            MDT.push_back("MEND");
        }
    }
}

// ─────────────────────────
// Print Tables
// ─────────────────────────
void printTables() {
    cout << "\n---- MNT ----\n";
    cout << left << setw(10) << "Name" << setw(6) << "PP" << setw(6) << "KP"
         << setw(8) << "MDTP" << setw(8) << "KPDTP" << endl;

    for (auto& m : MNT)
        cout << setw(10) << m.name << setw(6) << m.pp << setw(6) << m.kp
             << setw(8) << m.mdtIndex << setw(8) << m.kpdtIndex << endl;

    cout << "\n---- KPDTAB ----\n";
    for (int i = 0; i < KPDTAB.size(); i++)
        cout << i + 1 << "  " << KPDTAB[i].param << " = " << KPDTAB[i].defVal << endl;

    cout << "\n---- MDT ----\n";
    for (int i = 0; i < MDT.size(); i++)
        cout << i + 1 << "  " << MDT[i] << endl;
}

// ─────────────────────────
// main()
// ─────────────────────────
int main() {
    ifstream fin("input.txt");
    vector<string> src;
    string s;

    while (getline(fin, s)) src.push_back(s);
    fin.close();

    pass1(src);
    printTables();
}
