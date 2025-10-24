#include <fstream>
#include <sstream>
#include <string>
#include <iostream>

namespace utils {
inline std::string readfile(std::string name) {
    std::ifstream file(name);
    if (!file) return "";

    std::stringstream buffer;
    buffer << file.rdbuf(); // read entire file
    return buffer.str();
}
}
