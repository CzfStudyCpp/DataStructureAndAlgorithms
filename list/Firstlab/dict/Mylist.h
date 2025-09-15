#ifndef Mylist_H_
#define Mylist_H_
#include<initializer_list>
#include<string>
//学号： 202230480267 名字：陈志福 完成时间：10月14日
//针对字典的mylist类，与上一个差别不大
template<typename DataClass>
class Mylist
{
private:
	unsigned  int theMaxSize;//当前最大的容量
	unsigned  int theCurrentSize;//当前的元素数量
	DataClass* arr;
public:
	//默认构造函数
	Mylist();
	~Mylist();
	//用户自定义大小
	Mylist(const unsigned int& theInitSize);
	//使用初始化列表实现初始化构造函数
	Mylist(std::initializer_list<DataClass>dataArr);
	//通过读取数据文件，一个参数为文件路径，一个参数为要读取的数据条数，实现部分文件数据初始化对象
	Mylist(const std::string FileRoad, const unsigned  int x);
	//打印
	void print();
	//重置指定大小
	void resize(const unsigned int &x);
	//追加元素
	void append(const DataClass &x);
	//第一个元素，pos就为1，以此类推，返回所在元素
	DataClass find(const unsigned & pos);

	bool isEmpty();

	unsigned  int length();
	//第几个元素，pos就等于多少
	void insert(const unsigned & pos, const DataClass& x);
	//移除指定位置的元素
	void remove(const unsigned & pos);
	//返回指定元素的位置
	long  int  at(const DataClass &x);
	//返回指定元素
	DataClass operator [](const unsigned int index);
	//返回指定元素指针
	DataClass *operator ()(const unsigned int index);

private:
	
};
#endif

