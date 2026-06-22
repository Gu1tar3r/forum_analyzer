#ifndef GRAPHBUILDER_H
#define GRAPHBUILDER_H

#include <vector>
#include <unordered_map>
#include "Comment.h"

void buildGraph(
    const std::vector<Comment>& comments,
    std::unordered_map<int, std::vector<int>>& graph,
    std::unordered_map<int, std::vector<int>>& rev_graph,
    std::unordered_map<int, int>& out_degree
);

#endif // GRAPHBUILDER_H