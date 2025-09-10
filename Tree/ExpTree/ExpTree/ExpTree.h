
#ifndef ExpTree_H_
#define ExpTree_H_

#include<stack>
#include<string>
#include<iostream>
class ExpTree
{

private:
	//二叉树结构体
	struct BinaryTreeNode
	{
		char data;
		BinaryTreeNode* leftNode;
		BinaryTreeNode* rightNode;

		BinaryTreeNode(const char& datae)
			:data(datae), leftNode(nullptr), rightNode(nullptr) {};
		BinaryTreeNode(const char& datae, BinaryTreeNode* lt, BinaryTreeNode* rt)
			:data(datae), leftNode(lt), rightNode(rt) {};

		BinaryTreeNode& operator =(BinaryTreeNode& rhs)
		{
			data = rhs.data;
			leftNode = rhs.leftNode;
			rightNode = rhs.rightNode;
			return *this;
		}
	};
	//用于存储操作数以及操作符二叉树节点的栈
	std::stack<BinaryTreeNode*>pt;
	//根节点
	BinaryTreeNode* root;
public:
	ExpTree();
	ExpTree(BinaryTreeNode& rhs);
	ExpTree(const BinaryTreeNode& rhs);
	//构造表达式树
	void constructExpression(const std::string& rhs);

	
	~ExpTree();

	void makeEmpty();
	//中序遍历
	void printTreeInorder();
	//后序遍历
	void printTreePostorder();
	//前序遍历
	void printTreePreorder();

private:
	//判定是否是双目操作符
	bool isDoubleOperator(const char& x);
	//打印树
	void printTree(const int x, BinaryTreeNode*& t);
	void empty(BinaryTreeNode*& t);
};
#endif