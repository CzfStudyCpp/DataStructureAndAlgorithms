#ifndef Mylist_H_
#define Mylist_H_
#include<initializer_list>
#include<string>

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
	//时间复杂度为O(n);
	void print();

	//重置指定大小
	//时间复杂度为O(n);
	void resize(const unsigned int &x);

	//追加元素
	//时间复杂度一般情况下为常数操作，但是如果需要扩容，那么就是O(n);
	void append(const DataClass &x);

	//第一个元素，pos就为1，以此类推，返回所在元素
	//时间复杂度：常数操作;
	DataClass find(const unsigned & pos);

	//时间复杂度为常数操作;
	bool isEmpty();

	//时间复杂度为常数操作;
	unsigned  int length();
	
	//第几个元素，pos就等于多少
	//时间复杂度最好情况下是常数操作，插入末尾位置，插入前面的则为O(n);需要扩容的时候O(2n)
	void insert(const unsigned & pos, const DataClass& x);

	//移除指定位置的元素
	//时间复杂度最好情况下是常数操作，删除末尾位置，最坏就是删除前面的元素，造成O(n)；
	void remove(const unsigned & pos);

	//返回指定元素的位置
	//时间复杂度最好情况下是常数操作，最坏就是遍历的元素，造成O(n)；
	long  int  at(const DataClass &x);

	//时间复杂度是常数操作
	DataClass operator [](const unsigned int index);
	DataClass *operator ()(const unsigned int index);
private:
	
};
#endif

