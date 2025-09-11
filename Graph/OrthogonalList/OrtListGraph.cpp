#include "OrtListGraph.h"

void OrtListGraph::addVertex(char a)
{
	for(auto &t:vertices) {
		if (t->data == a)
		{
			std::cout << "创建点已存在" << std::endl;
			return;
		}
	}
	 
		VertexNode* temp = new VertexNode(a);
		size_t size = sizeof(temp);
		std::cout << "创建点结点指针大小为:" << size << std::endl;
		vertices.push_back(temp);
	
}

void OrtListGraph::addEdge(int tail, int head)
{
	if (tail < 0 || tail >= vertices.size() || head < 0 || head >= vertices.size()) {
		std::cerr << "顶点索引无效！" << std::endl;
		return;
	}
	EdgeNode* current = vertices[tail]->firstOut;
	while (current) {
		if (current->headVertex == head) {
			std::cerr << "边 " << tail << "→" << head << " 已存在！" << std::endl;
			return;
		}
		current = current->tailLink;
	}
	EdgeNode* edge = new EdgeNode(tail, head);

	edge->tailLink = vertices[tail]->firstOut;
	vertices[tail]->firstOut = edge;

	edge->headLink = vertices[head]->firstIn;
	vertices[head]->firstIn = edge;
}

void OrtListGraph::printGraph()
{
	std::cout << "十字链表结构：" << std::endl;
	for (int i = 0; i < vertices.size(); ++i) {
		std::cout << "顶点 " << vertices[i]->data << "：";

		// 打印出边
		std::cout << "出边[";
		EdgeNode* outEdge = vertices[i]->firstOut;
		while (outEdge) {
			std::cout << vertices[outEdge->headVertex]->data << " ";
			outEdge = outEdge->tailLink;
		}

		// 打印入边
		std::cout << "] 入边[";
		EdgeNode* inEdge = vertices[i]->firstIn;
		while (inEdge) {
			std::cout << vertices[inEdge->tailVertex]->data << " ";
			inEdge = inEdge->headLink;
		}
		std::cout << "]" << std::endl;
	}

}

OrtListGraph::~OrtListGraph()
{
	for (auto vertex : vertices) {
		EdgeNode* edge = vertex->firstOut;
		while (edge) {
			EdgeNode* temp = edge;
			edge = edge->tailLink;
			delete temp;
		}
		delete vertex;
	}
}



