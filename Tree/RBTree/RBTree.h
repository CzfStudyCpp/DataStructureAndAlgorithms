#ifndef RedBlackTree_H_
#define RedBlackTree_H_
#include<utility>
#include<iostream>
#include <queue>

template<class Comparable>
class RedBlackTree {
public:
	enum Color { RED, BLACK };
	
	RedBlackTree(const Comparable& neginf);
	RedBlackTree(const RedBlackTree& rhs);
	RedBlackTree(RedBlackTree&& rhs) noexcept;
	~RedBlackTree();

	RedBlackTree& operator= (const RedBlackTree& rhs);
	RedBlackTree& operator =(RedBlackTree&& rhs) noexcept;

	const Comparable& findMin()const;
	const Comparable& findMax()const;

	bool contains(const Comparable& x)const;
	bool isEmpty()const;
	void printTree(const std::string& msg = "") const;
	void makeEmpty();
	void insert(const Comparable& x);
	void remove(const Comparable& x);

private:
	struct RedBlackNode {
		Comparable element;
		RedBlackNode* left;
		RedBlackNode* right;
		Color color;
		RedBlackNode* parent;

		RedBlackNode(const Comparable& e = Comparable{},
			RedBlackNode* lt = nullptr, RedBlackNode* rt = nullptr,
			Color color_ = BLACK,
			RedBlackNode* parent_ = nullptr) :element(e), left(lt), right(rt), color(color_), parent(parent_) {}
		RedBlackNode(Comparable&& e,
			RedBlackNode* lt = nullptr,
			RedBlackNode* rt = nullptr,
			Color color_ = BLACK,
			RedBlackNode* parent_ = nullptr)
			: element(std::move(e)), left(lt), right(rt), color(color_), parent(parent_) {}
	};

	RedBlackNode* header;
	RedBlackNode* nullNode;

private:

	// 旋转操作
	void rotateWithRightChild(RedBlackNode* x);
	void rotateWithLeftChild(RedBlackNode* x);

	// 插入修复
	void fixInsert(RedBlackNode* x);

	// 删除修复
	void fixDelete(RedBlackNode* x);

	// 获取兄弟节点
	RedBlackNode* sibling(RedBlackNode* node) const;

	// 替换节点
	void transplant(RedBlackNode* u, RedBlackNode* v);

	RedBlackNode* clone(RedBlackNode *t, RedBlackNode*parent); 

	void reclaimMemory(RedBlackNode* t);
	void printTreeInorder(RedBlackNode* t) const;
	void printLevelOrder() const;

	RedBlackNode* findMinNode(RedBlackNode* t) const;
	RedBlackNode* findMaxNode(RedBlackNode* t) const;

	RedBlackNode* findNode(const Comparable & t) const;
};

#endif


