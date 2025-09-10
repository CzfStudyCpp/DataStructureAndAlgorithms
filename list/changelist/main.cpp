
#include<iostream>
#include<string>
#include"Mylist.hpp"
struct books
{
	std::string ISBN;
	std::string BookName;
	std::string author;
	double price;
	std::string publisher;
	std::string prints;
};

int main()
{
	Mylist<std::string>stu("data.txt", 11);
	std::string s=stu.find(1);
	std::cout << s<<std::endl;

	if (stu.isEmpty())std::cout << "is empty\n";
	else std::cout << "is not empty\n";

	
	stu.insert(12, "66666666666");
	stu.append("6666666666666");
	stu.insert(11, "5555555555");
	stu.remove(1);
	size_t g = stu.length();
	 int pos =stu.at(s);
	std::cout << "pos is " << pos << '\n';
	std::cout << "length is"<<g<<'\n';
	stu.print();
	//----------------------------------------------------------------------------------------------------------------------------------
	std::cout << '\n';
	Mylist<int>grade{ 1,2,3,4,5,6,7,8,9,10 };
	int L = grade.length();
	std::cout << "length is " << L << '\n';
	grade.print();

	int a = grade.find(6);
	std::cout << a << std::endl;
	if (stu.isEmpty())std::cout << "is empty\n";
	else std::cout << "is not empty\n";

	grade.insert(8, 6666);
	grade.append(777);

	grade.remove(1);
	 pos = grade.at(2);
	 L = grade.length();
	std::cout << "pos is " << pos << '\n';
	std::cout << "length is " << L << '\n';
	grade.print();

	std::cout<<*grade[5];
}
