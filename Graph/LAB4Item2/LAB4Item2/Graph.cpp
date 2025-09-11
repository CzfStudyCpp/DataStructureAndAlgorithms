#include "Graph.h"

Graph::Graph(size_t count)
    : vertexCount(count),
    adjacencyMatrix(count, std::vector<bool>(count, false)),
    indegree(count, 0),
    outdegree(count, 0) {}

void Graph::addEdge(size_t v1, size_t v2) {
    if (!isValidVertex(v1) || !isValidVertex(v2)) {
        throw std::out_of_range("顶点索引无效");
    }

    if (adjacencyMatrix[v1][v2]) {
        throw std::runtime_error("边已存在");
    }

    adjacencyMatrix[v1][v2] = true;
    outdegree[v1]++;
    indegree[v2]++;
}

void Graph::removeEdge(size_t v1, size_t v2) {
    if (!isValidVertex(v1) || !isValidVertex(v2)) {
        throw std::out_of_range("顶点索引无效");
    }

    if (!adjacencyMatrix[v1][v2]) {
        throw std::runtime_error("边不存在");
    }

    adjacencyMatrix[v1][v2] = false;
    outdegree[v1]--;
    indegree[v2]--;
}

bool Graph::edgeExists(size_t v1, size_t v2) const {
    return isValidVertex(v1) && isValidVertex(v2) && adjacencyMatrix[v1][v2];
}

void Graph::printMatrix() const {
    std::cout << "邻接矩阵 (" << vertexCount << " 个顶点):\n";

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

void Graph::printDegrees() const {
    std::cout << "顶点度信息:\n";
    for (size_t i = 0; i < vertexCount; ++i) {
        std::cout << "顶点 " << i << ": 入度=" << indegree[i]
            << ", 出度=" << outdegree[i] << "\n";
    }
}

std::vector<size_t> Graph::topologicalSort() const {
    std::vector<int> tempIndegree = indegree; // 复制入度
    std::queue<size_t> q;
    std::vector<size_t> result;

    // 初始化队列（入度为0的顶点）
    for (size_t i = 0; i < vertexCount; ++i) {
        if (tempIndegree[i] == 0) {
            q.push(i);
        }
    }

    // 拓扑排序
    while (!q.empty()) {
        size_t current = q.front();
        q.pop();
        result.push_back(current);

        // 减少所有邻接点的入度
        for (size_t neighbor = 0; neighbor < vertexCount; ++neighbor) {
            if (adjacencyMatrix[current][neighbor]) {
                if (--tempIndegree[neighbor] == 0) {
                    q.push(neighbor);
                }
            }
        }
    }

    // 检查是否有环
    if (result.size() != vertexCount) {
       std::cerr<<"图中存在环，无法完成拓扑排序"<<std::endl;
    }

    return result;
}