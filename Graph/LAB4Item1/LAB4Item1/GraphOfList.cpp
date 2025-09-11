#include "GraphOfList.h"
#include <iostream>

GraphOfList::GraphOfList() : vertexCount(10), adjacencyList(10) {}

GraphOfList::GraphOfList(int count) : vertexCount(count), adjacencyList(count) {}

bool GraphOfList::addEdgeIfValid(int v1, int v2) {
    // 检查顶点索引是否有效
    if (v1 < 0 || v1 >= vertexCount || v2 < 0 || v2 >= vertexCount) {
        std::cerr << "错误: 顶点索引 " << v1 << " 或 " << v2 << " 无效\n";
        return false;
    }

    // 检查边是否已存在
    if (edgeExists(v1, v2)) {
        std::cerr << "警告: 边 " << v1 << "->" << v2 << " 已存在\n";
        return false;
    }

    return true;
}

bool GraphOfList::addEdge(int v1, int v2) {
    if (!addEdgeIfValid(v1, v2)) return false;

    adjacencyList[v1].push_back(v2);
    return true;
}

bool GraphOfList::removeEdge(int v1, int v2) {
    if (!addEdgeIfValid(v1, v2)) return false;

    auto& list = adjacencyList[v1];
    auto it = std::find(list.begin(), list.end(), v2);

    if (it == list.end()) {
        std::cerr << "错误: 边 " << v1 << "->" << v2 << " 不存在\n";
        return false;
    }

    list.erase(it);
    return true;
}

bool GraphOfList::edgeExists(int v1, int v2) const {
    if (v1 < 0 || v1 >= vertexCount || v2 < 0 || v2 >= vertexCount)
        return false;

    const auto& list = adjacencyList[v1];
    return std::find(list.begin(), list.end(), v2) != list.end();
}

void GraphOfList::print() const {
    std::cout << "有向图的邻接链表 (" << vertexCount << " 个顶点):\n";
    for (int i = 0; i < vertexCount; ++i) {
        std::cout << i << " -> ";

        // 使用集合去重并排序
        std::unordered_set<int> uniqueNeighbors;
        for (int neighbor : adjacencyList[i]) {
            uniqueNeighbors.insert(neighbor);
        }

        // 转换为有序列表
        std::vector<int> sorted(uniqueNeighbors.begin(), uniqueNeighbors.end());
        std::sort(sorted.begin(), sorted.end());

        for (int neighbor : sorted) {
            std::cout << neighbor << " ";
        }
        std::cout << "\n";
    }
}

void GraphOfList::BFS(int start, std::vector<bool>& visited) {
    std::queue<int> q;
    q.push(start);
    visited[start] = true;

    while (!q.empty()) {
        int current = q.front();
        q.pop();
        std::cout << current << " ";

        // 使用范围for循环提高效率
        for (int neighbor : adjacencyList[current]) {
            if (!visited[neighbor]) {
                visited[neighbor] = true;
                q.push(neighbor);
            }
        }
    }
}

void GraphOfList::BFSTraversal() {
    std::cout << "广度优先遍历:\n";
    std::vector<bool> visited(vertexCount, false);

    for (int i = 0; i < vertexCount; ++i) {
        if (!visited[i]) {
            BFS(i, visited);
        }
    }
    std::cout << "\n";
}

void GraphOfList::DFS(int start, std::vector<bool>& visited) {
    visited[start] = true;
    std::cout << start << " ";

    for (int neighbor : adjacencyList[start]) {
        if (!visited[neighbor]) {
            DFS(neighbor, visited);
        }
    }
}

void GraphOfList::DFSTraversal() {
    std::cout << "深度优先遍历:\n";
    std::vector<bool> visited(vertexCount, false);

    for (int i = 0; i < vertexCount; ++i) {
        if (!visited[i]) {
            DFS(i, visited);
        }
    }
    std::cout << "\n";
}