#include"OrtListGraph.h"

#include<iostream>


int main() {
    OrtListGraph graph;

    graph.addVertex('A'); // 0
    graph.addVertex('B'); // 1
    graph.addVertex('C'); // 2

    graph.addEdge(0, 1); // 添加 A→B
    graph.addEdge(0, 1); // 再次添加 A→B（将触发错误）
    graph.addEdge(1, 2); // 添加 B→C

    graph.printGraph();

    return 0;
}