#ifndef PhoneContact_H_
#define PhoneContact_H_

#include"Myinput.h"

#include<vector>
#include<string>
class PhoneContact
{
private:

	//散列表使用的质数大小
	int priNum[10] = { 7,29,71,109,173,211,283,317,383,421 };
	//  双散列使用的R大小
	int RpriNum[10] = { 5,19,61,97,163,199,271,293,353,401 };
	enum EntryType
	{
		ACTIVE,
		EMPTY,
		DELETED
	};
	struct contact
	{
		std::string name;
		std::string phoneNumber;
		std::string mailAddr;
		EntryType info = EMPTY;
		contact() {};
		contact(std::string &_name,std::string &_phoneNumber,std::string &_mailAddr) {
			name = _name;
			phoneNumber = _phoneNumber;
			mailAddr = _mailAddr;
		}
		/* contact(contact& rhs)
		{
			 info = rhs.info;
			 name = rhs.name;
			 phoneNumber = rhs.phoneNumber;
			 mailAddr = rhs.mailAddr;
		}*/
		contact operator =(const contact& rhs)
		{
			this->info = rhs.info;
			this->mailAddr = rhs.mailAddr;
			this->name = rhs.name;
			this->phoneNumber = rhs.phoneNumber;
			return *this;
		}
		
	};

	//联系人存储
	std::vector<contact>Contacts;
	//临时联系人存储，用于再散列扩张的时候
	std::vector<contact>tempContacts;
	//记录元素数量
	long int currentSize=0;
	// 记录再散列次数
	int changeCounter = 0;
	
private:
	//双散列对应的函数
	unsigned int hash(const std::string& key);
	unsigned int hash2(const std::string& key);

	//查找空的坐标，偏移量
	long int findEmptyPos(const std::string& key);
	//查找联系人群组中已有的信息
	long int findArrPos(const std::string& key);
	//判定是否要再散列
	bool ifRehash();
	//再散列操作
	void rehash();
	//全部置空
	void makeEmpty();

//	void change(const std::string& key);、
	//菜单选项
	int menuChoise();
	void menu();
	//用于修改信息的时候，修改电话号码后的散列
	void SubAdd(const std::string _name, std::string _phoneNumer, std::string _mailAddr);
	//用于修改信息的时候的显示
	void changeShow(const long int& pos);
public:
	PhoneContact();
	//读取初始信息
	void initFromFile(const std::string fileLoad);
	//增加联系人信息
	void add(const std::string _name,std::string _phoneNumer,std::string _mailAddr);
	void find(const std::string &key);
	//删除
	void reserve(const std::string& key);
	void show();
	//修改联系人
	void changeContact(const std::string& key);
};

#endif