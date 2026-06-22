#ifndef PAGERANK_H
#define PAGERANK_H

#include <unordered_map>
#include <vector>

std::unordered_map<int, double> pageRank(
    const std::unordered_map<int, std::vector<int>>& rev_graph,
    const std::unordered_map<int, int>& out_degree,
    int n,
    double damping = 0.85,
    int maxIter = 100,
    double tol = 1e-8
);

#endif // PAGERANK_H