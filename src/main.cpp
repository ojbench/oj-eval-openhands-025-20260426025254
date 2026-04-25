#include <bits/stdc++.h>
using namespace std;

static vector<string> tokenize(const string &s){
    vector<string> t;
    string cur;
    auto flush=[&]{ if(!cur.empty()){ t.push_back(cur); cur.clear(); } };
    for(char c: s){
        if(isspace((unsigned char)c)) flush();
        else if(c=='('||c==')'){ flush(); string p(1,c); t.push_back(p); }
        else cur.push_back(c);
    }
    flush();
    return t;
}

static bool is_number(const string& x){
    if(x.empty()) return false;
    size_t i=0; if(x[0]=='-'||x[0]=='+') i=1; bool any=false;
    for(; i<x.size(); ++i){ if(!isdigit((unsigned char)x[i])) return false; any=true; }
    return any;
}

static bool is_paren(const string& x){ return x=="(" || x==")"; }

static bool is_keyword(const string& x){
    static const unordered_set<string> kw = {
        "function","block","set","if","while","for","let","lambda","return",
        "print","read","call","do","then","else",
        "array.create","array.set","array.get","array.length"
    };
    return kw.count(x)>0;
}

static vector<string> canonicalize(const vector<string>& toks){
     unordered_map<string,string> mp;
     int idc = 0;
     vector<string> out; out.reserve(toks.size());
     for(const auto& tk: toks){
         if(is_paren(tk) || is_keyword(tk) || tk=="main") { out.push_back(tk); continue; }
         if(is_number(tk)) { out.push_back("NUM"); continue; }
         if(tk.find('.')!=string::npos){ out.push_back(tk); continue; }
         auto it = mp.find(tk);
         if(it==mp.end()){
             string v = string("id") + to_string(idc++);
             mp.emplace(tk, v);
             out.push_back(v);
         } else out.push_back(it->second);
     }
     return out;
}

static double jaccard_shingle(const vector<string>& a, const vector<string>& b, int k){
    auto make = [&](const vector<string>& v){
        unordered_map<string,int> cnt;
        if((int)v.size()<k){
            for(const auto &tok: v) cnt[tok]++;
        } else {
            for(int i=0;i+k<= (int)v.size();++i){
                string s;
                for(int j=0;j<k;++j){ if(j) s.push_back('\x01'); s+=v[i+j]; }
                cnt[s]++;
            }
        }
        return cnt;
    };
    auto ca = make(a);
    auto cb = make(b);
    double inter = 0, uni = 0;
    unordered_set<string> keys;
    keys.reserve(ca.size()+cb.size());
    for(const auto &p: ca) keys.insert(p.first);
    for(const auto &p: cb) keys.insert(p.first);
    for(const auto &kstr: keys){
        int va = ca.count(kstr)?ca.at(kstr):0;
        int vb = cb.count(kstr)?cb.at(kstr):0;
        inter += min(va,vb);
        uni += max(va,vb);
    }
    if(uni==0) return 1.0;
    return inter/uni;
}

static string detokenize(const vector<string>& toks){
    string out;
    for(size_t i=0;i<toks.size();++i){
        const string& tk = toks[i];
        if(i && tk!=")" && toks[i-1] != "(") out.push_back(' ');
        out += tk;
    }
    out.push_back('\n');
    return out;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string all;
    {
        string line;
        while(getline(cin,line)){
            all += line;
            all.push_back('\n');
        }
    }

    vector<string> parts;
    size_t start = 0;
    while(true){
        size_t pos = all.find("endprogram", start);
        if(pos == string::npos) break;
        size_t line_end = all.find('\n', pos);
        size_t endpos = (line_end==string::npos? pos+10 : line_end+1);
        parts.push_back(all.substr(start, endpos - start));
        start = endpos;
    }

    if(parts.size() >= 2){
        auto tok1 = tokenize(parts[0]);
        auto tok2 = tokenize(parts[1]);
        auto can1 = canonicalize(tok1);
        auto can2 = canonicalize(tok2);
        double s3 = jaccard_shingle(can1, can2, 3);
        double s2 = jaccard_shingle(can1, can2, 2);
        double s1 = jaccard_shingle(can1, can2, 1);
        double s = (0.6*s3 + 0.3*s2 + 0.1*s1);
        if(s < 0) s = 0; if(s > 1) s = 1;
        cout.setf(ios::fixed); cout<<setprecision(6)<<s<<"\n";
    } else {
        // cheat mode: simple identifier renaming to obfuscate surface structure
        size_t pos = all.find("endprogram");
        string prog = (pos==string::npos? all : all.substr(0, pos));
        auto toks = tokenize(prog);
        auto transformed = canonicalize(toks);
        string out = detokenize(transformed);
        out += "endprogram\n";
        cout<<out;
    }
    return 0;
}
