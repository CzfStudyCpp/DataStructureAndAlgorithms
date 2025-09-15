#include "PhoneContact.h"
#include<fstream>
#include<sstream>
#include<iostream>
#include"Myinput.h"
unsigned int PhoneContact::hash(const std::string& key)
{
	unsigned int hashVal = 0;
	for (char c : key)
	{
		hashVal = 2 * hashVal +(c-'0');
	}

	return hashVal %priNum[changeCounter];
}
unsigned int PhoneContact::hash2(const std::string& key)
{
	unsigned int hashVal = 0;
	for (char c : key)
	{
		hashVal = 2 * hashVal + (c - '0');
	}
	//R由头文件里的质数表RpriNum提供
	return RpriNum[changeCounter]-(hashVal % RpriNum[changeCounter]);
}
long int PhoneContact::findEmptyPos(const std::string& key)
{
	ifRehash();
	int offest = 1;
	unsigned int currentPos = hash(key);
	unsigned int subPos = hash2(key);
	bool k = true;
	int counter = 0;
	int counter2 = 0;
	//找到为空的，或者已有的
	while (Contacts[currentPos].info==ACTIVE&&Contacts[currentPos].phoneNumber!=key)
	{
		currentPos += offest * subPos;
		currentPos %= priNum[changeCounter];
		offest++;
	}
	if (Contacts[currentPos].info == EMPTY || Contacts[currentPos].info == DELETED)
	{
		return currentPos;
	}
	else if (Contacts[currentPos].info == ACTIVE && Contacts[currentPos].phoneNumber == key)
	{
		return -1;
	}
	else
	//表示已经满了
	return -2;
}
long int PhoneContact::findArrPos(const std::string& key)
{
	int offest = 1;
	unsigned int currentPos = hash(key);
	unsigned int subPos = hash2(key);
	bool k = true;
	//找到需要的元素
	while (Contacts[currentPos].info == ACTIVE&&Contacts[currentPos].phoneNumber!=key)
	{
		currentPos += offest * subPos;
		currentPos %= priNum[changeCounter];
		offest++;

	}
	if (Contacts[currentPos].info == EMPTY || Contacts[currentPos].info == DELETED)
	{
		return -1;
	}
	else if (Contacts[currentPos].info == ACTIVE && Contacts[currentPos].phoneNumber == key)
	{
		return currentPos;
	}
	else
		return -1;

}
bool PhoneContact::ifRehash()
{
	if (currentSize>(priNum[changeCounter]*0.75))
	{
		rehash();
		return true;
		
	}
	return false;
}
void PhoneContact::rehash() 
{//复制
	tempContacts.resize(priNum[changeCounter]);
	tempContacts.assign(Contacts.begin(), Contacts.end());
	//清空再扩容
	Contacts.clear();
	changeCounter++;
	Contacts.resize(priNum[changeCounter]);
	makeEmpty();

	long int k = tempContacts.size();
	long int i = 0;
	while (i < k)
	{
		if (tempContacts[i].info == ACTIVE)
		{
			long int pos = findEmptyPos(tempContacts[i].phoneNumber);
			Contacts[pos] = tempContacts[i];
		}
		i++;
	}
	std::cout << "完成了一次再散列操作,操作后的表大小为： " << priNum[changeCounter] << '\n';
	tempContacts.clear();
}
void PhoneContact::makeEmpty()
{
	
	for (auto& entry : Contacts)
		entry.info = EMPTY;
}
PhoneContact::PhoneContact():Contacts(priNum[changeCounter])
{

	currentSize = 0;
}

void PhoneContact::initFromFile(const std::string fileLoad)
{
	std::ifstream  fin;
	fin.open(fileLoad);
	if (!fin.is_open())
	{
		std::cout << "打开联系人文件错误!" << std::endl;
		exit(-1);
	}
	std::cout << "  读取文件ing\n";
	std::string line;
	int i = 0;
	while (std::getline(fin, line))
	{
		MyInput sin(line);
		long int pos = findEmptyPos(sin[1]);
		if (pos >= 0)
		{
			Contacts[pos].name = sin[0];
			Contacts[pos].phoneNumber = sin[1];
			Contacts[pos].mailAddr = sin[2];
			Contacts[pos].info = ACTIVE;
			currentSize++;
		}

		else
		{
			std::cout << "已经有该联系人电话号码信息\n";
		}
		
	}
	std::cout << "  读取文件完成\n";
	fin.close();
}
void PhoneContact::add(const std::string _name, std::string _phoneNumer, std::string _mailAddr)
{
	long int pos = findEmptyPos(_phoneNumer);
	bool g = true;
	while (g)
	{
		if (pos >= 0)
		{
			Contacts[pos].name = _name;
			Contacts[pos].phoneNumber = _phoneNumer;
			Contacts[pos].mailAddr = _mailAddr;
			Contacts[pos].info = ACTIVE;
			std::cout << "增加的联系人信息为：\n" << "姓名：" << Contacts[pos].name << '\n' << "电话：" << Contacts[pos].phoneNumber
				<< "\n邮箱地址:" << Contacts[pos].mailAddr << '\n';
			currentSize++;
			g = false;
		}
		//找不到空间就扩容
		else if (pos == -2)
		{
			rehash();
			pos = findEmptyPos(_phoneNumer);
			
		}

		else
		{
			std::cout << "已经有该联系人了，不需要添加该联系人信息了";
			g = false;
		}
	}
}

int PhoneContact::menuChoise()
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

void PhoneContact::menu()
{
	system("cls");
	std::cout << "1.修改姓名\n";
	std::cout << "2.修改电话号码\n";
	std::cout << "3.修改邮箱\n";
	std::cout << "4.退出修改\n";
}

void PhoneContact::show()
	{
		unsigned int i = 0;
		std::cout << " 最大数量为" << Contacts.size() << '\n';
		std::cout << " 联系人数量为" << currentSize << '\n';
		while (i<Contacts.size())
		{
			if (Contacts[i].info == ACTIVE)
			{
				std::cout << "姓名:" << Contacts[i].name << "\n" << "电话:" << Contacts[i].phoneNumber << '\n' << "邮箱:" << Contacts[i].mailAddr << '\n';
				std::cout << '\n';
			}
			else;
			i++;
		}
	}

void PhoneContact::find(const std::string& key)
	{
		long int pos = findArrPos(key);
		if (pos != -1)
		{
			if (Contacts[pos].info == ACTIVE)
			{
				std::cout << "查找的联系人信息为：\n" << "姓名：" << Contacts[pos].name << '\n' << "电话：" << Contacts[pos].phoneNumber
					<< "\n邮箱地址:" << Contacts[pos].mailAddr << '\n';
			}
			else
			{
				std::cout << "该联系人已经被删除 \n";
			}
		}
		else
		{
			std::cout << "没有该联系人\n";
		}
	}

void PhoneContact::SubAdd(const std::string _name, std::string _phoneNumer, std::string _mailAddr)
{
	long int pos = findEmptyPos(_phoneNumer);
	bool g = true;
	while (g)
	{
		if (pos >= 0)
		{
			Contacts[pos].name = _name;
			Contacts[pos].phoneNumber = _phoneNumer;
			Contacts[pos].mailAddr = _mailAddr;
			Contacts[pos].info = ACTIVE;
			/*std::cout << "增加的联系人信息为：\n" << "姓名：" << Contacts[pos].name << '\n' << "电话：" << Contacts[pos].phoneNumber
				<< "\n邮箱地址:" << Contacts[pos].mailAddr << '\n';*/
			g = false;
		}
		else if (pos == -2)
		{
			rehash();
			pos = findEmptyPos(_phoneNumer);

		}

		else
		{
			/*std::cout << "已经有该联系人了，不需要添加该联系人信息了";*/
			g = false;
		}
	}
}

	void PhoneContact::reserve(const std::string& key)
	{
		long int pos = findArrPos(key);
		if (pos != -1)
		{
			std::cout << "删除的联系人信息为：\n" << "姓名：" << Contacts[pos].name << '\n' << "电话：" << Contacts[pos].phoneNumber
				<< "\n邮箱地址:" << Contacts[pos].mailAddr << '\n';
			Contacts[pos].info = DELETED;
			currentSize--;
		}
		else
		{
			std::cout << "没有该联系人\n";
		}
	}

	void PhoneContact::changeContact(const std::string& key)
	{
		long int pos = findArrPos(key);
		changeShow(pos);
		system("pause");
		if (pos != -1)
		{
			long int subpos;
			std::string tempPhone;
			bool ifBreak=true;
			bool PhoneIf = false;
			bool PhoneIsSim = false;
			while (ifBreak)
			{
				menu();
				std::cout << "输入要修改的信息(名字，电话号码，邮箱)\n";
				 int a=menuChoise();
				 switch (a)
				 {
				 case 1:
				 {
					 std::cout << "输入要修改的名字:";
					 std::string x;
					 std::cin >> x;
					 Contacts[pos].name = x;
					 std::cout << "已修改联系人姓名\n";
					 changeShow(pos);
					 system("pause");
				 }
				 break;
				 case 2:
				 {
					 std::cout << "输入要修改的电话:";
					 std::string x;
					 std::cin >> x;
					// Contacts[pos].phoneNumber = x;
					 
					 subpos = findArrPos(x);
					 if (subpos != -1) 
					 {	
						 if (Contacts[pos].phoneNumber == x)
						 {
							 std::cout << "修改的号码与修改最初的号码相同\n";
							 PhoneIf = false;
							 PhoneIsSim = false;
						 }
						 else
						 {
							 tempPhone = x;
							 std::cout << "联系人中已有其他号码重复，如果不再修改该号码信息，两者冲突，无效修改\n";
							 PhoneIf = true;
							 PhoneIsSim = true;
						 }
					 }
					 else
					 {
						 tempPhone = x;
						 PhoneIf = true;
						 PhoneIsSim = false;
						 std::cout << "已修改联系人电话";
						 std::cout << "姓名:" << Contacts[pos].name 
							 << "\n" << "电话:" << tempPhone << '\n'
							 << "邮箱:" << Contacts[pos].mailAddr << '\n';
					 }
					 system("pause");
				 }
				 break;
				 case 3:
				 {
					 std::cout << "输入要修改的邮箱:";
					 std::string x;
					 std::cin >> x;
					 Contacts[pos].mailAddr = x;
					 std::cout << "已修改联系人邮箱\n";
					 changeShow(pos);
					 system("pause");
				 }
					 break;
				 case 4:
				 {
					 ifBreak = false;
				 }
				 break;
				 default:
				 {
					 std::cout << "无效选择，重新选择\n";
					 system("pause");
				 }
					 break;
				 }

			}
			if (PhoneIf)
			{
				if (PhoneIsSim)
				{
					//跟别的联系人电话号码相同，不需要处理
				}
				else
				{
					Contacts[pos].info = EMPTY;
					SubAdd(Contacts[pos].name, tempPhone, Contacts[pos].mailAddr);
				}
			}
			std::cout << "修改联系人信息完成\n";
			//system("pause");
		}
		else
		{
			std::cout << "没有该联系人\n";
		}
	}

	void PhoneContact::changeShow(const long int& pos)
	{
		if(pos!=-1)
		std::cout << "姓名:" << Contacts[pos].name << "\n" << "电话:" << Contacts[pos].phoneNumber << '\n' << "邮箱:" << Contacts[pos].mailAddr << '\n';
		else
		{
			std::cout << "没有要修改的联系人\n";
		}
	}
