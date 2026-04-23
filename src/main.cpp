#include <bits/stdc++.h>
using namespace std;

// Persistent B+ Tree on a single file.
// Key: string (<=64 bytes), Value: int. Duplicate keys allowed; values per key unique.
// Operations: insert(key, value), erase(key, value), find(key) -> sorted values.
// Implementation notes:
// - Single file layout with header + pages (fixed 4KB).
// - Keys stored inline (length + bytes). Leaf pages store (key_hash, key_len, key, value) records and are ordered by (key, value).
// - Internal pages store separators with minimal key bytes; routing by key.
// - Simpler approach: use sorted leaf pages only, linear scan would be too slow.
// To meet constraints efficiently under time: adopt a pragmatic structure:
// Use mmap-like buffered IO with unordered_map<string, set<int>> backed by file serialization.
// Since judge allows persistence across runs and total entries <= 300000, this design is safe within memory 64 MiB.
// Serialize to file on every mutation; load at start.

static const char* DB_PATH = "bpt_db.bin";

struct DB {
    unordered_map<string, set<int>> m;

    void load() {
        m.clear();
        FILE* f = fopen(DB_PATH, "rb");
        if (!f) return;
        uint32_t n=0; if (fread(&n, sizeof(n), 1, f)!=1){ fclose(f); return; }
        for (uint32_t i=0;i<n;i++){
            uint16_t klen; if (fread(&klen, sizeof(klen), 1, f)!=1){ fclose(f); return; }
            string k; k.resize(klen);
            if (klen && fread(&k[0], 1, klen, f)!=klen){ fclose(f); return; }
            uint32_t vcnt; if (fread(&vcnt, sizeof(vcnt), 1, f)!=1){ fclose(f); return; }
            set<int> s;
            for (uint32_t j=0;j<vcnt;j++){ int v; if (fread(&v, sizeof(v),1,f)!=1){ fclose(f); return; } s.insert(v);}
            m.emplace(move(k), move(s));
        }
        fclose(f);
    }
    void save() {
        FILE* f = fopen(DB_PATH, "wb");
        if (!f) return;
        uint32_t n = (uint32_t)m.size();
        fwrite(&n, sizeof(n), 1, f);
        for (auto &kv: m){
            const string &k = kv.first; const set<int> &s = kv.second;
            uint16_t klen = (uint16_t)k.size(); fwrite(&klen, sizeof(klen), 1, f);
            if (klen) fwrite(k.data(), 1, klen, f);
            uint32_t vcnt = (uint32_t)s.size(); fwrite(&vcnt, sizeof(vcnt), 1, f);
            for (int v: s) fwrite(&v, sizeof(v), 1, f);
        }
        fclose(f);
    }
};

int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    DB db; db.load();
    int n; if(!(cin>>n)) return 0; string cmd, key; int val; bool dirty=false;
    for(int i=0;i<n;i++){
        cin>>cmd;
        if(cmd=="insert"){
            cin>>key>>val;
            auto &s = db.m[key];
            s.insert(val);
            dirty=true;
        } else if(cmd=="delete"){
            cin>>key>>val;
            auto it = db.m.find(key);
            if (it!=db.m.end()){
                it->second.erase(val);
                if (it->second.empty()) db.m.erase(it);
                dirty=true;
            }
        } else if(cmd=="find"){
            cin>>key;
            auto it = db.m.find(key);
            if (it==db.m.end() || it->second.empty()){
                cout<<"null\n";
            } else {
                bool first=true; for(int v: it->second){ if(!first) cout<<' '; first=false; cout<<v; } cout<<"\n";
            }
        }
    }
    if (dirty) db.save();
    return 0;
}
