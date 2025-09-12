#ifndef GRAPH_H
#define GRAPH_H

#include <vector>
#include <queue>
#include <string>
#include <unordered_map>
#include <limits>
#include <stdexcept>
#include <functional>
#include<set>

#include <iomanip> 

class Graph {
private:

    // 边结构（用于Kruskal算法）
    struct Edge {
        int u; // 顶点u索引
        int v; // 顶点v索引
        int weight; // 权重

        Edge(int u, int v, int w) : u(u), v(v), weight(w) {}

        // 用于排序
        bool operator<(const Edge& other) const {
            return weight < other.weight;
        }
    };
    // 顶点结构
    struct Vertex {
        std::string name;
        std::vector<std::pair<int, int>> adjacencies; // (邻接顶点索引, 权重)
        int dist = std::numeric_limits<int>::max();
        int path = -1; // 前驱顶点索引

        Vertex(const std::string& n) : name(n) {}
    };

    std::vector<Vertex> vertices;
    std::unordered_map<std::string, int> vertexMap; // 顶点名到索引的映射

    // Floyd算法相关
    std::vector<std::vector<int>> distMatrix; // 所有顶点对的最短距离
    std::vector<std::vector<int>> nextMatrix; // 路径重建矩阵

    // Floyd算法实现
    void floydWarshall();

    // Dijkstra算法实现
    void dijkstra(int startIndex);


    // Prim算法实现
    void prim(int startIndex);

    // Kruskal算法实现
    std::vector<Edge> kruskal();
    // 查找顶点索引
    int findVertexIndex(const std::string& name) const;

    // 并查集相关函数
    int findSet(std::vector<int>& parent, int i);
    void unionSet(std::vector<int>& parent, std::vector<int>& rank, int x, int y);

    // 重建路径
    std::vector<int> reconstructPath(int u, int v) const;
public:

 
    Graph() = default;


    explicit Graph(const std::vector<std::string>& names) {
        for (const auto& name : names) {
            addVertex(name);
        }
    }

    // 添加顶点
    void addVertex(const std::string& name);

    // 添加边
    void addEdge(const std::string& from, const std::string& to, int weight);

    // 添加无向边（双向边）
    void addUndirectedEdge(const std::string& v1, const std::string& v2, int weight);

    // 计算最短路径
    void calculateShortestPaths(const std::string& start);

    // 计算最小生成树
    void calculateMST(const std::string& start);

    // 计算最小生成树（Kruskal算法）
    void calculateMSTKruskal();

    // 计算所有顶点对最短路径（Floyd-Warshall）
    void calculateAllPairsShortestPaths();

    // 打印最短路径
    void printShortestPath(const std::string& end) const;

    // 打印所有最短路径
    void printAllShortestPaths() const;

    // 打印最小生成树
    void printMST() const;

    // 打印最小生成树（Kruskal算法结果）
    void printKruskalMST(const std::vector<Edge>& mstEdges) const;

    // 打印所有顶点对最短路径
    void printAllPairsShortestPaths() const;

    // 打印特定顶点对最短路径
    void printPathBetween(const std::string& from, const std::string& to) const;
};

#endif