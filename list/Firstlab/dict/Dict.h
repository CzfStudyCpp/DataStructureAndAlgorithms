#ifndef Dict_H_
#define Dict_H_
#include<string>
#include<iostream>
#include"Myinput.h"
#include"Arecord.h"
#include"Mylist.hpp"
#include"Dictionary.h"
#include"KVPair.h"

//学号： 202230480267 名字：陈志福 完成时间：10月14日
template<typename key,typename val>
class Dict:Dictionary<key,val>
{
private:
	//存放书的表
	Mylist<KVPair<key, val>>bookList;
	//保存当前的key，更好地检索
	Mylist<key>keys;
	//记录下架的序列，更好地实现下架key的处置
	Mylist<key>takenKeys;
	
public:
	Dict();
	~Dict();
	//void initFromFile(const std::string loacalFile);
	void show();
	val find(const key& _key);
	void insert(const key& _key, const val& x);
	void add(const key& _key, const val& x);
	//图书下架，不删除，仍有图书的序列，只是标记其已经下架
	void takenOff(const key& k);
	//对图书删除，删除它的图书序列
	void remove(const key& k);
	void clear(const std::string& rhs);
	void saved(const std::string file);
};


#endif