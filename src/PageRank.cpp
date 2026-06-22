#include "PageRank.h"
#include <cmath>
#include <algorithm>

std::unordered_map<int, double> pageRank(
    const std::unordered_map<int, std::vector<int>>& rev_graph,
    const std::unordered_map<int, int>& out_degree,
    int n,
    double damping,
    int maxIter,
    double tol
) {
    // 初始化 PR 值
    std::unordered_map<int, double> pr, new_pr;
    for (const auto& p : rev_graph) pr[p.first] = 1.0 / n;
    
    // 识别悬挂节点（出度为 0）
    std::vector<int> dangling_nodes;
    for (const auto& p : out_degree) {
        if (p.second == 0) dangling_nodes.push_back(p.first);
    }
    
    for (int iter = 0; iter < maxIter; ++iter) {
        double sink_sum = 0.0;
        for (int v : dangling_nodes) sink_sum += pr[v];
        
        for (const auto& p : rev_graph) {
            int v = p.first;
            double incoming = 0.0;
            for (int u : p.second) {
                incoming += pr[u] / out_degree.at(u);
            }
            new_pr[v] = (1 - damping) / n + 
                        damping * (incoming + sink_sum / n);
        }
        
        double diff = 0.0;
        for (const auto& p : new_pr) {
            diff += std::fabs(p.second - pr[p.first]);
        }
        pr.swap(new_pr);
        if (diff < tol) break;
    }
    return pr;
}