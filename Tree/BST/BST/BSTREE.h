#ifndef BSTREE_H_
#define BSTREE_H_
#include<iostream>
#include<vector>
#include<queue>

template<class DataClass>
class BSTREE
{
private:
	//二叉树结构体
	struct BinaryTreeNode
	{
		DataClass data;
		BinaryTreeNode* leftNode;
		BinaryTreeNode* rightNode;
		BinaryTreeNode(const DataClass& datae, BinaryTreeNode* lt, BinaryTreeNode* rt) 
			:data(datae), leftNode(lt), rightNode(rt) {};
		BinaryTreeNode(const DataClass&& datae, BinaryTreeNode* lt, BinaryTreeNode* rt)
			:data(std::move(datae)), leftNode(lt), rightNode(rt) {};

		BinaryTreeNode& operator =(BinaryTreeNode& rhs)
		{
			data = rhs.data;
			leftNode = rhs.leftNode;
			rightNode = rhs.rightNode;
			return *this;
		}
	};

	BinaryTreeNode* root;
public:
	BSTREE();
	BSTREE( BinaryTreeNode& rhs);
	BSTREE(const BinaryTreeNode& rhs);
	
	void insert(const DataClass& x);
	bool find(const DataClass& x);

	void remove(const DataClass& x);
	//中序遍历
	void printTreeInorder();
	//后序遍历
	void printTreePostorder();
	//前序遍历
	void printTreePreorder();

	int countLeafNods();

	~BSTREE();

	void makeEmpty();

	BinaryTreeNode* buildTreeFromPreorder(const std::vector<DataClass>& preOrder, const std::vector<DataClass>& inOrder);
	BinaryTreeNode* buildTreeFromPostorder(const std::vector <DataClass>& postOrder, const std::vector<DataClass>& inOrder);
	BinaryTreeNode* buildTreeFromLevelorder(const std::vector<DataClass>& levelOrderVec, const std::vector<DataClass>& inOrder);
	
private:
	void insert(const DataClass& x, BinaryTreeNode*& t);
	bool find(const DataClass& x,BinaryTreeNode *&t);
	void remove(const DataClass& x, BinaryTreeNode*& t);
	//用于处理当要删除的节点有两个子节点时，提取右子树的最小值替代要删除的节点
	DataClass removeMin(const DataClass& x, BinaryTreeNode*& t);
	 void printTree(const int x, BinaryTreeNode*& t);
	 //计算叶子节点数量
	 int countLeaves(BinaryTreeNode*& t);

	 void empty(BinaryTreeNode*& t);
	 BinaryTreeNode* buildTreeFromPreorder(const std::vector<DataClass>& preOrder, const std::vector<DataClass>& inOrder,
		 int preStart, int preEnd,
		 int inStart, int inEnd);
	 BinaryTreeNode* buildTreeFromPostorder(const std::vector <DataClass>& postOrder, const std::vector<DataClass>& inOrder,
		 int postStart, int postEnd,
		 int inStart, int inEnd);

	 BinaryTreeNode* buildTreeFromLevelorder(const std::queue<DataClass>& levelOrder, const std::vector<DataClass>& inOrder,
		 int inStart, int inEnd);

};

#endif // !BSTREE_H_
