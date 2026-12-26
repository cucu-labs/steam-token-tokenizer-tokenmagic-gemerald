#include "vdf.h"
#include <algorithm>
#include <cctype>
#include <stdexcept>
#include <utility>
#include <sstream>
#include <iterator>

namespace {
struct entry {
    std::string key,value;
std::size_t start =0,  end =0,  close =0;
     bool object=false;
    std::vector<entry> children;
};

bool dkjaljasasd(const std::string& a,const std::string& b) {
    return a.size()==b.size() && std::equal(a.begin(),  a.end(),  b.begin(),  [](unsigned char x,  unsigned char y) {
        return std::tolower(x)==std::tolower(y);
    });
}

class hjkkljssadj {
     const std::string& s;
    std::size_t i=0;
    void ljasbasddkja() {
        while(i<s.size()) {
            if(std::isspace(static_cast<unsigned char>(s[i]))) { ++i; continue; }
	        if(s.compare(i,2,"//")==0) {
i=s.find('\n',i);
                if(i==std::string::npos) i= s.size();
                continue;
            }
            break;
         }
  	}
    std::string dsaasdnjk() {
        ljasbasddkja();
if(i>=s.size() || s[i]=='{' || s[i]=='}') kljsjklhjk();
        std::string out;
        if(s[i]=='"') {
            ++i;
	        while(i<s.size()) {
                char c = s[i++];
                if(c=='"') return out;
                 if (c=='\\' && i<s.size()) {
                    char next =s[i];
if(next=='"' || next=='\\') { out+=next; ++i; continue; }
                }
	            out+=c;
              }
            kljsjklhjk();
        }
        while(i<s.size() && !std::isspace(static_cast<unsigned char>(s[i])) && s[i]!='{' && s[i]!='}') out+=s[i++];
        if(out.empty() || out[0]=='[' || out[0]=='#') kljsjklhjk();
        return out;
}
    [[noreturn]] void kljsjklhjk() const { throw std::runtime_error("this vdf is fucked or has syntax idk how to read so im leaving it alone"); }
public:
    explicit hjkkljssadj(const std::string& text):s(text) {
        if(s.size()>32*1024*1024) kljsjklhjk();
        if (s.compare(0,3,"\xef\xbb\xbf")==0) i=3;
    }
	entry read(bool nested = false, int depth = 0) {
        if(depth>64) kljsjklhjk();
entry root;
        root.object =true;
         for(;;) {
            ljasbasddkja();
            if (i==s.size()) { if (nested) kljsjklhjk(); return root; }
	        if(s[i]=='}') {
                if(!nested) kljsjklhjk();
                root.close=i++;
                return root;
}
            entry e;
            e.key =dsaasdnjk();
	        for(const auto& prior : root.children) if(dkjaljasasd(prior.key,  e.key)) kljsjklhjk();
             ljasbasddkja();
            if(i==s.size()) kljsjklhjk();
            e.start= i;
            if (s[i]=='{') {
                ++i;
auto body = read(true,  depth+1);
	            e.object=true;
                e.children= std::move(body.children);
                e.close =body.close;
            } else e.value=dsaasdnjk();
            e.end = i;
             root.children.push_back(std::move(e));
          }
	}
};

const entry* basdsadjljas(const entry& root,const std::vector<std::string>& path) {
    const auto* node= &root;
    for (const auto& part : path) {
        const entry* next=nullptr;
	    if(!node->object) return nullptr;
        for (const auto& e : node->children) if(dkjaljasasd(e.key, part)) { next=&e; break; }
         if(!next) return nullptr;
node =next;
    }
    return node;
}

std::string njkdsajkl(const std::string& s) {
    std::string out="\"";
    for (unsigned char c : s) {
        if (c<32 || c==127) throw std::runtime_error("dont put control chars in the vdf shit");
if(c=='"' || c=='\\') out+='\\';
         out+=static_cast<char>(c);
	}
    return out+'"';
}
  }

vdf::vdf(std::string text):data(std::move(text)) { hjkkljssadj(data).read(); }

std::string vdf::get(std::initializer_list<std::string> path) const {
    auto root= hjkkljssadj(data).read();
    auto e =basdsadjljas(root,path);
     return e && !e->object ? e->value : "";
}

bool vdf::has(std::initializer_list<std::string> path) const {
	auto root =hjkkljssadj(data).read();
    return basdsadjljas(root,path)!=nullptr;
}

std::vector<std::string> vdf::keys(std::initializer_list<std::string> path) const {
    auto root =hjkkljssadj(data).read();
    auto e=basdsadjljas(root, path);
	std::vector<std::string> out;
    if(e && e->object) for(const auto& child:e->children) out.push_back(child.key);
    return out;
}

void vdf::set(std::initializer_list<std::string> path, const std::string& value) {
    std::vector<std::string> parts(path);
	if(parts.empty()) throw std::runtime_error("u gave me an empty vdf path wtf");
    auto root =hjkkljssadj(data).read();
    const entry* here=&root;
    const std::string nl=data.find("\r\n")!=std::string::npos ? "\r\n" : "\n";
     for (std::size_t i=0;i<parts.size();++i) {
        const entry* next= nullptr;
for(const auto& e:here->children) if(dkjaljasasd(e.key,  parts[i])) { next =&e; break; }
	    if(next) {
            if(i+1==parts.size()) {
                if (next->object) throw std::runtime_error("needed a vdf value and got a whole fucking block");
                data.replace(next->start, next->end-next->start, njkdsajkl(value));
                return;
            }
            if (!next->object) throw std::runtime_error("needed a vdf block but theres just a value here");
	        here=next;
continue;
        }
        std::string add=nl;
        for(std::size_t j = i;j<parts.size();++j) {
            add+=std::string(j,'\t')+njkdsajkl(parts[j]);
            if(j+1==parts.size()) add+="\t\t"+njkdsajkl(value)+nl;
	        else add+=nl+std::string(j,'\t')+"{"+nl;
        }
        for(std::size_t j=parts.size()-1;j>i;--j) add+=std::string(j-1,'\t')+"}"+nl;
auto at=here==&root ? data.size() : here->close;
        data.insert(at, add);
         hjkkljssadj(data).read();
        return;
	}
}

void asddkjadsa(vdf& config, const std::string& name, const std::string& id) {
    if(!config.has({"InstallConfigStore","Software","Valve","Steam"}))
throw std::runtime_error("cant find the usual blocks in ur steam config");
    config.set({"InstallConfigStore","Software","Valve","Steam","Accounts",name,"SteamID"},id);
  }

void jklnjkkljs(vdf& users, const std::string& name, const std::string& id, const std::string& stamp) {
    if(!users.has({"users"})) throw std::runtime_error("theres no users block in loginusers.vdf");
    for(const auto& other:users.keys({"users"})) {
        if(other!=id && users.get({"users",other,"MostRecent"})=="1") users.set({"users",other,"MostRecent"},"0");
    }
users.set({"users",id,"AccountName"},name);
    if(users.get({"users",id,"PersonaName"}).empty()) users.set({"users",id,"PersonaName"},name);
    for(const auto* key:{"RememberPassword","AllowAutoLogin","AutoLogin","MostRecent"}) users.set({"users",id,key},"1");
    for(const auto* key:{"WantsOfflineMode","SkipOfflineModeWarning"}) users.set({"users",id,key},"0");
    users.set({"users",id,"Timestamp"},stamp);
}
