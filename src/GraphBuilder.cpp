#include "GraphBuilder.h"

void buildGraph(
    const std::vector<Comment>& comments,
    std::unordered_map<int, std::vector<int>>& graph,
    std::unordered_map<int, std::vector<int>>& rev_graph,
    std::unordered_map<int, int>& out_degree
) {
    // 初始化所有节点
    for (const auto& c : comments) {
        graph[c.id] = {};
        rev_graph[c.id] = {};
        out_degree[c.id] = 0;
    }
    // 建立边：parent_id -> id
    for (const auto& c : comments) {
        if (c.parent_id != -1 && graph.find(c.parent_id) != graph.end()) {
            graph[c.parent_id].push_back(c.id);
            rev_graph[c.id].push_back(c.parent_id);
            out_degree[c.parent_id]++;
        }
    }
}