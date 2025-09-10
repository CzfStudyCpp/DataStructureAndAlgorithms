#ifndef RedBlackTree_H_
#define RedBlackTree_H_
#include<utility>
#include<iostream>
#include<string>

template <class Comparable>
class RedBlackTree {
public:
	//构建树，neginf是小于或等于所有其余项的值
	 RedBlackTree(const  Comparable& neginf);
	RedBlackTree(const RedBlackTree& rhs);
	RedBlackTree(RedBlackTree&& rhs);
	~RedBlackTree();

public:
	const Comparable& findMin()const;
	const Comparable& findMax()const;

	bool contains(const Comparable& x)const;
	bool isEmpty() const;
	void printTree(const std::string rhs) const;

	void makeEmpty();

	void insert(const Comparable& x);


	//自定向下的方法删除红黑树节点
	void remove(const Comparable& x);


	enum Color { RED, BLACK };

	RedBlackTree& operator =(const RedBlackTree& rhs);
	RedBlackTree& operator =(RedBlackTree&& rhs)noexcept;

private:
	struct RedBlackNode
	{
		Comparable element;
		RedBlackNode* left;
		RedBlackNode* right;
		int color;
	
	RedBlackNode(const Comparable& theElement = Comparable{}, RedBlackNode* lt = nullptr, RedBlackNode* rt = nullptr, int c = BLACK) :element{ theElement }, left{ lt }, right{ rt }, color{ c } {};
	RedBlackNode(const Comparable&& theElement, RedBlackNode* lt = nullptr, RedBlackNode* rt = nullptr, int c = BLACK) :
		element{ std::move(theElement) }, left{ lt }, right{ rt }, color{ c } {}

	};

	RedBlackNode* header;
	RedBlackNode* nullNode;

	//用于insert例程及其辅助对象
	/*
	       current：

			当前正在访问的节点，即我们要插入的新节点或在插入过程中调整的节点。
			在插入时，它会沿着树向下移动，直到找到正确的插入位置。

			parent：
			current 的 父节点。
			当 current 被插入时，parent 是它的直接上级节点，可能需要调整颜色或旋转。

			grand：
			parent 的 父节点（即 current 的祖父节点）。
			旋转操作通常涉及 祖父节点，因为如果 parent 是红色，就需要检查 grand 及其子节点的颜色情况。

			great：
			grand 的 父节点（即 current 的曾祖父节点）。
			主要用于保证旋转后 正确连接整个子树，特别是在进行 双旋转 时（如 rotateWithLeftChild 或 doubleWithLeftChild）。
	*/
	RedBlackNode* current;
	RedBlackNode* parent;
	RedBlackNode* grand;
	RedBlackNode* great;

private:

	void reclaimMemory(RedBlackNode* t);
	void printTreeInorder(RedBlackNode* t)const;
	RedBlackNode* getSuccessor(RedBlackNode* node);
	RedBlackNode* clone(RedBlackNode* t)const;
	void printLevelOrder(RedBlackNode* root)const;
	/*
	   内部例程，如果一个节点有两个红儿子，那么该例程在插入期间
	   被调用，执行颜色翻转和旋转，item是要被插入的项
	
	*/
	void handleReorient(const Comparable& item);
	/*
	    执行单旋转或双旋转的内部例程
		因为结果被附接到父节点上，所以有四种情形
		通过handleReorient被调用，item是handleReorient的item，
		theParent是为所旋转子树的根的父节点
	*/

	RedBlackNode* rotate(const Comparable& item, RedBlackNode* theParent);
	void rotateWithLeftChild(RedBlackNode* &k2);
	void rotateWithRightChild(RedBlackNode*& k1);
	void fixDelete(RedBlackNode*& node, RedBlackNode*& parent);
	void rotateWithLeftChildRemove(RedBlackNode*& k2);
	void rotateWithRightChildRemove(RedBlackNode*& k1);

	void fixRedBlackProperties(RedBlackNode* node, RedBlackNode* parent, RedBlackNode* grand);

	bool checkRedBlackProperties(RedBlackNode* node, int blackHeight, int& referenceBlackHeight);

	bool validateRedBlackTree();
};

#endif // !1
