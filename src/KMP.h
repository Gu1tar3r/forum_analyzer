#ifndef KMP_H
#define KMP_H

#include <string>
#include <vector>

std::vector<int> computeNext(const std::string& pattern);
int kmpSearch(const std::string& text, const std::string& pattern);

#endif // KMP_H