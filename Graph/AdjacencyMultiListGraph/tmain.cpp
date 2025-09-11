#include "AdjMultiList.h"

int main() {
    AdjacencyMultiListGraph graph;

    // 添加顶点
    graph.addVertex('A'); // 0
    graph.addVertex('B'); // 1
    graph.addVertex('C'); // 2
    graph.addVertex('D'); // 3
    graph.addVertex('E'); // 4

    // 添加边
    graph.addEdge('A', 'B', 5); // A-B
    graph.addEdge('A', 'C');    // A-C
    graph.addEdge('B', 'D');    // B-D
    graph.addEdge('C', 'D');    // C-D
    graph.addEdge('D', 'E');    // D-E

    // 打印图结构
    cout << "初始图结构：" << endl;
    graph.printGraph();

    // 执行遍历
    graph.DFS();
    graph.BFS();

    // 删除边
    cout << "\n删除边 B-D" << endl;
    graph.removeEdge('B', 'D');
    graph.printGraph();

    // 删除顶点
    cout << "\n删除顶点 C" << endl;
    graph.removeVertex('C');
    graph.printGraph();

    // 再次执行遍历
    graph.DFS();
    graph.BFS();

    return 0;
}