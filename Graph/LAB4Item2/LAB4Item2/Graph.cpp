#include "Graph.h"

void Graph::dfsTopo(size_t v, std::vector<bool>& visited, std::vector<bool>& recStack, std::vector<size_t>& result) const
{
    visited[v] = true;
    recStack[v] = true;
    for (size_t succ : vertices[v].successors) {
        if (!visited[succ]) {
            dfsTopo(succ, visited, recStack, result);
        }else if(recStack[succ]){
            throw std::runtime_error("图中存在环");
        }
    }
    //将当前顶点加入结果（在递归返回时）再之前的递归顺序中，已经把点访问过了
    result.push_back(v);
    recStack[v] = false;
}

void Graph::dfsInverseTopo(size_t v, std::vector<bool>& visited, std::vector<size_t>& result) const
{
    visited[v] = true;
    for (size_t pred : vertices[v].predecessors) {
        if (!visited[pred]) {
            dfsInverseTopo(pred, visited, result);
        }
    }
    result.push_back(v);
}

Graph::Graph(size_t count)
    : vertexCount(count), vertices(count) {}

void Graph::addEdge(size_t v1, size_t v2) {
    if (!isValidVertex(v1) || !isValidVertex(v2)) {
        throw std::out_of_range("顶点索引无效");
    }

    // 检查边是否已存在
    if (std::find(vertices[v1].successors.begin(),
        vertices[v1].successors.end(), v2) != vertices[v1].successors.end()) {
        throw std::runtime_error("边已存在");
    }

    // 添加后继关系
    vertices[v1].successors.push_back(v2);
    vertices[v1].outdegree++;

    // 添加前驱关系
    vertices[v2].predecessors.push_back(v1);
    vertices[v2].indegree++;
}

void Graph::removeEdge(size_t v1, size_t v2) {
    if (!isValidVertex(v1) || !isValidVertex(v2)) {
        throw std::out_of_range("顶点索引无效");
    }

    // 查找并删除后继关系
    auto succIt = std::find(vertices[v1].successors.begin(),
        vertices[v1].successors.end(), v2);
    if (succIt == vertices[v1].successors.end()) {
        throw std::runtime_error("边不存在");
    }
    vertices[v1].successors.erase(succIt);
    vertices[v1].outdegree--;

    // 查找并删除前驱关系
    auto predIt = std::find(vertices[v2].predecessors.begin(),
        vertices[v2].predecessors.end(), v1);
    vertices[v2].predecessors.erase(predIt);
    vertices[v2].indegree--;
}

bool Graph::edgeExists(size_t v1, size_t v2) const {
    if (!isValidVertex(v1) || !isValidVertex(v2)) {
        return false;
    }
    return std::find(vertices[v1].successors.begin(),
        vertices[v1].successors.end(), v2) != vertices[v1].successors.end();
}

void Graph::printAdjacency() const {
    std::cout << "顶点邻接关系:\n";
    for (size_t i = 0; i < vertexCount; ++i) {
        std::cout << "顶点 " << i << ":\n";

        // 打印前驱
        std::cout << "  前驱: ";
        for (size_t pred : vertices[i].predecessors) {
            std::cout << pred << " ";
        }

        // 打印后继
        std::cout << "\n  后继: ";
        for (size_t succ : vertices[i].successors) {
            std::cout << succ << " ";
        }
        std::cout << "\n";
    }
}

void Graph::printDegrees() const {
    std::cout << "顶点度信息:\n";
    for (size_t i = 0; i < vertexCount; ++i) {
        std::cout << "顶点 " << i << ": 入度=" << vertices[i].indegree
            << ", 出度=" << vertices[i].outdegree << "\n";
    }
}

std::vector<size_t> Graph::topologicalSort() const {
    std::vector<int> tempIndegree(vertexCount);
    for (size_t i = 0; i < vertexCount; ++i) {
        tempIndegree[i] = vertices[i].indegree;
    }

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

        // 减少所有后继顶点的入度
        for (size_t succ : vertices[current].successors) {
            if (--tempIndegree[succ] == 0) {
                q.push(succ);
            }
        }
    }

    // 检查是否有环
    if (result.size() != vertexCount) {
        std::cerr << "图中存在环，无法完成拓扑排序" << std::endl;
    }

    return result;
}

std::vector<size_t> Graph::inverseTopologicalSort() const {
    std::vector<int> tempOutdegree(vertexCount);

    for (size_t i = 0; i < vertexCount; ++i) {
        tempOutdegree[i] = vertices[i].outdegree;
    }

    std::queue<size_t> q;
    std::vector<size_t> result;

    for (size_t i = 0; i < vertexCount; ++i) {
        if (tempOutdegree[i] == 0) {
            q.push(i);
        }
    }


    while (!q.empty()) {
        size_t current = q.front();
        q.pop();
        result.push_back(current);


        for (size_t pred : vertices[current].predecessors) {
            if (--tempOutdegree[pred] == 0) {
                q.push(pred);
            }
        }
    }

    // 检查是否有环
    if (result.size() != vertexCount) {
        std::cerr << "图中存在环，无法完成逆拓扑排序" << std::endl;
    }

    return result;
}

std::vector<size_t> Graph::topologicalSortBFS() const
{
    std::vector<int> tempIndegree(vertexCount);
    for (size_t i = 0; i < vertexCount; ++i) {
        tempIndegree[i] = vertices[i].indegree;
    }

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

        // 减少所有后继顶点的入度
        for (size_t succ : vertices[current].successors) {
            if (--tempIndegree[succ] == 0) {
                q.push(succ);
            }
        }
    }

    // 检查是否有环
    if (result.size() != vertexCount) {
        throw std::runtime_error("图中存在环，无法完成拓扑排序");
    }

    return result;
}

std::vector<size_t> Graph::inverseTopologicalSortBFS() const
{
    std::vector<int> tempOutdegree(vertexCount);
    for (size_t i = 0; i < vertexCount; ++i) {
        tempOutdegree[i] = vertices[i].outdegree;
    }

    std::queue<size_t> q;
    std::vector<size_t> result;

    // 初始化队列（出度为0的顶点）
    for (size_t i = 0; i < vertexCount; ++i) {
        if (tempOutdegree[i] == 0) {
            q.push(i);
        }
    }

    // 逆拓扑排序
    while (!q.empty()) {
        size_t current = q.front();
        q.pop();
        result.push_back(current);

        // 减少所有前驱顶点的出度
        for (size_t pred : vertices[current].predecessors) {
            if (--tempOutdegree[pred] == 0) {
                q.push(pred);
            }
        }
    }

    // 检查是否有环
    if (result.size() != vertexCount) {
        throw std::runtime_error("图中存在环，无法完成逆拓扑排序");
    }

    return result;
}

std::vector<size_t> Graph::topologicalSortDFS() const
{
    std::vector<bool>visited(vertexCount, false);
    std::vector<bool>recStack(vertexCount, false);
    std::vector<size_t>result;

    try {
        for (size_t i = 0; i < vertexCount; ++i) {
            if (!visited[i]) {
                dfsTopo(i, visited, recStack, result);
            }
        }
    }
    catch (const std::runtime_error& e) {
        std::cerr << "错误:" << e.what() << std::endl;
        return {};
    }
    std::reverse(result.begin(), result.end());
    return result;
}

std::vector<size_t> Graph::inverseTopologicalSortDFS() const
{
    std::vector<bool>visited(vertexCount, false);
    std::vector<size_t>result;

    for (size_t i = 0; i < vertexCount; ++i) {
        if (!visited[i]) {
            dfsInverseTopo(i, visited, result);
        }
    }
    std::reverse(result.begin(), result.end());
    return result;
}
