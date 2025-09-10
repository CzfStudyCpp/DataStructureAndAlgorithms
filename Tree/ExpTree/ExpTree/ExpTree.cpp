#include "ExpTree.h"
#include<stack>
ExpTree::ExpTree():root(nullptr)
{
}

ExpTree::ExpTree(BinaryTreeNode& rhs) :root(nullptr)
{
}

void ExpTree::constructExpression(const std::string& rhs)
{
	
	for(int i=0;i<rhs.size();i++)
	{
		char c = rhs[i];
		if (isDoubleOperator(c))
		{
			BinaryTreeNode* right = pt.top();
			pt.pop();

			BinaryTreeNode* left = pt.top();
			pt.pop();
		
			BinaryTreeNode* Node = new BinaryTreeNode(c);
			Node->leftNode = left;
			Node->rightNode = right;
			pt.push(Node);
		}
		//负号只需要提出一个子节点
		else if (c == ' '&&rhs[i+1]=='-'&&rhs[i+2]==' ')
		{
			c = rhs[++i];
			BinaryTreeNode* temp = pt.top();
			pt.pop();

			BinaryTreeNode* Node = new BinaryTreeNode(c);
			Node->leftNode = temp;
			pt.push(Node);
			++i;
		}
		else
		{
			BinaryTreeNode* Node = new BinaryTreeNode(c);
			pt.push(Node);
		}
	}
	root = pt.top();
}

ExpTree::~ExpTree()
{
	makeEmpty();
}

void ExpTree::makeEmpty()
{
}

void ExpTree::printTreeInorder()
{
	if (root == nullptr)std::cout << "empty tree\n";
	else {
		std::cout << "中序遍历的结果为：\n";
		printTree(1, root);
	}
}

void ExpTree::printTreePostorder()
{
	if (root == nullptr)std::cout << "empty tree\n";
	else {
		std::cout << "后序遍历的结果为：\n";
		printTree(2, root);
	}
}

void ExpTree::printTreePreorder()
{
	if (root == nullptr)std::cout << "empty tree\n";
	else
	{
		std::cout << "前序遍历的结果为：\n";
		printTree(3, root);
	}
}

bool ExpTree::isDoubleOperator(const char& x)
{
	if (x == '+' || x == '*' || x=='/'||x=='-')
		return true;
	return false;
}

void ExpTree::printTree(const int x, BinaryTreeNode*& t)
{
	if (t != nullptr)
	{
		if (x == 1)
		{
			 // 中序遍历
			if (t->leftNode != nullptr && (t->leftNode->data == '+' || t->leftNode->data == '*' || t->leftNode->data == '/'))
			{
				std::cout << "(";
				printTree(1, t->leftNode);
				std::cout << ")";
			}
			else
			{
				printTree(1, t->leftNode);
			}

			if (t->data == '-' && t->rightNode == nullptr)
			{
				//负号前后为空格
				std::cout << " " << t->data << " ";
			}
			else
			{
				std::cout << t->data ;
			}

			if (t->rightNode != nullptr && (t->rightNode->data == '+' || t->rightNode->data == '*' || t->rightNode->data == '/'))
			{
				std::cout << "(";
				printTree(1, t->rightNode);
				std::cout << ")";
			}
			else
			{
				printTree(1, t->rightNode);
			}
		}
		else if (x == 2)
		{
			//后序遍历
			printTree(2, t->leftNode);
			printTree(2, t->rightNode);
			if (t->data == '-' && t->rightNode == nullptr)
			{
				//负号前后为空格
				std::cout << " " << t->data<<" ";
			}
			else
			{
				std::cout << t->data;
			}

		}
		else if (x == 3)
		{
			//前序遍历
			if (t->data == '-' && t->rightNode == nullptr)
			{
				//负号前后为空格
				std::cout << " " << t->data << " ";
			}
			else
			{
				std::cout << t->data ;
			}
			printTree(3, t->leftNode);
			printTree(3, t->rightNode);

		}

	}
}

void ExpTree::empty(BinaryTreeNode*& t)
{
	if (t != nullptr)
	{
		empty(t->leftNode);
		empty(t->rightNode);
		delete t;
	}
	t = nullptr;
}
