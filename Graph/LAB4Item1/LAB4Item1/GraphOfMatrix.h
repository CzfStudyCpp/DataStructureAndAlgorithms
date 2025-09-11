#ifndef GRAPHOFMATRIX_H
#define GRAPHOFMATRIX_H

#include <vector>
#include <queue>
#include <iostream>

class GraphOfMatrix {
private:
    size_t vertexCount;
    std::vector<std::vector<bool>> adjacencyMatrix;

    void BFS(size_t start, std::vector<bool>& visited);
    void DFS(size_t start, std::vector<bool>& visited);


    bool isValidVertex(size_t v) const { return v < vertexCount; }

public:
  
    explicit GraphOfMatrix(size_t vertexCount = 10);

    // 禁止拷贝构造和赋值
    GraphOfMatrix(const GraphOfMatrix&) = delete;
    GraphOfMatrix& operator=(const GraphOfMatrix&) = delete;


    bool addEdge(size_t v1, size_t v2);


    bool removeEdge(size_t v1, size_t v2);


    bool edgeExists(size_t v1, size_t v2) const;


    void print() const;


    void BFSTraversal();
    void DFSTraversal();


    size_t getVertexCount() const { return vertexCount; }
};

#endif