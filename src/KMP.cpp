#include "KMP.h"

std::vector<int> computeNext(const std::string& pattern) {
    int m = pattern.size();
    std::vector<int> next(m, 0);
    next[0] = -1;
    int i = 0, j = -1;
    while (i < m - 1) {
        if (j == -1 || pattern[i] == pattern[j]) {
            ++i; ++j;
            next[i] = j;
        } else {
            j = next[j];
        }
    }
    return next;
}

int kmpSearch(const std::string& text, const std::string& pattern) {
    int n = text.size(), m = pattern.size();
    if (m == 0 || m > n) return -1;
    auto next = computeNext(pattern);
    int i = 0, j = 0;
    while (i < n && j < m) {
        if (j == -1 || text[i] == pattern[j]) {
            ++i; ++j;
        } else {
            j = next[j];
        }
    }
    return (j == m) ? i - m : -1;
}