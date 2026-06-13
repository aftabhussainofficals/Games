#include "StringUtils.h"

string padRight(const string& s, int width, char fill) {
    if ((int)s.size() >= width) return s;
    return s + string(width - s.size(), fill);
}

string padLeft(const string& s, int width, char fill) {
    if ((int)s.size() >= width) return s;
    return string(width - s.size(), fill) + s;
}

string truncate(const string& s, int maxLen) {
    if ((int)s.size() <= maxLen) return s;
    return s.substr(0, maxLen);
}
