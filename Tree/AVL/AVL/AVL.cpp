#include<algorithm>
#include<cmath>
#include<iostream>
#include "AVL.h"

int AVL::height(Node* t) const
{
    return t == nullptr ? -1 : t->height;
}

AVL::AVL()
{
    root = nullptr;
}

void AVL::insert(const int& x)
{
    insert(x, root);
}

void AVL::remove(const int& x)
{
    remove(x, root);
}

void AVL::print()
{
    if (root != nullptr)
        print(root);
}

void AVL::printInorder()
{
    if (root != nullptr)
        printInorder(root);
}

void AVL::printTree()
{
    printTree(root, 0);
}

void AVL::insert(const int& x, Node*& t)
{
    if (t == nullptr)
        t = new Node(x, nullptr, nullptr);
    else if (x < t->data)insert(x, t->left);
    else if (x > t->data)insert(x, t->right);
    balance(t);
    t->height = std::max(height(t->left), height(t->right)) + 1;
}

void AVL::balance(Node*& t)
{
    if (t == nullptr)return void(0);
    if (height(t->left) - height(t->right) > Allowd)
        if (height(t->left->left) >= height(t->left->right))
            rotateWithLeftChild(t);
        else
            doubleWithLeftChild(t);
    else if (height(t->right) - height(t->left) > Allowd)
        if (height(t->right->right) >= height(t->right->left))
            rotateWithRightChild(t);
        else
            doubleWithRightChild(t);

}

void AVL::rotateWithLeftChild(Node*& t)
{
    Node* k1 = t->left;
    t->left = k1->right;
    k1->right = t;
    t->height = std::max(height(t->left), height(t->right)) + 1;
    k1->height = std::max(height(k1->left), height(k1->right)) + 1;
    t = k1;
    std::cout << "完成一次LL单旋转\n";
}
void AVL::rotateWithRightChild(Node*& t)
{
    Node* k1 = t->right;
    t->right = k1->left;
    k1->left = t;
    t->height = std::max(height(t->left), height(t->right)) + 1;
    k1->height = std::max(height(k1->left), height(k1->right)) + 1;
    t = k1;
    std::cout << "完成一次RR单旋转\n";
}

void AVL::doubleWithLeftChild(Node*& t)
{
    rotateWithRightChild(t->left);
    rotateWithLeftChild(t);
    std::cout << "完成一次LR双旋转\n";
}

void AVL::doubleWithRightChild(Node*& t)
{
    rotateWithLeftChild(t->right);
    rotateWithRightChild(t);
    std::cout << "完成一次RL双旋转\n";
}

void AVL::print(Node* t)
{
    if (t == nullptr)
    {
        return void (0);
    }
    print(t->left);
    print(t->right);
    std::cout << t->data << " ";
    
}

void AVL::printInorder(Node* t)
{
    if (t == nullptr)
    {
        return void(0);
    }
    printInorder(t->left);
    std::cout << t->data << " ";
    printInorder(t->right);
  
}

void AVL::remove(const int& x, Node*& t)
{
    if (t == nullptr) {
        return;
    }
    else if (x < t->data) {
        remove(x, t->left);
    }
    else if (x > t->data) {
        remove(x, t->right);
    }
    else {
        // 叶子节点或只有一个子节点
        if (t->left == nullptr || t->right == nullptr) {
            Node* oldNode = t;
            t = (t->left != nullptr) ? t->left : t->right;
            delete oldNode;
        }
        else {
            // 找到中序后继（右子树中的最小值节点）
            Node* minNode = findMin(t->right);
            t->data = minNode->data;
            remove(minNode->data, t->right); // 删除后继节点,修改要删除节点的值，然后删除它的右节点，如果右节点还有两个儿子，则继续进行右节点上浮，直到达到叶子节点或者只有一个儿子的情况
        }
    }

    if (t == nullptr) return;
    balance(t);
    t->height = std::max(height(t->left), height(t->right)) + 1; 
}

void AVL::printTree(Node* t, int depth)
{
    if (t == nullptr) return;

    // 先打印右子树（上方）
    printTree(t->right, depth + 1);

    // 打印当前节点
    for (int i = 0; i < depth; i++) {
        std::cout << "   ";
    }
    std::cout << t->data << "(" << t->height << ")" << std::endl;

    // 再打印左子树（下方）
    printTree(t->left, depth + 1);
}


AVL::Node* AVL::findMin(Node* t) const
{
    if (t == nullptr) return nullptr;
    while (t->left != nullptr)
        t = t->left;
    return t;
}




