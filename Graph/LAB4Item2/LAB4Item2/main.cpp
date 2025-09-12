#include "Graph.h"
#include <iostream>

int main() {
    // 创建有7个顶点的图
    Graph graph(9);

    // 添加边（任务依赖关系）
    graph.addEdge(0, 1);
    graph.addEdge(0, 2);
    graph.addEdge(1, 3);
    graph.addEdge(1, 4);
    graph.addEdge(2, 5);
    graph.addEdge(3, 6);
    graph.addEdge(4, 7);
    graph.addEdge(5, 8);

    // 打印邻接信息
    graph.printAdjacency();

    // 打印度信息
    graph.printDegrees();

    // BFS拓扑排序
    std::cout << "\nBFS拓扑排序: ";
    auto bfsTopo = graph.topologicalSortBFS();
    for (auto v : bfsTopo) {
        std::cout << v << " ";
    }

    // DFS拓扑排序
    std::cout << "\nDFS拓扑排序: ";
    auto dfsTopo = graph.topologicalSortDFS();
    for (auto v : dfsTopo) {
        std::cout << v << " ";
    }

    // BFS逆拓扑排序
    std::cout << "\nBFS逆拓扑排序: ";
    auto bfsInverse = graph.inverseTopologicalSortBFS();
    for (auto v : bfsInverse) {
        std::cout << v << " ";
    }

    // DFS逆拓扑排序
    std::cout << "\nDFS逆拓扑排序: ";
    auto dfsInverse = graph.inverseTopologicalSortDFS();
    for (auto v : dfsInverse) {
        std::cout << v << " ";
    }

    return 0;
}