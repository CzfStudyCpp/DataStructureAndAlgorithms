#include "GraphOfMatrix.h"

GraphOfMatrix::GraphOfMatrix(size_t count)
    : vertexCount(count), adjacencyMatrix(count, std::vector<bool>(count, false)) {}

bool GraphOfMatrix::addEdge(size_t v1, size_t v2) {
    if (!isValidVertex(v1) || !isValidVertex(v2)) {
        std::cerr << "错误: 顶点索引 " << v1 << " 或 " << v2 << " 无效\n";
        return false;
    }

    if (adjacencyMatrix[v1][v2]) {
        std::cerr << "警告: 边 " << v1 << "->" << v2 << " 已存在\n";
        return false;
    }

    adjacencyMatrix[v1][v2] = true;
    return true;
}

bool GraphOfMatrix::removeEdge(size_t v1, size_t v2) {
    if (!isValidVertex(v1) || !isValidVertex(v2)) {
        std::cerr << "错误: 顶点索引 " << v1 << " 或 " << v2 << " 无效\n";
        return false;
    }

    if (!adjacencyMatrix[v1][v2]) {
        std::cerr << "错误: 边 " << v1 << "->" << v2 << " 不存在\n";
        return false;
    }

    adjacencyMatrix[v1][v2] = false;
    return true;
}

bool GraphOfMatrix::edgeExists(size_t v1, size_t v2) const {
    return isValidVertex(v1) && isValidVertex(v2) && adjacencyMatrix[v1][v2];
}

void GraphOfMatrix::print() const {
    std::cout << "有向图的邻接矩阵 (" << vertexCount << " 个顶点):\n";

    // 打印列标题
    std::cout << "   ";
    for (size_t i = 0; i < vertexCount; ++i) {
        std::cout << i << " ";
    }
    std::cout << "\n";

    // 打印矩阵内容
    for (size_t i = 0; i < vertexCount; ++i) {
        std::cout << i << ": ";
        for (size_t j = 0; j < vertexCount; ++j) {
            std::cout << (adjacencyMatrix[i][j] ? "1" : "0") << " ";
        }
        std::cout << "\n";
    }
}

void GraphOfMatrix::BFS(size_t start, std::vector<bool>& visited) {
    std::queue<size_t> q;
    q.push(start);
    visited[start] = true;

    while (!q.empty()) {
        size_t current = q.front();
        q.pop();
        std::cout << current << " ";

        // 检查当前顶点的邻接点
        for (size_t neighbor = 0; neighbor < vertexCount; ++neighbor) {
            if (adjacencyMatrix[current][neighbor] && !visited[neighbor]) {
                visited[neighbor] = true;
                q.push(neighbor);
            }
        }
    }
}

void GraphOfMatrix::BFSTraversal() {
    std::cout << "广度优先遍历:\n";
    std::vector<bool> visited(vertexCount, false);

    for (size_t i = 0; i < vertexCount; ++i) {
        if (!visited[i]) {
            BFS(i, visited);
        }
    }
    std::cout << "\n";
}

void GraphOfMatrix::DFS(size_t start, std::vector<bool>& visited) {
    visited[start] = true;
    std::cout << start << " ";

    // 检查当前顶点的邻接点
    for (size_t neighbor = 0; neighbor < vertexCount; ++neighbor) {
        if (adjacencyMatrix[start][neighbor] && !visited[neighbor]) {
            DFS(neighbor, visited);
        }
    }
}

void GraphOfMatrix::DFSTraversal() {
    std::cout << "深度优先遍历:\n";
    std::vector<bool> visited(vertexCount, false);

    for (size_t i = 0; i < vertexCount; ++i) {
        if (!visited[i]) {
            DFS(i, visited);
        }
    }
    std::cout << "\n";
}