#pragma once
#include "common.h"

#include <algorithm>
#include <cctype>
#include <string>
#include <vector>

inline std::string sortKeyName(const std::string& s) {
    std::string out = s;
    for (char& ch : out)
        ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
    return out;
}

inline bool assetNameLess(const Asset* a, const Asset* b) {
    std::string na = sortKeyName(a->name);
    std::string nb = sortKeyName(b->name);
    if (na != nb) return na < nb;
    return a->id < b->id;
}

inline void sortByName(std::vector<Asset*>& list) {
    std::sort(list.begin(), list.end(), assetNameLess);
}
