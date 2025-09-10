#include "RBTree.h"

#include <iostream>



int main() {
    // 初始化红黑树
    int a = -1;
    RedBlackTree<int> rbTree(-1); // 使用 -1 作为辅助头节点的值

    // **预定义 100 个无序整数**
    int numbers[100] = {
        45, 22, 78, 90, 11, 5, 99, 65, 33, 14, 56, 72, 8, 3, 27, 84, 31, 16, 7, 36,
       
    };

    std::cout << "插入 20 个预定义无序数:" << std::endl;
    for (int i = 0; i < 20; ++i) {
        std::cout << numbers[i] << " ";
        rbTree.insert(numbers[i]); // 插入红黑树
    }

    std::cout << "\n\n红黑树结构（中序遍历）:" << std::endl;
    rbTree.printTree("中序遍历"); // 打印红黑树结构
    std::cout << "\n\n红黑树结构（层级遍历）:" << std::endl;
    rbTree.printTree("层级遍历"); // 打印红黑树结构
    // **测试查找功能**
    std::cout << "\n\n查找测试: " << std::endl;
    std::cout << "是否包含 45? " << (rbTree.contains(45) ? "是" : "否") << std::endl;
    std::cout << "是否包含 99? " << (rbTree.contains(99) ? "是" : "否") << std::endl;
    std::cout << "是否包含 101? " << (rbTree.contains(101) ? "是" : "否") << std::endl;

    // **测试删除功能**
    std::cout << "\n\n删除操作: " << std::endl;
    std::cout << "删除 45" << std::endl;
    rbTree.remove(45);
    rbTree.printTree("中序遍历"); // 打印红黑树结构
    rbTree.printTree("层级遍历");
    std::cout <<  std::endl;
    std::cout << "删除 99" << std::endl;
    rbTree.remove(99);
    rbTree.printTree("中序遍历");  // 打印红黑树结构
    rbTree.printTree("层级遍历");
     std::cout << std::endl;
     std::cout << "删除 22" << std::endl;
    rbTree.remove(22);
    rbTree.printTree("中序遍历");  // 打印红黑树结构
    rbTree.printTree("层级遍历");
    //std::cout << std::endl;
    //std::cout << "删除 100" << std::endl;
    //rbTree.remove(100);
    //rbTree.printTree("中序遍历"); // 打印红黑树结构
    //rbTree.printTree("层级遍历");
    //std::cout << "\n删除后红黑树结构（中序遍历）:" << std::endl;
    rbTree.printTree("中序遍历");

    return 0;
}
