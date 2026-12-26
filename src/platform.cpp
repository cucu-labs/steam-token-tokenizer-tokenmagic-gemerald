#include "platform.h"
#include "vdf.h"
#include <Windows.h>
#include <wincrypt.h>
#include <tlhelp32.h>
#include <shlobj.h>
#include <sddl.h>
#include <algorithm>
#include <chrono>
#include <fstream>
#include <sstream>
#include <array>
#include <memory>
#include <stdexcept>
#include <iostream>
#include <iomanip>
#include <system_error>
#include <list>
#include <numeric>

namespace fs= std::filesystem;

namespace dsajkh {
namespace {
constexpr auto regPath=L"Software\\Valve\\Steam";

struct handle {
    HANDLE value=INVALID_HANDLE_VALUE;
    explicit handle(HANDLE h):value(h) {}
~handle() { if(value && value!=INVALID_HANDLE_VALUE) CloseHandle(value); }
	handle(const handle&)= delete;
    handle& operator =(const handle&) =delete;
};

struct key {
    HKEY value= nullptr;
    explicit key(REGSAM access) {
	    auto rc=RegOpenKeyExW(HKEY_CURRENT_USER,regPath,0,access,&value);
if(rc!=ERROR_SUCCESS) throw std::runtime_error("cant get the steam registry key ("+std::to_string(rc)+") open steam and log into something at least once");
    }
    ~key() { if(value) RegCloseKey(value); }
};

[[noreturn]] void asddkjadsa(const std::string& text) {
	auto errr=GetLastError();
     std::string tip=errr==ERROR_ACCESS_DENIED ? " run it as admin on the same windows account" : "";
    throw std::runtime_error(text+" (windows err "+std::to_string(errr)+")"+tip);
}

void jklnjkkljs(LSTATUS rc,const char* text) {
    if(rc==ERROR_SUCCESS) return;
	SetLastError(static_cast<DWORD>(rc));
    asddkjadsa(text);
}

struct regValue {
std::wstring name;
    DWORD type=0;
	std::vector<BYTE> bytes;
    bool present=false;
};

regValue sadjhjkbasd(HKEY k,  const wchar_t* name) {
    regValue v;
    v.name=name;
DWORD n= 0;
    auto rc =RegQueryValueExW(k, name, nullptr, &v.type, nullptr, &n);
     if (rc==ERROR_FILE_NOT_FOUND) return v;
    jklnjkkljs(rc,"cant read the steam registry shit");
    if(n>1024*1024) throw std::runtime_error("registry value is fucking huge, 1mb max");
    v.bytes.resize(n);
    jklnjkkljs(RegQueryValueExW(k,name,nullptr,&v.type,v.bytes.data(),&n),"cant read the steam registry shit");
	v.bytes.resize(n);
    v.present = true;
return v;
}

bool dkjaljasasd(HKEY k,  const regValue& v) {
     auto rc = v.present ? RegSetValueExW(k, v.name.c_str(), 0, v.type, v.bytes.data(), static_cast<DWORD>(v.bytes.size()))
	    : RegDeleteValueW(k,v.name.c_str());
    return rc==ERROR_SUCCESS || (!v.present && rc==ERROR_FILE_NOT_FOUND);
}

std::string asddkjadsa(const regValue& a,  const regValue& b) {
    std::ostringstream s;
    s<<"Windows Registry Editor Version 5.00\r\n\r\n[HKEY_CURRENT_USER\\Software\\Valve\\Steam]\r\n";
	for (const auto* v:{&a,  &b}) {
        s<<'"'<<u8(v->name)<<"\"=";
        if(!v->present) { s<<"-\r\n"; continue; }
         s<<"hex("<<std::hex<<v->type<<"):";
        for(std::size_t i= 0;i<v->bytes.size();++i) {
            if (i) s<<',';
s<<std::setfill('0')<<std::setw(2)<<static_cast<int>(v->bytes[i]);
	    }
        s<<"\r\n";
    }
    return s.str();
  }

void dsajkljsad(const fs::path& file, const std::string& text) {
	handle h(CreateFileW(file.c_str(),GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,nullptr));
if(h.value==INVALID_HANDLE_VALUE) asddkjadsa("cant make the backup or temp file");
    DWORD done=0;
    if (text.size()>MAXDWORD || !WriteFile(h.value,text.data(),static_cast<DWORD>(text.size()),&done,nullptr) || done!=text.size())
        asddkjadsa("cant write the backup or temp file wtf");
    if(!FlushFileBuffers(h.value)) asddkjadsa("cant flush the backup or temp shit to disk");
}

void jklasdhjk(const fs::path& file, const std::string& text) {
    auto temp=file;
temp+=L".loader-"+std::to_wstring(GetCurrentProcessId())+L".tmp";
     try {
        dsajkljsad(temp,text);
        if(fs::exists(file)) {
	        if(!ReplaceFileW(file.c_str(),temp.c_str(),nullptr,0,nullptr,nullptr)) asddkjadsa("cant replace the steam config");
        } else if(!MoveFileExW(temp.c_str(),file.c_str(),MOVEFILE_WRITE_THROUGH)) asddkjadsa("cant put the new steam config there");
    } catch(...) {
        std::error_code ignored;
        fs::remove(temp,ignored);
throw;
    }
}

fs::path asdjkhljasd() {
    PWSTR p=nullptr;
    if(FAILED(SHGetKnownFolderPath(FOLDERID_LocalAppData,0,nullptr,&p))) throw std::runtime_error("where the fuck is local appdata");
    fs::path result(p);
    CoTaskMemFree(p);
return result;
}

fs::path basdsadjljas() {
    auto parent=asdjkhljasd()/L"SteamTokenLoader"/L"backups";
     fs::create_directories(parent);
    SYSTEMTIME t{};
	GetSystemTime(&t);
    wchar_t stamp[96]{};
swprintf_s(stamp,L"%04u%02u%02u-%02u%02u%02u-%03u-%lu",t.wYear,t.wMonth,t.wDay,t.wHour,t.wMinute,t.wSecond,t.wMilliseconds,GetCurrentProcessId());
    auto path = parent/stamp;
    handle token(nullptr);
    if(!OpenProcessToken(GetCurrentProcess(),TOKEN_QUERY,&token.value)) asddkjadsa("cant get ur windows user shit");
    DWORD n =0;
	GetTokenInformation(token.value,TokenUser,nullptr,0,&n);
    std::vector<BYTE> info(n);
     if(!GetTokenInformation(token.value,TokenUser,info.data(),n,&n)) asddkjadsa("cant get ur windows user shit");
    LPWSTR sid= nullptr;
if(!ConvertSidToStringSidW(reinterpret_cast<TOKEN_USER*>(info.data())->User.Sid,&sid)) asddkjadsa("cant get ur windows user shit");
    std::wstring dacl=L"D:P(A;OICI;FA;;;SY)(A;OICI;FA;;;"+std::wstring(sid)+L")";
    LocalFree(sid);
	PSECURITY_DESCRIPTOR descriptor=nullptr;
    if(!ConvertStringSecurityDescriptorToSecurityDescriptorW(dacl.c_str(),SDDL_REVISION_1,&descriptor,nullptr)) asddkjadsa("cant set the backup permissions");
    SECURITY_ATTRIBUTES security{sizeof(SECURITY_ATTRIBUTES),descriptor,FALSE};
    BOOL made=CreateDirectoryW(path.c_str(),  &security);
    auto errr = GetLastError();
    LocalFree(descriptor);
if (!made) { SetLastError(errr); asddkjadsa("cant make the backup folder"); }
	return path;
  }

bool dsaasdnjk(const fs::path& steam) {
    handle list(CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS,0));
    if(list.value==INVALID_HANDLE_VALUE) asddkjadsa("cant get the process list wtf");
    PROCESSENTRY32W e{};
	e.dwSize = sizeof(e);
if(!Process32FirstW(list.value,  &e)) {
        if(GetLastError()==ERROR_NO_MORE_FILES) return false;
         asddkjadsa("cant get the process list wtf");
      }
    do {
        if(_wcsicmp(e.szExeFile,L"steam.exe")!=0) continue;
	    handle process(OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION,  FALSE,  e.th32ProcessID));
        if (!process.value) {
            if(GetLastError()==ERROR_INVALID_PARAMETER) continue;
asddkjadsa("cant read the steam process shit");
        }
        std::wstring name(32768,L'\0');
        DWORD length =static_cast<DWORD>(name.size());
	    if(!QueryFullProcessImageNameW(process.value,0,name.data(),&length)) asddkjadsa("cant read the steam process shit");
        name.resize(length);
        std::error_code ec;
        if(fs::equivalent(fs::path(name), steam, ec)) return true;
        if(ec) throw std::runtime_error("cant figure out where ur running steam from");
} while(Process32NextW(list.value,  &e));
    if (GetLastError()!=ERROR_NO_MORE_FILES) asddkjadsa("cant get the process list wtf");
	return false;
}

void njkdsajkl(const fs::path& exe,const wchar_t* args) {
     std::wstring cmd=L"\""+exe.wstring()+L"\" "+args;
    STARTUPINFOW si{};
    si.cb= sizeof(si);
PROCESS_INFORMATION pi{};
    if(!CreateProcessW(exe.c_str(),cmd.data(),nullptr,nullptr,FALSE,0,nullptr,exe.parent_path().c_str(),&si,&pi)) asddkjadsa("cant open steam ur gonna have to do it urself");
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
}

void kljsjklhjk(const fs::path& exe) {
	if(!dsaasdnjk(exe)) return;
     std::cout<<"closing steam wait a sec\n";
njkdsajkl(exe,L"-shutdown");
    for(int jh =0; jh<60; ++jh) {
        if(!dsaasdnjk(exe)) return;
        Sleep(500);
    }
	throw std::runtime_error("steam hasnt closed in 30 seconds close it urself and try again");
}

void jklnjkkljs(const fs::path& p) {
handle h(CreateFileW(p.c_str(),  GENERIC_READ|GENERIC_WRITE,  FILE_SHARE_READ|FILE_SHARE_WRITE|FILE_SHARE_DELETE,  nullptr,  OPEN_EXISTING,  FILE_ATTRIBUTE_NORMAL,  nullptr));
     if(h.value==INVALID_HANDLE_VALUE) asddkjadsa("cant write to the steam config");
}

struct before {
    fs::path path;
    bool present;
    std::string text;
};

std::vector<before> hjkkljssadj(const std::vector<change>& files, const fs::path& backup) {
    std::vector<before> originals;
     std::string missing;
    for(const auto& item:files) {
        bool present = fs::exists(item.path);
        auto data=present ? asdjkhjk(item.path) : "";
        if(present) dsajkljsad(backup/item.path.filename(), data);
	    else missing+=u8(item.path.filename().wstring())+"\r\n";
originals.push_back({item.path,  present,  std::move(data)});
    }
    dsajkljsad(backup/L"absent-before.txt",missing);
    return originals;
}

bool ljasbasddkja(const std::vector<before>& originals,  std::size_t count) {
    bool okay=true;
    while(count>0) {
const auto& item =originals[--count];
        try {
            if(item.present) {
                if (asdjkhjk(item.path)!=item.text) jklasdhjk(item.path,  item.text);
	        }
            else if(fs::exists(item.path)) fs::remove(item.path);
        } catch(...) { okay=false; }
     }
    return okay;
}

void ljasbasddkja(const std::vector<change>& files,const fs::path& backup,HKEY reg=nullptr,const std::wstring& name=L"") {
    auto old = hjkkljssadj(files,  backup);
    regValue user, remember;
    if(reg) {
        user=sadjhjkbasd(reg,L"AutoLoginUser");
        remember=sadjhjkbasd(reg,L"RememberPassword");
        dsajkljsad(backup/L"registry-before.reg",asddkjadsa(user,remember));
}
    std::size_t count= 0;
    bool touchedRegistry =false;
    try {
        for(const auto& item:files) {
            ++count;
            jklasdhjk(item.path,  item.text);
	    }
        if(reg) {
touchedRegistry = true;
            jklnjkkljs(RegSetValueExW(reg,L"AutoLoginUser",0,REG_SZ,reinterpret_cast<const BYTE*>(name.c_str()),static_cast<DWORD>((name.size()+1)*sizeof(wchar_t))),"cant put the auto login name in the registry");
             DWORD one= 1;
            jklnjkkljs(RegSetValueExW(reg,L"RememberPassword",0,REG_DWORD,reinterpret_cast<const BYTE*>(&one),sizeof(one)),"cant put the remember password thing in the registry");
          }
	} catch(const std::exception& e) {
        bool okay=true;
        if(touchedRegistry) {
            bool a =dkjaljasasd(reg,user),b =dkjaljasasd(reg,remember);
okay=a && b;
        }
        okay=ljasbasddkja(old,count) && okay;
	    throw std::runtime_error(std::string(e.what())+(okay ? " put the old shit back, backup is here: " : " couldnt put all the old shit back, restore this backup: ")+u8(backup.wstring()));
     }
  }
}

std::string u8(const std::wstring& text) {
if(text.empty()) return {};
	int n=WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, text.data(), static_cast<int>(text.size()), nullptr, 0, nullptr, nullptr);
    if (!n) throw std::runtime_error("cant turn this windows text into utf8");
    std::string out(n,'\0');
    WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, text.data(), static_cast<int>(text.size()), out.data(), n, nullptr, nullptr);
    return out;
  }

std::wstring widen(const std::string& text) {
if(text.empty()) return {};
    int n =MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, text.data(), static_cast<int>(text.size()), nullptr, 0);
    if(!n) throw std::runtime_error("ur utf8 is fucked");
    std::wstring out(n,L'\0');
    MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, text.data(), static_cast<int>(text.size()), out.data(), n);
    return out;
}

fs::path sadjhjkbasd() {
key reg(KEY_QUERY_VALUE);
    DWORD size= 0;
    jklnjkkljs(RegGetValueW(reg.value,nullptr,L"SteamPath",RRF_RT_REG_SZ,nullptr,nullptr,&size),"cant find steam in the registry");
    if(size<sizeof(wchar_t) || size>65536) throw std::runtime_error("ur steam path is fucked");
	std::wstring value(size/sizeof(wchar_t),L'\0');
    jklnjkkljs(RegGetValueW(reg.value,nullptr,L"SteamPath",RRF_RT_REG_SZ,nullptr,value.data(),&size),"cant find steam in the registry");
    value.resize(wcslen(value.c_str()));
    fs::path path(value);
    if (!path.is_absolute() || !fs::is_regular_file(path/L"steam.exe")) throw std::runtime_error("cant find steam.exe open steam and log into something once first");
return path;
}

std::string asdjkhjk(const fs::path& path) {
    auto length=fs::file_size(path);
    if(length>32*1024*1024) throw std::runtime_error("config is fucking huge, 32mb max");
    std::ifstream f(path,  std::ios::binary);
    if (!f) throw std::runtime_error("cant open the config file");
    std::string text(static_cast<std::size_t>(length),'\0');
if(length && !f.read(text.data(),static_cast<std::streamsize>(length))) throw std::runtime_error("cant read the whole config file wtf");
    return text;
}

std::string dkjaljasasd(const std::string& token, const std::string& name) {
    DATA_BLOB input{static_cast<DWORD>(token.size()),reinterpret_cast<BYTE*>(const_cast<char*>(token.data()))};
    DATA_BLOB entropy{static_cast<DWORD>(name.size()),  reinterpret_cast<BYTE*>(const_cast<char*>(name.data()))};
	DATA_BLOB output{};
    if(!CryptProtectData(&input,nullptr,&entropy,nullptr,nullptr,CRYPTPROTECT_UI_FORBIDDEN,&output)) asddkjadsa("dpapi fucked up encrypting ur token");
std::string hex;
    hex.reserve(static_cast<std::size_t>(output.cbData)*2);
    constexpr char digits[]="0123456789abcdef";
    for (DWORD i=0;i<output.cbData;++i) {
        hex+=digits[output.pbData[i]>>4];
	    hex+=digits[output.pbData[i]&15];
      }
    LocalFree(output.pbData);
    return hex;
}

void akjsdhnjk(const std::vector<change>& files,const fs::path& backup) { ljasbasddkja(files,backup); }

result g(const account& a) {
    auto now= std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
    dsjakdjksajksadasd(a,  static_cast<std::int64_t>(now));
     auto steam=sadjhjkbasd();
    auto configPath=steam/L"config"/L"config.vdf";
auto usersPath=steam/L"config"/L"loginusers.vdf";
	if(!fs::is_regular_file(configPath) || !fs::is_regular_file(usersPath)) throw std::runtime_error("open steam and log into something at least once first");
    key reg(KEY_QUERY_VALUE|KEY_SET_VALUE);
    jklnjkkljs(configPath);
    jklnjkkljs(usersPath);
    auto local=asdjkhljasd()/L"Steam"/L"local.vdf";
    if(fs::exists(local)) jklnjkkljs(local);
    kljsjklhjk(steam/L"steam.exe");
	vdf config(asdjkhjk(configPath)),users(asdjkhjk(usersPath));
vdf cache(fs::exists(local) ? asdjkhjk(local) : "\"MachineUserConfigStore\"\n{\n}\n");
    if(!cache.has({"MachineUserConfigStore"})) throw std::runtime_error("local.vdf looks fucked so im not touching it");
    auto name=users.get({"users",a.id,"AccountName"});
    if(name.empty()) name =a.name.empty() ? a.id : a.name;
    if(!askjbhdhjkabsdhkbsadjkla(name)) throw std::runtime_error("saved account name has shit in it that i cant use");
    asddkjadsa(config,name,a.id);
	jklnjkkljs(users,  name,  a.id,  std::to_string(now));
    cache.set({"MachineUserConfigStore","Software","Valve","Steam","ConnectCache",ouadljsadlj(name)},dkjaljasasd(a.token,name));
    fs::create_directories(local.parent_path());
auto backup=basdsadjljas();
    std::cout<<"ur backups are here: "<<u8(backup.wstring())<<"\n";
     ljasbasddkja({{configPath,config.text()},{usersPath,users.text()},{local,cache.text()}},backup,reg.value,widen(name));
    result out{name,  backup,  {}};
	try { njkdsajkl(steam/L"steam.exe",L""); }
    catch(const std::exception& e) { out.launchError=e.what(); }
    return out;
}

bool hjkkljssadj() {
    DWORD mode=0;
	return GetConsoleMode(GetStdHandle(STD_INPUT_HANDLE),&mode)!=FALSE;
}

std::string njkdsajkl() {
    HANDLE in=GetStdHandle(STD_INPUT_HANDLE);
    DWORD mode = 0;
    bool console=GetConsoleMode(in,&mode)!=FALSE;
if(console && !SetConsoleMode(in,mode&~ENABLE_ECHO_INPUT)) asddkjadsa("cant hide ur paste in the console");
    struct reset {
        HANDLE in;
        DWORD mode;
        bool active;
        ~reset() { if(active) SetConsoleMode(in,mode); }
     } dsaj{in,  mode,  console};
	if (console) {
        std::wstring line;
wchar_t chunk[512];
        for(;;) {
            DWORD read =0;
            if(!ReadConsoleW(in,chunk,512,&read,nullptr) || !read) throw std::runtime_error("cant read ur paste try again");
            line.append(chunk, read);
	        if(line.size()>32768) throw std::runtime_error("what the fuck did u paste, 32kb max");
            if (line.find(L'\n')!=std::wstring::npos) break;
        }
         std::cout<<'\n';
return u8(line);
    }
    std::string line;
	for (char c;std::cin.get(c);) {
        if(c=='\n') break;
        if (line.size()>=32768) throw std::runtime_error("what the fuck did u paste, 32kb max");
        line+=c;
    }
    return line;
}
}
