#include "AdjMultiList.h"

void AdjacencyMultiListGraph::addVertex(char data)
{
	for (auto& t : vertices) {
		if (t->data == data)
		{
			std::cout << "创建点已存在" << std::endl;
			return;
		}
	}

	VertexNode* temp = new VertexNode(data);
	size_t size = sizeof(temp);
	std::cout << "创建点结点指针大小为:" << size << std::endl;
	vertices.push_back(temp);
}

int AdjacencyMultiListGraph::getVertexIndex(char data)
{
	for (int i = 0; i < vertices.size(); i++) {
		if (vertices[i]->data == data && vertices[i]->active) {
			return i;
		}
	}
	return -1; 
}

void AdjacencyMultiListGraph::addEdge(char v1, char v2, int weight)
{
	int i = getVertexIndex(v1);
	int j = getVertexIndex(v2);
	if (i == -1 || j == -1) {
		cerr << "顶点不存在！" << endl;
		return;
	}

	// 确保i < j以保持一致性,方便查找

	if (i > j) swap(i, j);

	string edgeKey = std::to_string(i) + "-" + std::to_string(j);
	if (edgeSet.find(edgeKey) != edgeSet.end()) {
		cerr << "边 " << v1 << "-" << v2 << " 已存在！" << endl;
		return;
	}

	EdgeNode* edge = new EdgeNode(i, j, weight);

	edgeSet.insert(edgeKey);

	edge->link1 = vertices[i]->firstEdge;
	vertices[i]->firstEdge = edge;

	edge->link2 = vertices[j]->firstEdge;
	vertices[j]->firstEdge = edge;
}

void AdjacencyMultiListGraph::removeEdge(char v1, char v2)
{
	int i = getVertexIndex(v1);
	int j = getVertexIndex(v2);

	if (i == -1 || j == -1) {
		cerr << "顶点不存在！" << endl;
		return;
	}
	if (i > j) swap(i, j);

	string edgeKey = to_string(i) + "-" + to_string(j);
	if (edgeSet.find(edgeKey) == edgeSet.end()) {
		cerr << "边 " << v1 << "-" << v2 << " 不存在！" << endl;
		return;
	}
	EdgeNode* prev = nullptr;
	EdgeNode* curr = vertices[i]->firstEdge;
	while (curr) {
		if (curr->vertex1 == i && curr->vertex2 == j) {
			if (prev) {
				prev->link1 = curr->link1;
				
			}
			else {
				vertices[i]->firstEdge = curr->link1;
			}
			break;
		}
		prev = curr;
		curr = curr->link1;
	}
	prev = nullptr;
	curr = vertices[j]->firstEdge;
	while (curr) {
		if (curr->vertex2 == j && curr->vertex1 == i) {
			if (prev) {
				prev->link2 = curr->link2;
			}
			else {
				vertices[j]->firstEdge = curr->link2;
			}
			break;
		}
		prev = curr;
		curr = curr->link2;
	}
	edgeSet.erase(edgeKey);
	delete curr;
}

void AdjacencyMultiListGraph::removeVertex(char data)
{
	int idx = getVertexIndex(data);
	if (idx == -1) {
		cerr << "顶点 " << data << " 不存在！" << endl;
		return;
	}
	vertices[idx]->active = false;
	vector<pair<char, char>> edgesToRemove;
	EdgeNode* edge = vertices[idx]->firstEdge;
	while (edge) {
		int otherIdx = (edge->vertex1 == idx) ? edge->vertex2 : edge->vertex1;
		char otherData = vertices[otherIdx]->data;
		edgesToRemove.push_back({ data,otherData });
		// 移动到下一条边
		if (edge->vertex1 == idx) {
			edge = edge->link1;
		}
		else {
			edge = edge->link2;
		}
	}
	for (auto& e : edgesToRemove) {
		removeEdge(e.first, e.second);
	}
	// 释放顶点的一级边指针
	vertices[idx]->firstEdge = nullptr;

}


void AdjacencyMultiListGraph::printGraph() {
	cout << "邻接多重表结构：" << endl;
	for (int i = 0; i < vertices.size(); i++) {
		if (!vertices[i]->active) continue;

		cout << "顶点 " << vertices[i]->data << ": ";

		EdgeNode* edge = vertices[i]->firstEdge;
		while (edge) {
			// 确定当前顶点在边中的位置
			int otherVertex = (edge->vertex1 == i) ? edge->vertex2 : edge->vertex1;
			cout << vertices[otherVertex]->data;
			if (edge->weight != 0) {
				cout << "(" << edge->weight << ")";
			}

			// 移动到下一条边
			if (edge->vertex1 == i) {
				edge = edge->link1;
			}
			else {
				edge = edge->link2;
			}

			if (edge) cout << " → ";
		}
		cout << endl;
	}
}

void AdjacencyMultiListGraph::DFS()
{
	// 重置所有边的标记
	resetEdgeMarks();

	cout << "深度优先遍历: ";
	vector<bool> visited(vertices.size(), false);
	for (int i = 0; i < vertices.size(); i++) {
		if (vertices[i]->active && !visited[i]) {
			DFSUtil(i, visited);
		}
	}
	cout << endl;
}

void AdjacencyMultiListGraph::BFS()
{
	resetEdgeMarks();
	cout << "广度优先遍历: ";
	vector<bool> visited(vertices.size(), false);
	queue<int> q;
	for (int i = 0; i < vertices.size(); i++) {
		if (vertices[i]->active && !visited[i]) {
			q.push(i);
			visited[i] = true;
			while (!q.empty()) {
				int idx = q.front();
				q.pop();
				cout << vertices[idx]->data << " ";
				EdgeNode *edge = vertices[i]->firstEdge;
				while (edge) {
					int adj = (edge->vertex1 == idx) ? edge->vertex2 : edge->vertex1;
					if(!edge->marked){
						if (!visited[adj]) {
							visited[adj] = true;
							q.push(adj);
						}
						
					}
					if (edge->vertex1 == idx) {
						edge = edge->link1;
					}
					else {
						edge = edge->link2;
					}
					
				}
			}
		}
	}
	cout << endl;
}

EdgeNode* AdjacencyMultiListGraph::findEdge(int i, int j)
{
	if (i > j) swap(i, j);
	EdgeNode* edge = vertices[i]->firstEdge;
	while (edge) {
		if (edge->vertex1 == i && edge->vertex2 == j) {
			return edge;
		}
		edge = edge->link1;
	}
	return nullptr;
}

AdjacencyMultiListGraph::~AdjacencyMultiListGraph()
{
	unordered_set<EdgeNode*> deletedEdges;
	for (auto vertex : vertices) {
		EdgeNode* edge = vertex->firstEdge;
		while (edge) {
			if (deletedEdges.find(edge) == deletedEdges.end()) {

				deletedEdges.insert(edge);

				EdgeNode* next = (edge->vertex1 == vertex-vertices[0]) ? edge->link1 : edge->link2;
				delete edge;
				edge = next;
			}
			else {
				break;
			}
		}
		delete vertex;
	}

}

void AdjacencyMultiListGraph::DFSUtil(int v, vector<bool>& visited)
{
	visited[v] = true;
	cout << vertices[v]->data << " ";
	EdgeNode* edge = vertices[v]->firstEdge;
	while (edge) {
		int adjVertex = (edge->vertex1 == v) ? edge->vertex2 : edge->vertex1;

		if (!edge->marked) {
			edge->marked = true; // 标记边已访问
			if (!visited[adjVertex]) {
				DFSUtil(adjVertex, visited);
			}
		}

		// 移动到下一条边
		if (edge->vertex1 == v) {
			edge = edge->link1;
		}
		else {
			edge = edge->link2;
		}
	}
}

void AdjacencyMultiListGraph::resetEdgeMarks()
{
		for (auto& edgeKey : edgeSet) {
			int pos = edgeKey.find('-');
			int i = stoi(edgeKey.substr(0, pos));
			int j = stoi(edgeKey.substr(pos + 1));

			EdgeNode* edge = findEdge(i, j);
			if (edge) edge->marked = false;
		}
}
