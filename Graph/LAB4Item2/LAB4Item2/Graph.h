#ifndef GRAPH_H
#define GRAPH_H

#include <vector>
#include <queue>
#include <iostream>
#include <stdexcept>

class Graph {
private:
    size_t vertexCount;
    std::vector<std::vector<bool>> adjacencyMatrix;
    std::vector<int> indegree;
    std::vector<int> outdegree;

    // 检查顶点索引是否有效
    bool isValidVertex(size_t v) const { return v < vertexCount; }

public:
    // 构造函数
    explicit Graph(size_t vertexCount = 10);

    // 禁止拷贝构造和赋值（或实现深拷贝）
    Graph(const Graph&) = delete;
    Graph& operator=(const Graph&) = delete;

    // 添加边
    void addEdge(size_t v1, size_t v2);

    // 删除边
    void removeEdge(size_t v1, size_t v2);

    // 检查边是否存在
    bool edgeExists(size_t v1, size_t v2) const;

    // 打印邻接矩阵
    void printMatrix() const;

    // 打印顶点度信息
    void printDegrees() const;

    // 拓扑排序
    std::vector<size_t> topologicalSort() const;

    // 获取顶点数
    size_t getVertexCount() const { return vertexCount; }
};

#endif