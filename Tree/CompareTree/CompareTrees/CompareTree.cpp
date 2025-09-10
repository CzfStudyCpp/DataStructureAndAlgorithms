#include <iostream>
/*
    202230480267 软工四班 陈志福
    使用上一个题目所写的BST，进行比较
    这段代码比较相似性的函数，最好情况就是两个树都是空的，那么就是常数时间消耗
    如果两个都不是空的，那么就需要遍历左右子树直到有节点不一致，最坏情况就是O(n);

*/
template <class Object>
class Tree
{
private:
    struct BinaryNode
    {
        Object data;
        BinaryNode* leftNode;
        BinaryNode* rightNode;
        BinaryNode() : data(Object()), leftNode(nullptr), rightNode(nullptr) {}
        BinaryNode(const Object& theEle, BinaryNode* lt, BinaryNode* rt) : data(theEle), leftNode(lt), rightNode(rt) {}
    };
    
   
       
private:
    BinaryNode* root;

public:
    Tree();
    Tree(const Tree& rhs);
    ~Tree();

private:
    void insert(const Object& x, BinaryNode*& t);
    void makeEmpty(BinaryNode*& t);
    void printTree(BinaryNode* t);

public:
    void insert(const Object& x);
    void printTree();

    BinaryNode* getRoot();
    bool areTreesSimilar(BinaryNode* root1, BinaryNode * root2);
};

template <class Object>
Tree<Object>::Tree()
{
    root = nullptr;
}

template <class Object>
Tree<Object>::Tree(const Tree& rhs)
{
    root = rhs.root;
}

template <class Object>
Tree<Object>::~Tree()
{
    makeEmpty(root);
}

template <class Object>
void Tree<Object>::insert(const Object& x, BinaryNode*& t)
{
    if (t == nullptr)
        t = new BinaryNode(x, nullptr, nullptr);
    else if (x < t->data)
        insert(x, t->leftNode);
    else if (x > t->data)
        insert(x, t->rightNode);
}

template <class Object>
void Tree<Object>::makeEmpty(BinaryNode*& t)
{
    if (t != nullptr)
    {
        makeEmpty(t->leftNode);
        makeEmpty(t->rightNode);
        delete t;
    }
    t = nullptr;
}

template <class Object>
void Tree<Object>::printTree()
{
    std::cout << "树的内容为：\n";
    printTree(root);
}

template <class Object>
void Tree<Object>::printTree(BinaryNode* t)
{
    if (t != nullptr)
    {
        std::cout << t->data << " ";
        printTree(t->leftNode);
        printTree(t->rightNode);
    }
}

template <class Object>
void Tree<Object>::insert(const Object& x)
{
    insert(x, root);
}

template <class Object>
typename Tree<Object>::BinaryNode* Tree<Object>::getRoot()
{
    return root;
}

template<class Object>
bool Tree<Object>::areTreesSimilar(BinaryNode* root1,BinaryNode* root2)
{
    if (root1 == nullptr && root2 == nullptr) {
        return true; // 两棵树都为空，相似
    }
    if (root1 == nullptr || root2 == nullptr) {
        return false; // 一棵树为空，一棵不为空，不相似
    }

    // 递归比较左子树和右子树
    bool leftSimilar = areTreesSimilar(root1->leftNode, root2->leftNode);
    bool rightSimilar = areTreesSimilar(root1->rightNode, root2->rightNode);

    return leftSimilar && rightSimilar;
}

int main()
{
    Tree<int> tree1; 

    Tree<int> tree2;
    if (tree1.areTreesSimilar(tree1.getRoot(), tree2.getRoot()))
    {
        std::cout << "两棵树相似。" << std::endl;
    }
    else
    {
        std::cout << "两棵树不相似。" << std::endl;
    }
    for (int i = 0; i < 10; i++)
    {
        tree1.insert(i + 1);
        //tree2.insert(i + 2);
   }

    if (tree1.areTreesSimilar(tree1.getRoot(), tree2.getRoot()))
    {
        std::cout << "两棵树相似。" << std::endl;
    }
    else
    {
        std::cout << "两棵树不相似。" << std::endl;
    }
}
