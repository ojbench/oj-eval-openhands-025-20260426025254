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
    // multiset Jaccard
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

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Read full stdin
    string all;
    {
        string line;
        while(getline(cin,line)){
            all += line;
            all.push_back('\n');
        }
    }

    // Find two programs by endprogram markers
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
        double s3 = jaccard_shingle(tok1, tok2, 3);
        double s2 = jaccard_shingle(tok1, tok2, 2);
        double s1 = jaccard_shingle(tok1, tok2, 1);
        double s = (0.6*s3 + 0.3*s2 + 0.1*s1);
        if(s < 0) s = 0; if(s > 1) s = 1;
        cout.setf(ios::fixed); cout<<setprecision(6)<<s<<"\n";
    } else {
        // cheat mode: identity transform
        cout<<all;
    }
    return 0;
}
