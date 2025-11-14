#include <bits/stdc++.h>
using namespace std;

struct MNTEntry { string name; int pp,kp,mdtp,kpdtp; };
struct KPDTABEntry { string param, defval; };

vector<MNTEntry> MNT;
vector<KPDTABEntry> KPDTAB;
vector<string> MDT;
map<string,map<string,int>> PNTAB; // PNTAB[macro][param] = pos

// --- helpers ---
string trim(const string &s){
    size_t a=s.find_first_not_of(" \t");
    if(a==string::npos) return "";
    size_t b=s.find_last_not_of(" \t");
    return s.substr(a,b-a+1);
}

vector<string> splitArgs(string s){
    vector<string> out; 
    string tok; 
    stringstream ss(s);
    while(getline(ss,tok,',')) out.push_back(trim(tok));
    return out;
}

string substitute(string line, vector<string>& APTAB){
    for(int i=1;i<(int)APTAB.size();i++){
        string key="(P,"+to_string(i)+")";
        size_t pos;
        while((pos=line.find(key))!=string::npos)
            line.replace(pos,key.size(),APTAB[i]);
    }
    return line;
}

// --- load tables ---
void loadMNT(){
    ifstream f("MNT.txt"); 
    string line; 
    getline(f,line);
    while(getline(f,line)){ if(line.empty()) continue;
        string name; int idx,pp,kp,mdtp,kpdtp;
        stringstream ss(line); ss>>idx>>name>>pp>>kp>>mdtp>>kpdtp;
        MNT.push_back({name,pp,kp,mdtp,kpdtp});
    }
}
void loadKPDTAB(){
    ifstream f("KPDTAB.txt"); 
    string line; 
    getline(f,line);
    while(getline(f,line)){ 
        if(line.empty()) continue;
        int idx; string param,def; 
        stringstream ss(line);
        ss>>idx>>param>>def; 
        if(def=="—") def="";
        KPDTAB.push_back({param,def});
    }
}

void loadMDTandPNTAB(){
    ifstream f("MDT_PNTAB.txt"); 
    string line; 
    bool inMDT=false, inPNTAB=false;
    string curMacro;
    while(getline(f,line)){
        string t=trim(line);
        if(t=="MDT") { inMDT=true; continue; }
        if(t.rfind("PNTAB for macro",0)==0){
            inPNTAB=true; 
            inMDT = false;
            // curMacro=t.substr(t.find_last_of(" ")+1);
            curMacro = t.substr(16);
            continue;
        }
        if(inMDT){
            if(t.empty()) continue;
            auto pos=0; 
            // while(pos<t.size() && isdigit(t[pos])) pos++;
            // MDT.push_back(trim(t.substr(pos)));
            // cout<<MDT.back()<<endl;
            MDT.push_back(t);
        }
        if(inPNTAB){
            if(t.empty()){ inPNTAB=false; continue; }
            int pos; 
            string param; 
            stringstream ss(t); ss>>pos>>param;
            PNTAB[curMacro][param]=pos;
        }
    }
}

// auto pos = find_if(MNT.first(), MNT.end(),
//     [&](auto &m){
//         return m.name == first;
//     }
// );

// --- expand ---
void expandSource(){
    ifstream src("source.txt"); ofstream out("expanded.txt");
    string line;
    while(getline(src,line)){
        string t=trim(line); 
        if(t.empty())
        { out<<"\n"; continue; }

        string first; 
        stringstream ss(t); ss>>first;

        auto it=find_if(
            MNT.begin(),MNT.end(),
            [&](auto &m){
                return m.name==first;
        });

        // auto it = find_if(MNT.begin(), MNT.end(),
        //     [&](auto &m) {
        //         return m.name == first;
        //     });

        if(it==MNT.end()){ out<<t<<"\n"; continue; }

        // macro call
        string rest; getline(ss,rest);

        vector<string> actuals=splitArgs(rest);
        int total=it->pp + it->kp;
        vector<string> APTAB(total+1);

        // positional
        for(int i=0;i<it->pp && i<actuals.size();i++) APTAB[i+1]=actuals[i];
        // keyword defaults
        for(int k=0;k<it->kp;k++) APTAB[it->pp+k+1]=KPDTAB[it->kpdtp-1+k].defval;
        // keyword overrides
        for(int i=it->pp;i<(int)actuals.size();i++){
            auto eq=actuals[i].find('=');
            if(eq!=string::npos){
                string key=actuals[i].substr(0,eq), val=actuals[i].substr(eq+1);
                if(!key.empty() && key[0]=='&') key=key.substr(1);
                int pos=PNTAB[it->name][key];
                APTAB[pos]=val;
            }
        }

        // expand MDT
        for(int j=it->mdtp-1;j<MDT.size();j++){
            if(MDT[j]=="MEND") break;
            out<<substitute(MDT[j],APTAB)<<"\n";
        }
    }
    cout<<"Expanded program written to expanded.txt\n";
}

int main(){
    loadMNT(); loadKPDTAB(); loadMDTandPNTAB();
    expandSource();
}
