#include<string>
#include<iostream>
#include"PhoneContact.h"

void menu()
{
	system("cls");
	std::cout << "根据菜单选择:\n";
	std::cout << "1.展示当前的信息\n";
	std::cout << "2.查找联系人信息\n";
	std::cout << "3.增加联系人信息\n";
	std::cout << "4.删除联系人信息\n";
	std::cout << "5.修改联系人信息\n";

}

//选择按钮
int menuChoise()
{

	int n = 0;

	while (1)
	{
		std::cout << "请选择";
		std::cin >> n;

		if (std::cin.fail())
		{
			std::cin.clear();
			std::cin.ignore(1024, '\n');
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

int operate()
{
	system("cls");
	
	//设置检索方式
	PhoneContact ak;
	ak.initFromFile("data.txt");
	
	
	std::cout << "存储的联系人信息如下:\n";
	ak.show();
	while (1)
	{

		bool ifBreak = false;
		menu();
		int a;
		a = menuChoise();


		switch (a)
		{
		case 1:
		{ak.show();
		system("pause");
		system("cls");
		}
			break;
		case 2:
		{
			std::cout << "输入查找的电话号：";
			std::string  x;
			std::cin >> x;
			ak.find(x);
			system("pause");
			system("cls");

		}
		break;
		case 3:
		{

			std::cout << "输入增加联系人信息(姓名，电话，邮箱)：";
			std::string temp[3];
			std::cin >> temp[0] >> temp[1] >> temp[2];
			ak.add(temp[0], temp[1], temp[2]);
			system("pause");
			system("cls");
		}
		break;
		case 4:
		{
			std::cout << "输入要删除的电话：";
			std::string  x;
			std::cin >> x;
			ak.reserve(x);
			system("pause");
			system("cls");
		}
		break;
		case 5:
		{
			std::cout << "输入要修改的联系人的电话号：";
			std::string  x;
			std::cin >> x;
			ak.changeContact(x);

		}
		break;
		case 8:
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
int main()
{
	while (1)
	{
		operate();
	}
	return 0;
}