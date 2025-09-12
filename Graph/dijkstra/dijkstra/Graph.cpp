#include "Graph.h"
#include <iostream>
#include <queue>
#include <stack>

using namespace std;

int Graph::findVertexIndex(const string& name) const {
    auto it = vertexMap.find(name);
    if (it != vertexMap.end()) {
        return it->second;
    }
    return -1;
}

void Graph::addVertex(const string& name) {
    if (vertexMap.find(name) == vertexMap.end()) {
        vertexMap[name] = vertices.size();
        vertices.emplace_back(name);
    }
}

void Graph::addEdge(const string& from, const string& to, int weight) {
    int fromIndex = findVertexIndex(from);
    int toIndex = findVertexIndex(to);

    if (fromIndex == -1 || toIndex == -1) {
        std::cerr << "顶点不存在" << std::endl;
        throw invalid_argument("顶点不存在");
    }

    if (weight < 0) {
        std::cerr << "Dijkstra算法不支持负权边" << std::endl;
        throw invalid_argument("Dijkstra算法不支持负权边");
    }

    // 检查边是否已存在
    for (const auto& adj : vertices[fromIndex].adjacencies) {
        if (adj.first == toIndex) {
            std::cerr << "边已存在" << std::endl;
            throw runtime_error("边已存在");
        }
    }

    vertices[fromIndex].adjacencies.emplace_back(toIndex, weight);
}

void Graph::dijkstra(int startIndex) {
    // 重置所有顶点状态
    for (auto& v : vertices) {
        v.dist = numeric_limits<int>::max();
        v.path = -1;
    }

    vertices[startIndex].dist = 0;

    // 优先队列 (距离, 顶点索引)
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    pq.emplace(0, startIndex);

    while (!pq.empty()) {
        int dist = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        // 如果找到更短路径，跳过
        //优先队列不提供更新功能​​：标准优先队列不支持更新已有元素的优先级  当发现更短路径时，只管添加新条目
        //此处相当于标记当前结点已经标识为known了，被加入了算法的顶点集合中
        if (dist != vertices[u].dist) continue;

        for (const auto& edge : vertices[u].adjacencies) {
            int v = edge.first;
            int weight = edge.second;

            int newDist = vertices[u].dist + weight;
            if (newDist < vertices[v].dist) {
                vertices[v].dist = newDist;
                vertices[v].path = u;
                pq.emplace(newDist, v);
            }
        }
    }
}

void Graph::prim(int startIndex)
{
    //重置状态
    for (auto& v : vertices) {
        v.dist = std::numeric_limits<int>::max();
        v.path = -1;
    }
    vertices[startIndex].dist = 0;
    //权重 索引
    priority_queue<std::pair<int, int>, std::vector<std::pair<int, int>>, greater<std::pair<int, int>>>pq;
    pq.emplace(0, startIndex);
    while (!pq.empty()) {
        int weight = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        //理论同上
        if (weight != vertices[u].dist) continue;
        vertices[u].dist = 0;//表示在树中

        for (const auto& edge : vertices[u].adjacencies) {
            int v = edge.first;
            int edgeWeight = edge.second;
            if (vertices[v].dist > 0 && edgeWeight < vertices[v].dist) {
                vertices[v].path = u;
                vertices[v].dist = edgeWeight;
                pq.emplace(edgeWeight, v);
            }
        }

    }
}


// 并查集查找函数
int Graph::findSet(std::vector<int>& parent, int i) {
    if (parent[i] != i) {
        parent[i] = findSet(parent, parent[i]); // 路径压缩
    }
    return parent[i];
}

// 并查集合并函数
void Graph::unionSet(std::vector<int>& parent, std::vector<int>& rank, int x, int y) {
    int rootX = findSet(parent, x);
    int rootY = findSet(parent, y);

    if (rootX != rootY) {
        // 按秩合并
        if (rank[rootX] < rank[rootY]) {
            parent[rootX] = rootY;
        }
        else if (rank[rootX] > rank[rootY]) {
            parent[rootY] = rootX;
        }
        else {
            parent[rootY] = rootX;
            rank[rootX]++;
        }
    }
}

void Graph::floydWarshall()
{
    int vn = static_cast<int>(vertices.size());
    distMatrix = std::vector<std::vector<int>>(vn, std::vector<int>(vn, std::numeric_limits<int>::max()));
    nextMatrix= std::vector<std::vector<int>>(vn, std::vector<int>(vn, -1));

    for (int i = 0; i < vn; i++) {
        distMatrix[i][i] = 0;
    }
    for (int i = 0; i < vn; i++) {
        for (const auto& adj : vertices[i].adjacencies) {
            int u = adj.first;
            int weight = adj.second;
            distMatrix[i][u] = weight;
            nextMatrix[i][u] = u;
        }
    }

    for (int k = 0; k < vn; k++) {
        for (int i = 0; i < vn; i++) {
            for (int j = 0; j < vn; j++) {
                if (distMatrix[i][k] != std::numeric_limits<int>::max() && distMatrix[k][j] != std::numeric_limits<int>::max()) {

                    int newDist = distMatrix[i][k] + distMatrix[k][j];
                    if (newDist < distMatrix[i][j]) {

                        distMatrix[i][j] = newDist;
                        nextMatrix[i][j] = nextMatrix[i][k];//k是两点的中转结点，所以指向i和k之间路径中i 的下一个后继结点，如何i的后继结点还有下一个结点，则一直进行层层传递赋值，直到到达离i最近的结点

                    }
                }
            }
        }
    }
    for (int i = 0; i < vn; i++) {
        if (distMatrix[i][i] < 0) {
            throw std::runtime_error("图中存在负权环");
        }
    }
}

// Kruskal算法实现
std::vector<Graph::Edge> Graph::kruskal() {
    // 收集所有边
    std::vector<Edge> edges;
    for (int u = 0; u < vertices.size(); u++) {
        for (const auto& adj : vertices[u].adjacencies) {
            int v = adj.first;
            int weight = adj.second;
            // 对于无向图，只添加u < v的边以避免重复
            if (u < v) {
                edges.emplace_back(u, v, weight);
            }
        }
    }
    //重载了小于比较运算符
    std::sort(edges.begin(), edges.end());
    
    std::vector<int>parent(vertices.size());
    std::vector<int>rank(vertices.size(), 0);
    for (int i = 0; i < vertices.size(); i++) {
        parent[i] = i;
    }
    // 存储最小生成树的边
    std::vector<Edge> mstEdges;

    for (const auto& e : edges) {
        int u = e.u;
        int v = e.v;
        
        int setU = findSet(parent,u);
        int setV = findSet(parent,v);

        if (setU != setV) {
            mstEdges.push_back(e);
            unionSet(parent, rank, setU, setV);
            if (mstEdges.size() == vertices.size() - 1) {
                break;
            }

        }
    }
    return mstEdges;

}
void Graph::calculateShortestPaths(const string& start) {
    int startIndex = findVertexIndex(start);
    if (startIndex == -1) {
        std::cerr << "起始顶点不存在" << std::endl;
        throw invalid_argument("起始顶点不存在");
    }
    dijkstra(startIndex);
}

void Graph::calculateMST(const std::string& start) {
    int startIndex = findVertexIndex(start);
    if (startIndex == -1) {
        throw std::invalid_argument("起始顶点不存在");
    }
    prim(startIndex);
}

void Graph::calculateMSTKruskal() {
    // Kruskal算法不需要起始点
    std::vector<Edge> mstEdges = kruskal();
    printKruskalMST(mstEdges);
}
void Graph::addUndirectedEdge(const std::string& v1, const std::string& v2, int weight)
{
    addEdge(v1, v2, weight);
    addEdge(v2, v1, weight);
}

void Graph::printShortestPath(const string& end) const {
    int endIndex = findVertexIndex(end);
    if (endIndex == -1) {
        std::cerr << "目标顶点不存在" << std::endl;
        throw invalid_argument("目标顶点不存在");
    }

    if (vertices[endIndex].dist == numeric_limits<int>::max()) {
        cout << "从起始顶点到 " << end << " 没有路径" << endl;
        return;
    }

    cout << "从起始顶点到 " << end << " 的最短路径 (总距离: "
        << vertices[endIndex].dist << "):" << endl;

    // 使用栈反向存储路径
    stack<int> path;
    int current = endIndex;

    while (current != -1) {
        path.push(current);
        current = vertices[current].path;
    }

    // 打印路径
    while (!path.empty()) {
        cout << vertices[path.top()].name;
        path.pop();
        if (!path.empty()) cout << " -> ";
    }
    cout << endl;
}

std::vector<int> Graph::reconstructPath(int u, int v) const
{
    if (nextMatrix[u][v] == -1) {
        return {}; // 没有路径
    }

    std::vector<int>path;
    path.push_back(u);
    while (u != v) {
        u = nextMatrix[u][v];
        path.push_back(u);
    }
    return path;
}

void Graph::printAllShortestPaths() const {
    cout << "所有最短路径:" << endl;
    for (size_t i = 0; i < vertices.size(); i++) {
        if (vertices[i].dist == numeric_limits<int>::max()) continue;

        cout << "到 " << vertices[i].name << ": " << vertices[i].dist << " - ";

        stack<int> path;
        int current = i;

        while (current != -1) {
            path.push(current);
            current = vertices[current].path;
        }

        while (!path.empty()) {
            cout << vertices[path.top()].name;
            path.pop();
            if (!path.empty()) cout << " -> ";
        }
        cout << endl;
    }
}


void Graph::printMST() const {
    int totalWeight = 0;
    std::set<std::pair<int, int>> printedEdges; // 避免重复打印边

    std::cout << "最小生成树边:" << std::endl;
    for (size_t i = 0; i < vertices.size(); i++) {
        if (vertices[i].path != -1) {
            int u = vertices[i].path;
            int v = i;

            
            if (printedEdges.find({ u, v }) == printedEdges.end() &&
                printedEdges.find({ v, u }) == printedEdges.end()) {

                // 查找边的实际权重
                int weight = 0;
                for (const auto& adj : vertices[u].adjacencies) {
                    if (adj.first == v) {
                        weight = adj.second;
                        break;
                    }
                }

                std::cout << vertices[u].name << " -- " << vertices[v].name
                    << " : " << weight << std::endl;
                totalWeight += weight;
                printedEdges.insert({ u, v });
            }
        }
    }
    std::cout << "最小生成树总权重: " << totalWeight << std::endl;
}

void Graph::printKruskalMST(const std::vector<Edge>& mstEdges) const {
    int totalWeight = 0;

    std::cout << "Kruskal算法最小生成树边:" << std::endl;
    for (const auto& edge : mstEdges) {
        std::cout << vertices[edge.u].name << " -- "
            << vertices[edge.v].name << " : "
            << edge.weight << std::endl;
        totalWeight += edge.weight;
    }
    std::cout << "最小生成树总权重: " << totalWeight << std::endl;
}

void Graph::calculateAllPairsShortestPaths()
{
    floydWarshall();
}

void Graph::printAllPairsShortestPaths() const
{
    int V = static_cast<int>(vertices.size());

    std::cout << "所有顶点对最短路径距离:" << std::endl;
    std::cout << std::setw(10) << " ";
    for (int i = 0; i < V; i++) {
        std::cout << std::setw(10) << vertices[i].name;
    }
    std::cout << std::endl;

    for (int i = 0; i < V; i++) {
        std::cout << std::setw(10) << vertices[i].name;
        for (int j = 0; j < V; j++) {
            if (distMatrix[i][j] == std::numeric_limits<int>::max()) {
                std::cout << std::setw(10) << "INF";
            }
            else {
                std::cout << std::setw(10) << distMatrix[i][j];
            }
        }
        std::cout << std::endl;
    }
}
void Graph::printPathBetween(const std::string& from, const std::string& to) const {
    int fromIndex = findVertexIndex(from);
    int toIndex = findVertexIndex(to);

    if (fromIndex == -1 || toIndex == -1) {
        throw std::invalid_argument("顶点不存在");
    }

    if (distMatrix[fromIndex][toIndex] == std::numeric_limits<int>::max()) {
        std::cout << "从 " << from << " 到 " << to << " 没有路径" << std::endl;
        return;
    }

    std::cout << "从 " << from << " 到 " << to << " 的最短路径 (距离: "
        << distMatrix[fromIndex][toIndex] << "):" << std::endl;

    std::vector<int> path = reconstructPath(fromIndex, toIndex);
    for (size_t i = 0; i < path.size(); i++) {
        std::cout << vertices[path[i]].name;
        if (i < path.size() - 1) {
            std::cout << " -> ";
        }
    }
    std::cout << std::endl;
}