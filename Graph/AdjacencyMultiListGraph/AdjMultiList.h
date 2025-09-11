#pragma once
#include <iostream>
#include <vector>
#include <unordered_set>
#include<string>
#include<queue>
using namespace std;
struct EdgeNode {
    int vertex1;        // 边的第一个顶点索引
    int vertex2;        // 边的第二个顶点索引
    EdgeNode* link1;    // 指向依附于vertex1的下一条边
    EdgeNode* link2;    // 指向依附于vertex2的下一条边
    int weight;        
    bool marked;        

    EdgeNode(int v1, int v2, int w = 0)
        : vertex1(v1), vertex2(v2), link1(nullptr), link2(nullptr),
        weight(w), marked(false) {}
};

struct VertexNode {
    char data;          // 顶点数据
    EdgeNode* firstEdge;// 指向第一条依附于该顶点的边
    bool active;
    VertexNode(char d) : data(d), firstEdge(nullptr) {}
};


class AdjacencyMultiListGraph {
private:
    vector<VertexNode*> vertices;  // 存储所有顶点
    unordered_set<string> edgeSet; // 用于快速检查边是否存在


public:
    void addVertex(char data);
    int getVertexIndex(char data);
    void addEdge(char v1, char v2, int weight = 0);
    void removeEdge(char v1, char v2);
    void removeVertex(char data);
    void printGraph();
    void DFS();
    void BFS();
    EdgeNode* findEdge(int i, int j);
    ~AdjacencyMultiListGraph();

private:
    void DFSUtil(int v, vector<bool>& visited);
    void resetEdgeMarks();
};