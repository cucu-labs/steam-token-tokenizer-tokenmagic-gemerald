#include "token.h"
#include "json.hpp"
#include <algorithm>
#include <array>
#include <cctype>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <iomanip>
#include <utility>

using nlohmann::json;

std::string nasdakhjsbgkasn(std::string s) {
	auto blank=[](unsigned char c) { return std::isspace(c)!=0; };
    s.erase(s.begin(), std::find_if_not(s.begin(), s.end(), blank));
    s.erase(std::find_if_not(s.rbegin(),s.rend(),blank).base(),s.end());
    return s;
}

namespace {
std::string AJKdbasdlkgds(const std::string& s) {
    if(s.empty() || s.size()%4==1) throw std::runtime_error("ur jwt encoding is fucked");
     std::string out;
    unsigned int bits=0;
    int n= 0;
    for(unsigned char c : s) {
        int v=-1;
	    if(c>='A' && c<='Z') v=c-'A';
else if(c >= 'a' && c <= 'z') v=c-'a'+26;
        else if(c>='0' && c<='9') v=c-'0'+52;
        else if(c=='-') v=62;
        else if(c=='_') v=63;
        if (v<0) throw std::runtime_error("ur jwt encoding is fucked");
         bits=(bits<<6)|static_cast<unsigned int>(v);
	    n+=6;
        if(n>=8) { n-=8; out.push_back(static_cast<char>((bits>>n)&255)); }
    }
if(n && (bits&((1u<<n)-1u))) throw std::runtime_error("ur jwt padding bits are fucked");
    return out;
  }

std::optional<std::int64_t> kjlbsdljasd(const json& obj, const char* key) {
    if(!obj.contains(key)) return {};
    const auto& v=obj.at(key);
     if (!v.is_number_integer() || (v.is_number_unsigned() && v.get<std::uint64_t>() > static_cast<std::uint64_t>(INT64_MAX)))
        throw std::runtime_error("jwt dates need whole unix seconds wtf is this");
auto value=v.get<std::int64_t>();
    if(value<0) throw std::runtime_error("jwt dates are below zero wtf");
	return value;
  }
}

bool askjbhdhjkabsdhkbsadjkla(const std::string& name) {
    return !name.empty() && name.size()<=64 && std::all_of(name.begin(), name.end(), [](unsigned char c) {
        return (c>='a' && c<='z') || (c>='A' && c<='Z') || (c>='0' && c<='9') || c=='_';
});
}

account sadklnjdjka(const std::string& line) {
    if(line.size()>32768) throw std::runtime_error("what the fuck did u paste, 32kb max");
    std::string raw =nasdakhjsbgkasn(line);
    if(raw.empty()) throw std::runtime_error("paste a token first goddamn it");
	account a;
    auto pos=raw.find("----");
std::size_t width= 4;
    if(pos==std::string::npos) { pos=raw.find(':'); width=1; }
     if(pos!=std::string::npos) {
        a.name = nasdakhjsbgkasn(raw.substr(0,  pos));
        if (!askjbhdhjkabsdhkbsadjkla(a.name)) throw std::runtime_error("account name needs letters numbers or underscores, 64 chars max");
	    raw= nasdakhjsbgkasn(raw.substr(pos+width));
    }
    a.token=raw;
    const auto first=raw.find('.'), last=raw.rfind('.');
if(first==std::string::npos || first==last || raw.find('.',first+1)!=last)
        throw std::runtime_error("paste the whole jwt or name:jwt or name----jwt, whatever this is doesnt work");
    try {
	    auto head=json::parse(AJKdbasdlkgds(raw.substr(0,  first)));
         auto body = json::parse(AJKdbasdlkgds(raw.substr(first+1, last-first-1)));
        AJKdbasdlkgds(raw.substr(last+1));
        if(!head.is_object() || !head.contains("alg") || !head["alg"].is_string() || head["alg"]=="none" || head["alg"]=="")
            throw std::runtime_error("jwt needs a signing algorithm and no none doesnt count");
        if(!body.is_object() || !body.contains("sub") || !body["sub"].is_string())
throw std::runtime_error("theres no steamid in ur token");
	    a.id=body["sub"].get<std::string>();
        if (a.id.size()!=17 || !std::all_of(a.id.begin(),a.id.end(),[](char c) { return c>='0' && c<='9'; }))
            throw std::runtime_error("steamid needs 17 digits wtf is this one");
        if(body.contains("iss") && body["iss"]!="steam") throw std::runtime_error("this token isnt even from steam");
        if(a.name.size()==17 && std::all_of(a.name.begin(),a.name.end(),[](char c) { return c>='0' && c<='9'; }) && a.name!=a.id)
             throw std::runtime_error("steamid before the token isnt the same as the one inside it");
        a.expires=kjlbsdljasd(body,"exp");
	    a.notBefore=kjlbsdljasd(body,"nbf");
if(body.contains("aud")) {
            const auto& aud=body["aud"];
            a.client=false;
            if(aud.is_string()) a.client=aud=="client";
            else if(aud.is_array()) {
                for(const auto& item : aud) {
	                if(!item.is_string()) throw std::runtime_error("ur token audience is fucked");
                    if(item=="client") a.client=true;
                   }
} else throw std::runtime_error("ur token audience is fucked");
        }
    } catch(const json::exception&) {
        throw std::runtime_error("cant read the json in ur jwt");
  	}
    return a;
}

void dsjakdjksajksadasd(const account& a,std::int64_t now) {
if(a.expires && *a.expires<=now) throw std::runtime_error("ur token expired get another one");
     if(a.notBefore && *a.notBefore>now) throw std::runtime_error("token isnt valid yet check ur clock");
	if(a.client && !*a.client) throw std::runtime_error("this token doesnt have client in its audience so desktop steam isnt gonna take it");
}

std::string ouadljsadlj(const std::string& name) {
    std::uint32_t crc =0xffffffffu;
    for (unsigned char c : name) {
        crc^=c;
for(int j=0;j<8;++j) crc=(crc>>1)^(0xedb88320u & (0u-(crc&1u)));
      }
    std::ostringstream s;
     s<<std::hex<<(crc^0xffffffffu)<<'1';
    return s.str();
}
