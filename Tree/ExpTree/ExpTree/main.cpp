
#include"ExpTree.h"
#include<string>
#include<iostream>
int main()
{
	/*
	       ab+cde+**
		   abc* - +de*f+g*-
		   a - b*bc/+ef*g-+
	*/
	ExpTree a;
	std::string s;
	//读取表达式
	std::getline(std::cin, s);
	a.constructExpression(s);
	a.printTreePostorder();
	std::cout << "\n--------------------------------------------------------------------------------------------------------\n";
	a.printTreeInorder();
	std::cout << "\n--------------------------------------------------------------------------------------------------------\n";
	a.printTreePreorder();
}