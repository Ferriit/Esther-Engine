#include <fstream>
#include <sstream>
#include <string>
#include <iostream>

namespace utils {

inline std::string readfile(const std::string& path) {
    std::ifstream file(path, std::ios::in | std::ios::binary);
    if (!file) {
        std::cerr << "Error: could not open file '" << path << "'\n";
        return "";
    }

    std::ostringstream contents;
    contents << file.rdbuf();
    file.close();

    std::string result = contents.str();
    if (result.empty()) {
        std::cerr << "Warning: file '" << path << "' is empty\n";
    }
    return result;
}

}
