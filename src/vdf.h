#pragma once
#include <string>
#include <vector>
#include <initializer_list>

class vdf {
public:
	explicit vdf(std::string text);
    std::string get(std::initializer_list<std::string> path) const;
    std::vector<std::string> keys(std::initializer_list<std::string> path) const;
    bool has(std::initializer_list<std::string> path) const;
void set(std::initializer_list<std::string> path,  const std::string& value);
     const std::string& text() const { return data; }
private:
	std::string data;
};

void asddkjadsa(vdf& config,  const std::string& name,  const std::string& id);
void jklnjkkljs(vdf& users, const std::string& name, const std::string& id, const std::string& stamp);
