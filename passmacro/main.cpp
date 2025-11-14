#include<bits/stdc++.h>
using namespace std;

struct mnt {
    string name;
    int pp, kp, mdtindex, kpdtindex;
    map<string, int>pntab;
};

struct kpdt{
    string name;
    string val;
};
void cl();
vector<mnt>MNT;
vector<kpdt>KPDT;
vector<string>MDT;

string trim(string s) {
    size_t st = s.find_first_not_of(" \t");
    if(st == string::npos)  return "";
    size_t ed = s.find_last_not_of(" \t");
    return s.substr(st, ed - st + 1);
}

void ParseParameter (string params, vector<string> &pp, vector<pair<string, string>> &kp) {
    string tok;
    stringstream ss(params);
    while(getline(ss, tok, ',')) {
        tok = trim(tok);
        if(tok[0] == '&') {
            cout<<"yes"<<endl;
            tok = tok.substr(1);
        }
        cout<<tok<<endl;
        auto eq = tok.find('=');
        if(eq != string::npos) {
            kp.push_back({tok.substr(0, eq), tok.substr(eq+1)});
        }else {
            pp.push_back(tok);
        }
    }
}

string ReplaceParams(string line, map<string, int> &pntab) {
    string out;
    for(int i = 0; i < line.size(); i++) {
        if(line[i] == '&') {
            i++;
            string p = "";

            while(i < line.size() && isalnum(line[i]) || line[i] == '_' ) {
                p += line[i++];    
            }

            if(pntab.count(p)){
                out += "(P," + to_string(pntab[p]) + ")";
            }else {
                out += "&" + p;
            }
            i--;
        }
        else out += line[i];
    }
    return out;
}

void pass1(vector<string>src) {
    for(int i = 0; i < src.size(); i++){
        if(trim(src[i]) == "MACRO") {
            string header = trim(src[++i]);

            // step 1 get macro name and parameter
            stringstream ss(header);
            string macro, params;
            ss >> macro;
            getline(ss, params);

            // step 2 build pp and kp
            vector<string>pp;
            vector<pair<string, string>> kp;
            ParseParameter(trim(params), pp, kp);

            // step 3 build pntab
            map<string, int>pntab;
            int pos = 1;
            for(auto &p : pp) pntab[p] = pos++;
            for(auto &k : kp) pntab[k.first] = pos++;

            // for(auto &p : pntab){
            //     cout<<p.first<<" "<<p.second<<endl;
            // }
            int mdtptr = MDT.size() + 1;
            int kpdtptr = (KPDT.size() > 0) ? KPDT.size() + 1 : 0;

            // step 4 build KPDT
            for(auto k : kp) KPDT.push_back({k.first, k.second});

            // step 5 build MNT
            MNT.push_back({macro, (int)pp.size(), (int)kp.size(), mdtptr, kpdtptr, pntab});

            while(trim(src[++i]) != "MEND")
                MDT.push_back(ReplaceParams(trim(src[i]), pntab));
            MDT.push_back("MEND");
        }
    }
}

int main(){
    ifstream fin("input.txt");
    vector<string>src;
    string temp;

    while(getline(fin ,temp)) src.push_back(temp);

    pass1(src);
    ofstream mn("MNT.txt");
    ofstream kpp("KPDT.txt");
    ofstream md("MDT.txt");

    for(int i = 0; i < (int)MNT.size(); i++) {
        mn << MNT[i].name << "\t\t" << MNT[i].pp << "\t" << MNT[i].kp << "\t" << MNT[i].mdtindex << "\t" << MNT[i].kpdtindex << "\n";
    }
    for(int i = 0; i < (int)KPDT.size(); i++) {
        kpp << KPDT[i].name << "\t" << KPDT[i].val << "\n";
    }
    for(int i = 0 ; i < (int)MDT.size(); i++) {
        md << MDT[i] << "\n";
    }
    
    mn.close();
    kpp.close();
    md.close();
    
 
    cl();
}

















































































































































































void cl(){








































































































































































































































































































































































































































































































































































































































































































































    ofstream mnt("MNT.txt", ios::trunc);
    mnt<<"yno"<<endl;
    ofstream m("MDT.txt", ios::trunc);
    m<<"no"<<endl;
    ofstream k("KPDT.txt", ios::trunc);
    k<<"yeno"<<endl;

}