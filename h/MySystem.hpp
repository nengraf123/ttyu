#pragma once
#include <cstdio>
#include <string>

inline std::string Nsystem(const char* cmd) {
    FILE* fp = popen(cmd, "r");
    if (!fp) return {};

    char buffer[256];
    std::string result;
    while (fgets(buffer, sizeof(buffer), fp)) {
        result += buffer;
    }
    pclose(fp);

    while (!result.empty() && (result.back() == '\n' || result.back() == '\r'))
        result.pop_back();
    return result;
}

inline int NsystemInt(const char* cmd) {
    std::string output = Nsystem(cmd);
    try {
        return std::stoi(output);
    } catch (...) {
        return 0;
    }
}
