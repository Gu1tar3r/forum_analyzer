#ifndef FILTER_H
#define FILTER_H

#include <string>
#include <vector>
#include <utility>

std::pair<bool, std::string> filterText(
    const std::string& text,
    const std::vector<std::string>& sensitiveWords
);

#endif // FILTER_H