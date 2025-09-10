#include"ThreadTree.h"
#include<iostream>
#include<unordered_map>


//void DestroyThreadTree(ThreadTree& T) {
//	if (T == nullptr) return;
//
//
//	if (T->ltag == 0) DestroyThreadTree(T->lchild);
//	if (T->rtag == 0) DestroyThreadTree(T->rchild);
//
//	delete T;
//	T = nullptr;
//}
void InThread(ThreadTree& p, ThreadTree& pre) {
	if (p != nullptr) {
		InThread(p->lchild, pre);
		if (p->lchild == nullptr) {
			p->lchild = pre;
			p->ltag = 1;
		}
		if (pre!=nullptr&&pre->rchild==nullptr) {
			pre->rchild = p;
			pre->rtag = 1;
		}
		pre = p;
		InThread(p->rchild, pre);
	}
}


void createInThread(ThreadTree & T) {
	if (T == nullptr) return;	
	ThreadTree pre = nullptr;
	if (T != nullptr) {
		InThread(T, pre);
		if (pre != nullptr) {
			pre->rchild = nullptr;
			pre->rtag = 1;
		}
	}
}

void preThread(ThreadTree& p, ThreadTree& pre)
{
	if (p != nullptr) {
		if (p->lchild == nullptr) {
			p->lchild = pre;
			p->ltag = 1;
		}
		if (pre != nullptr && pre->rchild == nullptr) {
			pre->rchild = p;
			pre->rtag = 1;
		}
		pre = p;
		if (p->ltag == 0) {
			preThread(p->lchild, pre);
		}
		if (p->rtag == 0) {
			preThread(p->rchild, pre);
		}
	}
}

void createPreThread(ThreadTree& T)
{
	if (T == nullptr)return;
	ThreadTree pre = nullptr;
	if (T != nullptr) {
		preThread(T, pre);
		if (pre != nullptr&& pre->rchild == nullptr) {
			pre->rchild = nullptr;
			pre->rtag = 1;
		}
	}
}

void postThread(ThreadTree& p, ThreadTree& pre)
{
	if (p != nullptr) {
		if (p->ltag == 0) {
			postThread(p->lchild, pre);
		}
		if (p->rtag == 0) {
			postThread(p->rchild, pre);
		}
		if (p->lchild == nullptr) {
			p->lchild = pre;
			p->ltag = 1;
		}
		if (pre != nullptr && pre->rchild == nullptr) {
			pre->rchild = p;
			pre->rtag = 1;
		}
		pre = p;
	}
	
}

void createPostThread(ThreadTree& T)
{
	if (T == nullptr)return;
	ThreadTree pre = nullptr;

	postThread(T,pre);

	if (pre != nullptr) {
		if (pre->rchild == nullptr) {
			pre->rtag = 1;
		}
	}
}

ThreadTree FirstNode(ThreadTree T) {
	ThreadTree p = T;
	while (p != nullptr && p->ltag == 0) {
		p = p->lchild;
	}
	return p;
}

ThreadTree FirstNodePreOrder(ThreadTree T)
{
	return T;
}

ThreadTree NextNodePreOrder(ThreadTree p)
{
	if (p == nullptr) return nullptr;

	if (p->ltag == 0 && p->lchild != nullptr) {
		return p->lchild;
	}

	return p->rchild;
}

ThreadTree NextNode(ThreadTree p)
{
	if (p == nullptr)return nullptr;
	if (p->rtag == 1)return p->rchild;
	else return FirstNode(p->rchild);
	
}

ThreadTree FinalyNode(ThreadTree T)
{
	if (T == nullptr)return nullptr;
	ThreadTree p = T;
	while (p->rtag == 0 && p->rchild != nullptr) {
		p = p->rchild;
	}
	return p;

}

ThreadTree PrevNode(ThreadTree p)
{
	if (p == nullptr) return nullptr;
	if (p->ltag == 1)return p->lchild;
	
	ThreadTree q = p->lchild;
	while (q != nullptr && q->rtag == 0) {
		q = q->rchild;
	}
	return q;
}
ThreadTree FirstNodePostOrder(ThreadTree T) {
	if (T == nullptr) return nullptr;

	// 后序遍历的第一个节点是最左下的节点
	ThreadTree p = T;
	while (p->ltag == 0 || p->rtag == 0) {
		if (p->ltag == 0) {
			p = p->lchild;
		}
		else {
			p = p->rchild;
		}
	}
	return p;
}

ThreadTree buildTreeFromPreInHelper(
	const std::vector<int>& preOrder, int preStart, int preEnd,
	const std::vector<int>& inOrder, int inStart, int inEnd,
	std::unordered_map<int, int>& indexMap) {

	if (preStart > preEnd || inStart > inEnd) {
		return nullptr;
	}

	int rootValue = preOrder[preStart];
	ThreadTree root = new ThreadNode(rootValue);

	int rootIndex = indexMap[rootValue];
	int leftSize = rootIndex - inStart;

	root->lchild = buildTreeFromPreInHelper(
		preOrder, preStart + 1, preStart + leftSize,
		inOrder, inStart, rootIndex - 1,
		indexMap);

	root->rchild = buildTreeFromPreInHelper(
		preOrder, preStart + leftSize + 1, preEnd,
		inOrder, rootIndex + 1, inEnd,
		indexMap);

	return root;
}

ThreadTree CreateTreeFromPreInOrder(const std::vector<int>& preOrder, const std::vector<int>& inOrder) {
	if (preOrder.size() != inOrder.size() || preOrder.empty()) {
		return nullptr;
	}

	// 创建中序序列的值到索引的映射
	std::unordered_map<int, int> indexMap;
	for (int i = 0; i < inOrder.size(); i++) {
		indexMap[inOrder[i]] = i;
	}

	return buildTreeFromPreInHelper(
		preOrder, 0, preOrder.size() - 1,
		inOrder, 0, inOrder.size() - 1,
		indexMap);
}

// 中序遍历线索二叉树
void InOrderTraverse(ThreadTree T) {
	ThreadTree p = FirstNode(T);
	std::cout<<"中序遍历线索二叉树" << std::endl;
	while (p != nullptr) {
		std::cout << p->data << " ";
		p = NextNode(p);
	}
	std::cout << std::endl;
}



void PreOrderTraverse(ThreadTree T) {
	if (T == nullptr) return;

	ThreadTree p = FirstNodePreOrder(T);
	std::cout << "先序遍历线索二叉树" << std::endl;
	while (p != nullptr) {

		std::cout << p->data << " ";

		p = NextNodePreOrder(p);
	}
	std::cout << std::endl;
}