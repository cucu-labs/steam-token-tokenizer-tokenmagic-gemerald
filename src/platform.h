#pragma once
#include "token.h"
#include <filesystem>
#include <string>
#include <vector>
#include <utility>

namespace dsajkh {
struct result {
    std::string name;
    std::filesystem::path backup;
std::string launchError;
};

struct change {
    std::filesystem::path path;
    std::string text;
};

std::string u8(const std::wstring& text);
std::wstring widen(const std::string& text);
std::filesystem::path sadjhjkbasd();
std::string asdjkhjk(const std::filesystem::path& path);
std::string dkjaljasasd(const std::string& token,  const std::string& name);
void akjsdhnjk(const std::vector<change>& files, const std::filesystem::path& backup);
result g(const account& a);
std::string njkdsajkl();
bool hjkkljssadj();
}
