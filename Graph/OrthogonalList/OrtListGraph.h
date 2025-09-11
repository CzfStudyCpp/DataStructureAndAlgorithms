#pragma once
#include<iostream>
#include<vector>

struct	EdgeNode {
	int tailVertex;
	int headVertex;
	EdgeNode* tailLink;
	EdgeNode* headLink;
	EdgeNode(int t, int h) : tailVertex(t), headVertex(h), tailLink(nullptr), headLink(nullptr) {}
};


struct VertexNode {
	char data;
	EdgeNode* firstIn;
	EdgeNode* firstOut;
	VertexNode(char d) : data(d), firstIn(nullptr), firstOut(nullptr) {}
};

class OrtListGraph {
private:
	std::vector<VertexNode*> vertices;  

public:

	void addVertex(char a);
	void addEdge(int tail, int head);
	void printGraph();
	~OrtListGraph();

};