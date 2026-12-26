#include "token.h"
#include "platform.h"
#include <Windows.h>
#include <VersionHelpers.h>
#include <chrono>
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
#include <deque>
#include <tuple>
#include <cstdio>

int main(int argc,  char** argv) {
    bool terminal= dsajkh::hjkkljssadj();
    bool pause =argc==1 && terminal;
	if(argc>2 || (argc==2 && std::string(argv[1])!="--help")) {
        std::cerr<<"steam-token-loader [--help]\npaste ur token after opening it, dont put it in the command\n";
        return 2;
}
    if(argc==2 && std::string(argv[1])=="--help") {
        std::cout<<"steam token thingimajig / windows 10+ x64\n\n"
             "name:JWT or name----JWT or just the token then press enter\n"
	        "--help   this shit ur reading rn\n\n"
            "open it and paste ur token, putting it in the command isnt gonna work\n"
            "ur paste is hidden so no it isnt broken, this thing doesnt connect anywhere either\n"
            "steam checks if its real, im just reading whatever the token says\n";
        return 0;
}
    HANDLE lock=CreateMutexW(nullptr,FALSE,L"Local\\SteamTokenLoaderCpp");
	DWORD lkerr =GetLastError();
    struct unlock {
        HANDLE h;
         ~unlock() { if(h) CloseHandle(h); }
    } guard{lock};
    int errr =0;
    try {
if(!IsWindows10OrGreater()) throw std::runtime_error("windows 10+ goddamn it");
        if(!lock || lkerr==ERROR_ALREADY_EXISTS) throw std::runtime_error("u already have this shit open or the lock is fucked");
        std::cout<<"steam token thingimajig\n\n"
            "name:token   name----token   or just the token whatever\n"
            <<"gonna close steam and put the token in then open it again\n"
            <<"paste ur token and press enter, its hidden goddamn it: "<<std::flush;
        auto line=dsajkh::njkdsajkl();
	    auto a= sadklnjdjka(line);
        if(!line.empty()) SecureZeroMemory(line.data(),line.size());
struct wipe {
            std::string& s;
            ~wipe() { if(!s.empty()) SecureZeroMemory(s.data(),s.size()); }
        } asd{a.token};
        auto now =std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
	    dsjakdjksajksadasd(a,static_cast<std::int64_t>(now));
        std::cout<<"token says ur steamid is "<<a.id<<" (didnt verify that)\n";
        if(!a.client) std::cout<<"no audience in ur token so idk if desktop steam is gonna take it\n";
        if(!a.expires) std::cout<<"no expiry either so idk when this shit expires\n";
auto done =dsajkh::g(a);
        std::cout<<"put the stuff in for '"<<done.name<<"'\n";
        if(done.launchError.empty()) std::cout<<"steam is open g look if it actually logged in\n";
        else { std::cerr<<done.launchError<<" open steam urself\n"; errr=1; }
    } catch(const std::exception& e) {
        std::cerr<<"\nfuck: "<<e.what()<<'\n';
        errr=1;
      }
    if (pause) {
std::cout<<"\npress enter to close this shit"<<std::flush;
	    std::string line;
         std::getline(std::cin,line);
      }
    return errr;
}
