#include "Dict.h"
#include<Windows.h>
#include<fstream>
#include<string>
#include<utility>
#include <typeinfo>
#include"Arecord.h"
#include <typeinfo>
//学号： 202230480267 名字：陈志福 完成时间：10月14日
template<typename key, typename val>
 Dict<key, val>::Dict()
{
}

 template<typename key, typename val>
 Dict<key, val>::~Dict()
 {
	 keys.resize(0);
	 bookList.resize(0);
 }
 
 //展示所有成员
 template<typename key, typename val>
 void Dict<key, val>::show()
 {
	 system("cls");
	 unsigned int cap;
	 if (!bookList.isEmpty())
	 {
		 cap = bookList.length();
		
		 for (int i = 0; i < cap; i++)
		 {
			 //std::cout << "执行了show函数\n";
			 if(bookList(i)->getIfRemove())
			 std::cout << bookList[i] << '\n';
		 }
		 system("pause");
		 system("cls");
	 }
	 else
	 {
		 std::cout << "当前库存为空，请先增加库存：\n";
		 system("pause");
		 system("cls");
	 }
 }

 template<typename key, typename val>
 val Dict<key, val>::find(const key& _key)
 {
	 //获取key的位置，大于等于1表示有
	 long int pos = keys.at(_key);
	 if (pos >= 1) {
		 if (bookList(pos-1)->getIfRemove()) {
			 std::cout << "你查找的当前对象信息为：\n";
			 std::cout << bookList[pos - 1];
			 return bookList(pos - 1)->getValue();
		 }
		 else {
			 std::cout << "该对象已下架\n";
		 }
	 }
	 else {
		 std::cerr << "没有该对象,请确认输入信息正确\n"<<"或藏库已清空\n";
	 }
	 system("pause");
	 system("cls");
	 return val();
	
 }

 template<typename key, typename val>
 void Dict<key, val>::insert(const key& _key, const val& x)
 {
	 KVPair<key, val>*p=new KVPair<key, val>(_key, x);
	 keys.append(_key);
	 bookList.append(*p);
	
 }

 template<typename key, typename val>
 void Dict<key, val>::add(const key& _key, const val& x)
 {
	 //获取位置
	 long int pos = keys.at(_key);
	 if (pos != -1)
	 {
		 //如果增加已下架的书，直接移除下架标记即可
		 long int subpos = takenKeys.at(_key);
		 if (subpos != -1)
		 {
			 takenKeys.remove(subpos);
			 bookList(pos - 1)->setOff(true);
			 std::cout << "已增加上架对象，序列号为：" << _key << '\n'
				 << "对象信息为:\n" << x << "\n";
		 }
		 else
		 {
			 std::cout << "已有对象，不能增加\n";
		 }
	 }
	 else
	 {
		 KVPair<key, val>* p = new KVPair<key, val>(_key, x);
		 keys.append(_key);
		 bookList.append(*p);
		 std::cout << "已增加上架对象，序列号为：" << _key << '\n'
			 << "对象信息为:\n" << x << "\n";
	 }
	
	 system("pause");
	 system("cls");
 }

 template<typename key, typename val>
 void Dict<key, val>::takenOff(const key& k)
 {
	 long int pos=keys.at(k);
	 if (pos != -1)
	 {
		 if (takenKeys.at(k)!=-1)
		 {
			 std::cout << "之前已经下架过了\n";
		 }
		 else
		 {
			 takenKeys.append(k);
			 bookList(pos - 1)->setOff(false);
		 }
	 }
	 else
		 std::cout << "藏库没有该序列对象，请确认输入信息正确\n";

	 system("pause");
	 system("cls");
}

 template<typename key, typename val>
 void Dict<key, val>::remove(const key& k)
 {
	 long int pos = keys.at(k);
	 //删除图书的序列号
	
	 if (pos != -1)
	 {
		 keys.remove(pos);
		 bookList.remove(pos);
		 std::cout << "已经删除" << k << "序列的对象\n";
	 }
	 else
	 {
		 std::cout << "书库中没有" << k << "序列的对象\n";
	 }
	 system("pause");
	 system("cls");
 }

 template<typename key, typename val>
 void Dict<key, val>::clear(const std::string& rhs)
 {
	 if (rhs =="ALL" || rhs == "all" || rhs=="any" || rhs =="all books" || rhs == "All books")
	 {
		 bookList.resize(0);
		 keys.resize(0);
		 std::cout << "已清理全部对象\n";
	 }
	 else if (rhs == "taken off books" || rhs == "all taken off books" || rhs == "any taken off books")
	 {
		 unsigned int len = takenKeys.length();
		 //unsigned int j;
		 if (len > 0)
		 {
			 for (unsigned int i = 0; i < len; i++)
			 {
				 remove(takenKeys[i]);
			 }
			 std::cout << "已清理全部已下架的对象\n";
		 }
		 else
		 {
			 std::cout << "为空，没有下架对象\n";
		 }
	 }
	 system("pause");
	 system("cls");
 }

 template<typename key, typename val>
 void Dict<key, val>::saved(const std::string file)
 {
	 std::ofstream fout;
	 fout.open(file);
	 if (!fout.is_open()) {
		 std::cerr << "open file fail!\n";
		 exit(-1);
	 }
	 for (unsigned int i = 0; i < bookList.length(); i++)
		 fout << bookList(i)->getValue();

	 fout.close();
	 std::cout << "图书信息已更新存档\n";

	 system("pause");
	 system("cls");
 }
