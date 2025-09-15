#include"AVL.h"
#include<iostream>
int main()
{
	AVL t;
	    t.insert(5);
		t.insert(10);
		t.insert(11);
		t.print();
		std::cout << std::endl;
		t.printInorder();
		std::cout << std::endl;
		t.insert(13);
		t.insert(14);
		t.insert(16);
		t.print();
		std::cout << std::endl;
		t.printInorder();
		std::cout << std::endl;
		t.insert(15);
		t.insert(12);
		t.print();
		std::cout << std::endl;
		t.insert(1);
		t.insert(7);
		t.print();
		std::cout << std::endl;
		t.insert(2);
		t.print();
		std::cout << std::endl;
		t.insert(3);
		t.print();
		std::cout << std::endl;
		t.insert(4);
		t.print();
		std::cout << std::endl;
		t.insert(6);
		t.insert(8);
		t.print();
		std::cout << std::endl;
		t.printInorder();
		std::cout << std::endl;
		t.remove(1);
		t.print();
		std::cout << std::endl;
		t.printInorder();
		std::cout << std::endl;

		t.printTree();
       /* t.print();
		std::cout << std::endl;*/
}