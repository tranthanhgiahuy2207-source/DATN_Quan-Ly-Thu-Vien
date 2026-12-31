#ifndef LIBRARY_GRAPH_H
#define LIBRARY_GRAPH_H

#include <algorithm>
#include <cstddef>
#include <queue>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

// Đồ thị vô hướng biểu diễn bằng danh sách kề. Đỉnh là ISBN của sách.
// Cạnh nối hai sách cùng thể loại. Hỗ trợ duyệt BFS và DFS để gợi ý sách.
class Graph {
    std::unordered_map<std::string, std::vector<std::string>> adj_;
    size_t edges_ = 0;

public:
    void addVertex(const std::string& v) { adj_.emplace(v, std::vector<std::string>{}); }

    void addEdge(const std::string& u, const std::string& v) {
        if (u == v) return;
        addVertex(u);
        addVertex(v);
        auto& au = adj_[u];
        if (std::find(au.begin(), au.end(), v) != au.end()) return;
        au.push_back(v);
        adj_[v].push_back(u);
        ++edges_;
    }

    void removeVertex(const std::string& v) {
        auto it = adj_.find(v);
        if (it == adj_.end()) return;
        for (const auto& nb : it->second) {
            auto& an = adj_[nb];
            an.erase(std::remove(an.begin(), an.end(), v), an.end());
            --edges_;
        }
        adj_.erase(v);
    }

    bool hasVertex(const std::string& v) const { return adj_.count(v) > 0; }
    size_t vertexCount() const { return adj_.size(); }
    size_t edgeCount() const { return edges_; }

    // BFS từ start, trả về tối đa maxResults đỉnh (không tính start) theo thứ tự duyệt.
    std::vector<std::string> bfs(const std::string& start, size_t maxResults) const {
        std::vector<std::string> order;
        if (!hasVertex(start) || maxResults == 0) return order;
        std::unordered_set<std::string> visited{start};
        std::queue<std::string> q;
        q.push(start);
        while (!q.empty() && order.size() < maxResults) {
            std::string u = q.front();
            q.pop();
            if (u != start) order.push_back(u);
            for (const auto& v : adj_.at(u))
                if (visited.insert(v).second) q.push(v);
        }
        return order;
    }

    // DFS (dùng ngăn xếp) từ start, trả về tối đa maxResults đỉnh.
    std::vector<std::string> dfs(const std::string& start, size_t maxResults) const {
        std::vector<std::string> order;
        if (!hasVertex(start) || maxResults == 0) return order;
        std::unordered_set<std::string> visited;
        std::vector<std::string> stack{start};
        while (!stack.empty() && order.size() < maxResults) {
            std::string u = stack.back();
            stack.pop_back();
            if (!visited.insert(u).second) continue;
            if (u != start) order.push_back(u);
            const auto& nb = adj_.at(u);
            for (auto it = nb.rbegin(); it != nb.rend(); ++it)
                if (!visited.count(*it)) stack.push_back(*it);
        }
        return order;
    }
};

#endif
