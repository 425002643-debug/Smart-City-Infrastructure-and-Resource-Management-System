#pragma once

#include <algorithm>
#include <queue>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

class RouteGraph {
private:
    // Adjacency list: node -> list of adjacent neighbors
    std::unordered_map<std::string, std::vector<std::string>> adj_;

public:
    void addNode(const std::string& node) {
        if (adj_.find(node) == adj_.end()) {
            adj_[node] = {};
        }
    }

    // Set directed = false for two-way links, or true for one-way links
    void addEdge(const std::string& u, const std::string& v, bool directed = false) {
        addNode(u);
        addNode(v);
        adj_[u].push_back(v);
        if (!directed) {
            adj_[v].push_back(u);
        }
    }

    bool hasNode(const std::string& node) const {
        return adj_.find(node) != adj_.end();
    }

    // Returns shortest path from start to goal by number of links (edges).
    // Returns an empty vector if no path exists.
    std::vector<std::string> shortestPathBFS(const std::string& start, const std::string& goal)
        const {
        if (adj_.find(start) == adj_.end() || adj_.find(goal) == adj_.end()) {
            return {};
        }
        if (start == goal) {
            return {start};
        }

        std::queue<std::string> q;
        std::unordered_set<std::string> visited;
        std::unordered_map<std::string, std::string> parent;

        visited.insert(start);
        q.push(start);

        bool found = false;
        while (!q.empty()) {
            std::string current = q.front();
            q.pop();

            if (current == goal) {
                found = true;
                break;
            }

            auto it = adj_.find(current);
            if (it == adj_.end()) continue;

            for (const std::string& neighbor : it->second) {
                if (visited.find(neighbor) == visited.end()) {
                    visited.insert(neighbor);
                    parent[neighbor] = current;
                    q.push(neighbor);
                }
            }
        }

        if (!found) {
            return {};
        }

        std::vector<std::string> path;
        for (std::string at = goal; ; at = parent[at]) {
            path.push_back(at);
            if (at == start) break;
        }
        std::reverse(path.begin(), path.end());
        return path;
    }
};
