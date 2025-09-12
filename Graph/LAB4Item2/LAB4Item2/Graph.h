#ifndef GRAPH_H
#define GRAPH_H

#include <vector>
#include <queue>
#include <iostream>
#include <stdexcept>
#include <stack>
#include <algorithm>

class Graph {
private:
    struct Vertex {
        std::vector<size_t> predecessors; 
        std::vector<size_t> successors;    
        int indegree = 0;
        int outdegree = 0;
    };

    size_t vertexCount;
    std::vector<Vertex> vertices; 


    bool isValidVertex(size_t v) const { return v < vertexCount; }

    // DFSÍØÆËÅÅĞò¸¨Öúº¯Êı
    void dfsTopo(size_t v, std::vector<bool>& visited, std::vector<bool>& recStack,
        std::vector<size_t>& result) const;

    // DFSÄæÍØÆËÅÅĞò¸¨Öúº¯Êı
    void dfsInverseTopo(size_t v, std::vector<bool>& visited,
        std::vector<size_t>& result) const;

public:

    explicit Graph(size_t vertexCount = 10);

    // Ìí¼Ó±ß
    void addEdge(size_t v1, size_t v2);

    // É¾³ı±ß
    void removeEdge(size_t v1, size_t v2);

    // ¼ì²é±ßÊÇ·ñ´æÔÚ
    bool edgeExists(size_t v1, size_t v2) const;

    // ´òÓ¡ÁÚ½ÓĞÅÏ¢
    void printAdjacency() const;

    // ´òÓ¡¶¥µã¶ÈĞÅÏ¢
    void printDegrees() const;

    // ÍØÆËÅÅĞò
    std::vector<size_t> topologicalSort() const;

    // ÄæÍØÆËÅÅĞò
    std::vector<size_t> inverseTopologicalSort() const;

    // BFSÍØÆËÅÅĞò
    std::vector<size_t> topologicalSortBFS() const;

    // BFSÄæÍØÆËÅÅĞò
    std::vector<size_t> inverseTopologicalSortBFS() const;

    // DFSÍØÆËÅÅĞò
    std::vector<size_t> topologicalSortDFS() const;

    // DFSÄæÍØÆËÅÅĞò
    std::vector<size_t> inverseTopologicalSortDFS() const;


    size_t getVertexCount() const { return vertexCount; }
};

#endif