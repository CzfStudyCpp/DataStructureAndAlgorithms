#pragma once
#include<vector>
typedef struct ThreadNode {
    int data;
    struct ThreadNode* lchild, * rchild;
    int ltag, rtag; // 0:孩子指针, 1:线索指针

    // 构造函数
    ThreadNode(int val = 0,
        ThreadNode* left = nullptr,
        ThreadNode* right = nullptr,
        int ltag_val = 0,
        int rtag_val = 0)
        : data(val),
        lchild(left),
        rchild(right),
        ltag(ltag_val),
        rtag(rtag_val) {}

} ThreadNode, * ThreadTree;


//void DestroyThreadTree(ThreadTree& T);
void InThread(ThreadTree& p, ThreadTree& pre);

void createInThread(ThreadTree& T);

void preThread(ThreadTree& p, ThreadTree& pre);
void createPreThread(ThreadTree &T);


void postThread(ThreadTree& p, ThreadTree& pre);
void createPostThread(ThreadTree& T);

ThreadTree FirstNode(ThreadTree T);

ThreadTree FirstNodePreOrder(ThreadTree T);
ThreadTree NextNodePreOrder(ThreadTree p);
ThreadTree NextNode(ThreadTree p);

ThreadTree FinalyNode(ThreadTree p);

ThreadTree PrevNode(ThreadTree p);

ThreadTree FirstNodePostOrder(ThreadTree T);

ThreadTree CreateTreeFromPreInOrder(const std::vector<int>& preOrder, const std::vector<int>& inOrder);


void InOrderTraverse(ThreadTree T);
void PreOrderTraverse(ThreadTree T);