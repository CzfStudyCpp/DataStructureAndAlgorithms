#include "BSTREE.h"
#include<unordered_set>
template<class Dataclass>
BSTREE<Dataclass>::BSTREE():root(nullptr)
{

}

template<class DataClass>
BSTREE<DataClass>::BSTREE( BinaryTreeNode& rhs)
{
	root = rhs;
}

template<class DataClass>
void BSTREE<DataClass>::insert(const DataClass& x)
{
	insert(x,root);
	std::cout << "结束插入操作,,, ";
	printTreeInorder();
	std::cout << "\n ";
}

template<class DataClass>
bool BSTREE<DataClass>::find(const DataClass& x)
{
	return find(x, root);
}

template<class DataClass>
void BSTREE<DataClass>::remove(const DataClass& x)
{
	remove(x, root);
	std::cout << "结束删除操作。。。";
	printTreeInorder();
}

template<class DataClass>
void BSTREE<DataClass>::printTreeInorder() 
{
	if (root == nullptr)std::cout << "空的树，不能打印信息\n";
	else {
		std::cout << "中序遍历的结果为：\n";
		printTree(1, root);
	}
}

template<class DataClass>
void BSTREE<DataClass>::printTreePostorder()
{
	if (root == nullptr)std::cout << "空的树，不能打印信息\n";
	else { 
		std::cout << "后序遍历的结果为：\n";
		printTree(2, root); }
}

template<class DataClass>
void BSTREE<DataClass>::printTreePreorder()
{
	if (root == nullptr)std::cout << "空的树，不能打印信息\n";
	else
	{
		std::cout << "前序遍历的结果为：\n";
		printTree(3, root);
	}
}

template<class DataClass>
int BSTREE<DataClass>::countLeafNods()
{
	return countLeaves(root);
}

template<class DataClass>
BSTREE<DataClass>::~BSTREE()
{
	makeEmpty();
}

template<class DataClass>
void BSTREE<DataClass>::makeEmpty()
{
	empty(root);
}

template<class DataClass>
typename BSTREE<DataClass>::BinaryTreeNode*
BSTREE<DataClass>::buildTreeFromPreorder(const std::vector<DataClass>& preOrder,
	const std::vector<DataClass>& inOrder)
{
	if (preOrder.size() != inOrder.size() || preOrder.empty()) {
		return nullptr;
	}
	this->root=buildTreeFromPreorder(preOrder, inOrder,
		0, static_cast<int>(preOrder.size()) - 1,
		0, static_cast<int>(inOrder.size()) - 1);
	return root;
}

template<class DataClass>
typename BSTREE<DataClass>::BinaryTreeNode* BSTREE<DataClass>::buildTreeFromPostorder(const std::vector<DataClass>& postOrder, const std::vector<DataClass>& inOrder)
{
	if (postOrder.size() != inOrder.size() || (postOrder.empty()||inOrder.empty())) {
		return nullptr;
	}
	this->root = buildTreeFromPostorder(postOrder, inOrder,
		0, static_cast<int>(postOrder.size()) - 1,
		0, static_cast<int>(inOrder.size()) - 1);
	return root;
}

template<class DataClass>
typename BSTREE<DataClass>::BinaryTreeNode* BSTREE<DataClass>::buildTreeFromLevelorder(const std::vector<DataClass>& levelOrderVec, const std::vector<DataClass>& inOrder)
{
	if (levelOrderVec.empty() || inOrder.empty() ||
		levelOrderVec.size() != inOrder.size()) {
		return nullptr;
	}

	
	std::queue<DataClass> levelOrder;
	for (const auto& val : levelOrderVec) {
		levelOrder.push(val);
	}
	this->root = buildTreeFromLevelorder(levelOrder, inOrder, 0, static_cast<int>(inOrder.size()) - 1);
	return root;

}

template<class DataClass>
void BSTREE<DataClass>::insert(const DataClass& x, BinaryTreeNode*& t)
{
	if (t == nullptr)t = new BinaryTreeNode(x, nullptr, nullptr);
	else if (x < t->data)insert(x, t->leftNode);
	else if (x > t->data)insert(x, t->rightNode);
	else
	{
		std::cout << "已经有要插入的元素了!\n";
	};
}

template<class DataClass>
bool BSTREE<DataClass>::find(const DataClass& x, BinaryTreeNode*& t)
{
	if (t == nullptr)
	{
		std::cout << "树中没有所查找的元素:" << x << std::endl;
		return false;
	}
	if (x == t->data)
	{
		std::cout << "树中有所查找的元素:" << x<<std::endl;
		return true;
	}
	else if (x < t->data)return find(x, t->leftNode);
	else if (x > t->data)return find(x, t->rightNode);
	
}

template<class DataClass>
void BSTREE<DataClass>::remove(const DataClass& x, BinaryTreeNode*& t)
{
	if (t == nullptr)
	{
		std::cout << "树中没有所要删除的元素\n";
	};
	if (x < t->data) remove(x, t->leftNode);
	else if (x > t->data) remove(x, t->rightNode);
	else if (t->leftNode != nullptr && t->rightNode != nullptr)
	{
		BinaryTreeNode* oldNode = t;
		t->data=removeMin(x, t->rightNode);
	}
	else
	{
		BinaryTreeNode* oldNode = t;
		t = (t->leftNode != nullptr) ? t->leftNode : t->rightNode;
		delete oldNode;
	}
}

template<class DataClass>
DataClass BSTREE<DataClass>::removeMin(const DataClass& x, BinaryTreeNode*& t)
{
	DataClass temp;
	if (t == nullptr)return NULL;
	 if (t->leftNode == nullptr)
	{
		temp = t->data;
		BinaryTreeNode* toNode = t;
		t = t->rightNode;
		delete toNode;
		return temp;
	}
	else
	{
		removeMin(x, t->leftNode);
	}
}

template<class DataClass>
 void BSTREE<DataClass>::printTree(const int x, BinaryTreeNode*& t) 
{
	if (t != nullptr)
	{
		if (x == 1)
		{
			//中序遍历
			printTree(1,t->leftNode);
			std::cout << t->data <<" ";
			printTree(1,t->rightNode);
			
		}
		else if(x==2)
		{
			//后序遍历
			printTree(2,t->leftNode);
			printTree(2,t->rightNode);
			std::cout << t->data <<" ";
			
		}
		else if (x == 3)
		{
			//前序遍历
			std::cout << t->data << " ";
			printTree(3,t->leftNode);
			printTree(3,t->rightNode);

		}
		
	}

}

 template<class DataClass>
 int BSTREE<DataClass>::countLeaves(BinaryTreeNode*& t)
 {
	 if (t == nullptr) {
		 return 0; // 如果当前节点为空，返回 0
	 }
	 if (t->leftNode == nullptr && t->rightNode == nullptr) {
		 std::cout << "叶子节点的值为：" << t->data << "\n";
		 return 1; // 当前节点为叶子节点，返回 1
		
	 }
	 // 递归计算左右子树的叶子节点数
	 int leftLeaves = countLeaves(t->leftNode);
	 int rightLeaves = countLeaves(t->rightNode);

	 // 返回左右子树叶子节点数之和
	 return leftLeaves + rightLeaves;
 }

 template<class DataClass>
 void BSTREE<DataClass>::empty(BinaryTreeNode *&t)
 {
	 if (t != nullptr)
	 {
		 empty(t->leftNode);
		 empty(t->rightNode);
		 delete t;
	 }
	 t = nullptr;
 }

 //在模板定义中，编译器默认将嵌套名称视为非类型名称（如变量或函数），除非明确指定为类型名称
 //模板可能在实例化时 特化特化版本可能改变了嵌套名称的含义 编译器需要明确指导
 //使用 typename告诉编译器这是一个类型,否则编译器会报错，因为它默认假设这是一个非类型名称

 //在类定义内部（编译器已经知道上下文）当名称不依赖模板参数时 在基类列表中 在成员初始化列表中不需要使用typename
 template<class DataClass>
 typename BSTREE<DataClass>::BinaryTreeNode*  BSTREE<DataClass>::buildTreeFromPreorder(const std::vector<DataClass>& preOrder, const std::vector<DataClass>& inOrder,
	 int preStart, int preEnd,
	 int inStart, int inEnd) {
	 if (preStart > preEnd || inStart > inEnd)return nullptr;

	 //在先序序列中找到根节点
	 DataClass value = preOrder[preStart];
	 auto* rootNode = new BinaryTreeNode(value, nullptr, nullptr);

	 //在中序序列中区分左右节点
	 auto rootIt = std::find(inOrder.begin()+inStart, inOrder.begin()+inEnd, value);

	 if (rootIt == inOrder.begin() + inEnd + 1) {
		 // 处理错误：根节点未在中序序列中找到
		 delete rootNode; 
		 return nullptr;
	 }
	 int rootIndex = std::distance(inOrder.begin(), rootIt);


	 int leftSize = rootIndex - inStart;

	 rootNode->leftNode = buildTreeFromPreorder(preOrder, inOrder, preStart + 1, preStart + leftSize, inStart, rootIndex - 1);
	 rootNode->rightNode = buildTreeFromPreorder(preOrder, inOrder, preStart + leftSize + 1, preEnd, rootIndex + 1, inEnd);
	 
	 return rootNode;
	 
 }

 template<class DataClass>
 typename BSTREE<DataClass>::BinaryTreeNode* BSTREE<DataClass>::buildTreeFromPostorder(const std::vector<DataClass>& postOrder, const std::vector<DataClass>& inOrder,
int postStart, int postEnd, int inStart, int inEnd)
 {
	 if (postStart > postEnd || inStart > inEnd)return nullptr;
	
	 DataClass value = postOrder[postEnd];
	 auto rootNode = new BinaryTreeNode(value, nullptr, nullptr);
	// if (rootNode == NULL)return nullptr;
	 auto rootIt = std::find(inOrder.begin() + inStart, inOrder.begin() + inEnd + 1, value);


	 if (rootIt == inOrder.begin() + inEnd + 1) {
		 delete rootNode;
		 return nullptr;
	 }
	 int rootIndex = std::distance(inOrder.begin(), rootIt);
	 int leftSize = rootIndex - inStart;


	 rootNode->leftNode = buildTreeFromPostorder(postOrder, inOrder,
		 postStart,
		 postStart + leftSize - 1,
		 inStart,
		 rootIndex - 1);

	
	 rootNode->rightNode = buildTreeFromPostorder(postOrder, inOrder,
		 postStart + leftSize,
		 postEnd - 1,
		 rootIndex + 1,
		 inEnd);
	 return rootNode;

 }

 template<class DataClass>
 typename BSTREE<DataClass>::BinaryTreeNode* BSTREE<DataClass>::buildTreeFromLevelorder(const std::queue<DataClass>& levelOrder, const std::vector<DataClass>& inOrder, int inStart, int inEnd)
 {
	 if(levelOrder.empty()||inStart>inEnd)
		return nullptr;

	 //第一个元素是根节点，获取第一个元素
	 DataClass value = levelOrder.front();
	 BinaryTreeNode* rootNode = new BinaryTreeNode(value, nullptr, nullptr);

	 //在中序序列中找到这个元素并划分左右子树
	 auto rootIt = std::find(inOrder.begin() + inStart, inOrder.begin() + inEnd + 1, value);
	 if (rootIt == inOrder.begin() + inEnd + 1) {
		 delete rootNode;
		 return nullptr;
	 }
	 int rootIndex = std::distance(inOrder.begin(), rootIt);
	 int leftSize = rootIndex - inStart;

	 std::queue<DataClass> tempLevelOrder = levelOrder;
	 tempLevelOrder.pop();

	 std::unordered_set<DataClass>leftInSet;
	 std::unordered_set<DataClass>rightInSet;

	 for (int i = inStart; i < rootIndex; i++) {
		 leftInSet.insert(inOrder[i]);
	 }
	 for (int i = rootIndex+1; i <= inEnd; i++) {
		 rightInSet.insert(inOrder[i]);
	 }

	 std::queue<DataClass>leftLevelOrder;
	 std::queue<DataClass>rightLevelOrder;

	 while (!tempLevelOrder.empty()) {
		 DataClass tempValue = tempLevelOrder.front();
		 tempLevelOrder.pop();
		 if (leftInSet.find(tempValue) != leftInSet.end()) {
			 leftLevelOrder.push(tempValue);
		 }else if(rightInSet.find(tempValue)!=rightInSet.end()){
			 rightLevelOrder.push(tempValue);
		 }
	 }
	 rootNode->leftNode = buildTreeFromLevelorder(leftLevelOrder, inOrder, inStart, rootIndex - 1);
	 rootNode->rightNode = buildTreeFromLevelorder(rightLevelOrder, inOrder, rootIndex + 1, inEnd);
	 return rootNode;

 }