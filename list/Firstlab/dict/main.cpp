#include<string>
#include<fstream>
#include <sstream>
#include <iostream>
#include <limits>
#include"Myinput.h"
#include"Dict.cpp"
#include"KVPair.cpp"
#include"Arecord.h"
using namespace std;
//学号： 202230480267 名字：陈志福 完成时间：10月14日
//获取文件的数据
Mylist<Arecord>Books;
void initFromFile(const std::string file)
{
	
	std::ifstream fin;
	fin.open(file);
	if (!fin.is_open()) {
		std::cerr << "open file fail!\n";
		exit(-1);
	}

	std::string line;
	while (std::getline(fin, line)) {
		std::istringstream iss(line);
		Arecord temp;
		iss >> temp;
		Books.append(temp);
	}

	fin.close();
}
//设置菜单
void menu()
{
	system("cls");
	std::cout << "根据菜单选择:\n";
	std::cout << "1.展示当前的藏书\n";
	std::cout << "2.查找藏书\n";
	std::cout << "3.上架图书\n";
	std::cout << "4.下架图书(下架图书并不删除图书)\n";
	std::cout << "5.删除一本图书\n";
	std::cout << "6.删除全部图书\n";
	std::cout << "7.删除全部已经下架的图书\n";
	std::cout << "8.保存修改（如果不保存修改，那么离开的时候，所有修改的信息都不会保留）\n";
	std::cout << "9.退出\n";
	std::cout << "10.返回上一级菜单\n";
}
//选择按钮
int menuChoise()
{

	int n = 0;

	while (1)
	{
		std::cout << "请选择：";
		std::cin >> n;

		if (std::cin.fail())
		{
			std::cin.clear();
			cin.ignore(1024, '\n');
			//std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // 清空输入缓冲
			std::cout << "无效输入，重新输入\n";
			//system("pause");
			//system("cls");
		}
		else
		{
			break;
		}
	}

	return n;
}
//针对isbn进行选择
int dictISBN()
{
	system("cls");
	initFromFile("local.txt");
	//设置检索方式
	Dict<unsigned long, Arecord>bdict;
	unsigned long j = Books.length();
	for (int i = 0; i < j; i++)
	{

		bdict.insert(Books[i].getISBN(), Books[i]);
	}
	Books.resize(0);
	std::cout << "存储的藏书信息如下:\n";
	bdict.show();

	while (1)
	{
		
		bool ifBreak=false;
		menu();
		int a;
		a = menuChoise();


		switch (a)
		{
		case 1:
			bdict.show();
			break;
		case 2:
		{
			std::cout << "输入查找的ISBN号：";
			unsigned long int x;
			std::cin >> x;
			bdict.find(x);
			system("pause");
			system("cls");
			
		}
		break;
		case 3:
		{

			std::cout << "输入书的信息(先后为ISBN,书名，作者，加个，出版社，印次)：";
			unsigned long int ISBN;
			std::string BookName;
			std::string author;
			double price;
			std::string publisher;
			std::string prints;
			std::cin >> ISBN >> BookName >> author >> price >> publisher >> prints;
			Arecord* temp = new Arecord(ISBN, BookName, author, price, publisher, prints);
			bdict.add(temp->getISBN(), *temp);

		}
		break;
		case 4:
		{
			std::cout << "输入要下架书的ISBN信息：";
			unsigned long int x;
			std::cin >> x;
			bdict.takenOff(x);

		}
		break;
		case 5:
		{
			std::cout << "输入要删除书的ISBN号：";
			unsigned long int x;
			std::cin >> x;
			bdict.remove(x);

		}
		break;
		case 6:
			bdict.clear("ALL");
			break;
		case 7:
			bdict.clear("taken off books");
			break;
		case 8:
			bdict.saved("local.txt");
			break;
		case 9:
			exit(0);
			break;
		case 10:
			ifBreak = true;
			break;
		default:

		{
			std::cout << "无效输入，重新输入\n"; 
			system("pause");
		}
			break;
		}
		if (ifBreak)
			break;
		
			
	}
	return 0;
}
//针对书名进行选择
int dictBookName()
{
	system("cls");
	initFromFile("local.txt");
	Dict<std::string, Arecord>bdict;
	unsigned long j = Books.length();
	for (int i = 0; i < j; i++)
	{

		bdict.insert(Books[i].getBookName(), Books[i]);
	}
	Books.resize(0);
	std::cout << "存储的藏书信息如下:\n";
	bdict.show();

	while (1)
	{
		bool ifBreak = false;
		menu();
		int a;
		a = menuChoise();

		switch (a)
		{
		case 1:
			bdict.show();
			break;
		case 2:
		{
			std::cout << "输入查找的书名：";
			std::string x;
			std::cin >> x;
			bdict.find(x);
			system("pause");
			system("cls");
		}
		break;
		case 3:
		{

			std::cout << "输入书的信息(先后为ISBN,书名，作者，加个，出版社，印次)：";
			unsigned long int ISBN;
			std::string BookName;
			std::string author;
			double price;
			std::string publisher;
			std::string prints;
			std::cin >> ISBN >> BookName >> author >> price >> publisher >> prints;
			Arecord* temp = new Arecord(ISBN, BookName, author, price, publisher, prints);
			bdict.add(temp->getBookName(), *temp);

		}
		break;
		case 4:
		{
			std::cout << "输入要下架书的书名信息：";
			std::string x;
			std::cin >> x;
			bdict.takenOff(x);
		}
		break;
		case 5:
		{
			std::cout << "输入要删除书的书名信息：";
			std::string x;
			std::cin >> x;
			bdict.remove(x);
		}
		break;
		case 6:
			bdict.clear("ALL");
			break;
		case 7:
			bdict.clear("taken off books");
			break;
		case 8:
			bdict.saved("local.txt");
			break;
		case 9:
			exit(0);
			break;
		case 10:
			ifBreak = true;
			break;
		default:
		{std::cout << "无效输入，重新输入\n";
		system("pause");
		}
			break;
		}
		if (ifBreak)
			break;
	}
	return 0;
}
//主菜单
void mainMenu()
{
	system("cls");
	std::cout << "选择索引方式.....\n";
	std::cout << "1.根据ISBN号索引.....\n";
	std::cout << "2.根据书名索引.....\n";
	std::cout << "3.退出\n";
}
//主操作函数
void operate()
{
	std::cout << "欢迎使用图书管理系统......\n";

	Sleep(1000);
	while (1)
	{
		bool ifBreak = false;
		mainMenu();
		int b;
		b = menuChoise();
		switch (b)
		{
		case 1:
			dictISBN();
			break;
		case 2:
			dictBookName();
			break;
		case 3:
			ifBreak = true;
			break;
		default:
		{std::cout << "无效输入，重新输入\n";
		
		system("pause");
		}
			break;

		}
		if (ifBreak)break;
	}
}
int main()
{
	operate();
	return 0;
}

