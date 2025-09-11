#ifndef GRAPHOFLIST_H
#define GRAPHOFLIST_H

#include <vector>
#include <list>
#include <queue>
#include <unordered_set>
#include <algorithm>

class GraphOfList {
private:
    int vertexCount; // 顶点数量
    std::vector<std::vector<int>> adjacencyList; // 邻接链表

    bool addEdgeIfValid(int v1, int v2);
    void BFS(int start, std::vector<bool>& visited);
    void DFS(int start, std::vector<bool>& visited);

public:
    GraphOfList();
    explicit GraphOfList(int vertexCount);

    // 添加边
    bool addEdge(int v1, int v2);

    // 删除边
    bool removeEdge(int v1, int v2);

    // 打印图
    void print() const;

    // 遍历
    void BFSTraversal();
    void DFSTraversal();

    // 获取顶点数
    int getVertexCount() const { return vertexCount; }

    // 检查边是否存在
    bool edgeExists(int v1, int v2) const;
};

#endif