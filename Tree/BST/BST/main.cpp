#include"BSTREE.cpp"
#include"ThreadTree.h"
#include<iostream>
#include<vector>
using namespace std;
int main()
{
	BSTREE<int> bst;
	/*for (int i = 1; i <= 10; i++)
		bst.insert(i + 1);*/

	bst.insert(4);
	bst.insert(6);
	bst.insert(2);
	bst.insert(1);
	bst.insert(3);
	bst.insert(8);
	bst.insert(5);
	cout << "参考树";
	bst.printTreeInorder();
	cout << endl;
	BSTREE<int> kst;
	vector<int>preOrder{ 4,2,1,3,6,5,8 };
	vector<int>inOrder{ 1,2,3,4,5,6,8 };
	vector<int>postOrder{ 1,3,2,5,8,6,4 };
	vector<int>levelOrder{ 4,2,6,1,3,5,8 };
	kst.buildTreeFromPreorder(preOrder, inOrder);
	cout << "前序遍历构建二叉树";
	kst.printTreeInorder();
	cout << endl;
	BSTREE<int> pst;
	pst.buildTreeFromPostorder(postOrder, inOrder);
	cout << "后序遍历构建二叉树";
	pst.printTreeInorder();
	cout << endl;

	BSTREE<int>lst;
	lst.buildTreeFromLevelorder(levelOrder, inOrder);
	cout << "层序遍历构建二叉树";
	lst.printTreeInorder();
	cout << endl;

	ThreadTree root;
	root = CreateTreeFromPreInOrder(preOrder, inOrder);

	createInThread(root);
	InOrderTraverse(root);
	cout << endl;


	ThreadTree preRoot;
	preRoot=CreateTreeFromPreInOrder(preOrder, inOrder);
	createPreThread(preRoot);
	PreOrderTraverse(preRoot);
	system("pause");
	//int n;
	//while (std::cout << "输入插入的元素："&&std::cin >> n)
	//{
	//	
	//	bst.insert(n);
	//}

	//std::cout << "\n------------------------------------------------------------------------------------------------\n";
	//bst.printTreeInorder();
	//std::cout << "\n------------------------------------------------------------------------------------------------\n";
	//bst.printTreePostorder();
	//std::cout << "\n------------------------------------------------------------------------------------------------\n";
	//bst.printTreePreorder();
	//std::cout << "\n------------------------------------------------------------------------------------------------\n";
	//std::cout << "叶子节点数量" << bst.countLeafNods();

	////bst.remove(4);
	//std::cout << "\n------------------------------------------------------------------------------------------------\n";
	////bst.printTreeInorder();
	//std::cin.clear();
	////std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

	//int m;
	//while (std::cout << "输入要删除的元素：" && std::cin >> m)
	//{

	//	bst.remove(m);
	//	std::cout << '\n';
	//}
	//std::cout << "\n------------------------------------------------------------------------------------------------\n";
	//bst.printTreeInorder();
	//std::cout << "\n------------------------------------------------------------------------------------------------\n";
	//bst.printTreePostorder();
	//std::cout << "\n------------------------------------------------------------------------------------------------\n";
	//bst.printTreePreorder();
	//std::cout << "\n------------------------------------------------------------------------------------------------\n";
	//std::cout << "叶子节点数量" << bst.countLeafNods();
	//std::cout << "\n------------------------------------------------------------------------------------------------\n";

	//std::cin.clear();
	//int k;
	//while (std::cout << "输入要查找的元素：" && std::cin >> k)
	//{

	//	bst.find(k);
	//	//std::cout << '\n';
	//}


	
}