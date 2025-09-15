#include "Mylist.h"
#include<utility>
#include<iostream>
#include<fstream>
//学号： 202230480267 名字：陈志福 完成时间：10月14日
//这是上一个任务实现的表，不过多描述
//每一次插入删除，都把元素容量数量和全部元素打印出来，删除要会缩容
//默认初始十个元素容量
template<typename DataClass>
Mylist<DataClass>::Mylist():theMaxSize(10),theCurrentSize(0)
{
	arr = new DataClass[theMaxSize];
}

template<typename DataClass>
inline Mylist<DataClass>::~Mylist()
{
	delete[]arr;
}

template<typename DataClass>
Mylist<DataClass>::Mylist(const unsigned int& theInitSize):theMaxSize(theInitSize),theCurrentSize(0)
{
	arr = new DataClass[theMaxSize];
}
//使用初始化列表实现根据实例数据初始化
template<typename DataClass>
Mylist<DataClass>::Mylist(std::initializer_list<DataClass> dataArr)
{
	theMaxSize = dataArr.size();
	arr = new DataClass[theMaxSize];
	unsigned  int intdex = 0;
	for (DataClass member : dataArr)arr[intdex++] = member;
	theCurrentSize = intdex;
}

template<typename DataClass>
Mylist<DataClass>::Mylist(const std::string FileRoad, const unsigned   int x)
{
	theMaxSize = x;
	unsigned  int temp = x;
	unsigned  int index = 0;
	arr = new DataClass[theMaxSize];
	std::ifstream fin;
	fin.open(FileRoad);
	if (!fin.is_open()) {
		std::cerr<<"打开数据文件错误！";
		exit(-1);
	}
	while (temp > 0 && !fin.eof())
	{
		if (fin.eof()) {
			// 如果已到达文件结尾，跳出循环
			break;
		}
	
		fin >> arr[index++];
		temp--;
	}
	theCurrentSize = index;
	fin.close();
}

template<typename DataClass>
void Mylist<DataClass>::print()
{
	for (long int i = 0; i < theCurrentSize;i++)std::cout << arr[i] << '\n';
}

template<typename DataClass>
void Mylist<DataClass>::resize(const unsigned int& x)
{
	if (x < 0)std::cerr << "重置大小容量是个非法值!";
	else
	{
		DataClass* ptr = new DataClass[x];
		if (x >= theCurrentSize)
		{
			for (unsigned int i = 0; i < theCurrentSize; i++)
				ptr[i] = arr[i];
		}
		else
		{
			for (unsigned int i = 0; i < x; i++)
				ptr[i] = arr[i];
		}
		std::swap(arr, ptr);
		delete []ptr;
	}
	if (x<theCurrentSize) 
		theCurrentSize = x;
	
		theMaxSize = x;
	
}

template<typename DataClass>
void Mylist<DataClass>::append(const DataClass& x)
{
	if ( theMaxSize == 0)
	{
		theMaxSize = 5;
		resize(theMaxSize);
	}
	else if (theCurrentSize == theMaxSize)resize(theMaxSize * 2);
	arr[theCurrentSize++] = x;
}

template<typename DataClass>
DataClass Mylist<DataClass>::find(const unsigned & pos)
{
	if (pos-1 >= theCurrentSize)std::runtime_error("the find pos is not valid");
	if (pos -1< theCurrentSize)
		return arr[pos-1];
	
}

template<typename DataClass>
bool Mylist<DataClass>::isEmpty()
{
	if (theCurrentSize >= 1)return false;
	else return true;
}

template<typename DataClass>
unsigned  int Mylist<DataClass>::length()
{
	return theCurrentSize;
}

template<typename DataClass>
void Mylist<DataClass>::insert(const unsigned & pos, const DataClass& x)
{
	if (pos > theCurrentSize)std::cout << "插入坐标错误\n";
	else
	{

		if (theMaxSize == 0)
		{
			theMaxSize = 5;
			resize(theMaxSize);
		}
		else if (theCurrentSize == theMaxSize)resize(theMaxSize * 2);
		
			unsigned  p1 = theCurrentSize - 1;
			unsigned  p2 = pos - 1;
			for (; p1 >= p2; p1--)
				arr[p1 + 1] = arr[p1];

				arr[p2] = x;
				theCurrentSize++;
	}
}

template<typename DataClass>
void Mylist<DataClass>::remove(const unsigned & pos)
{
	//删除第pos个元素
	if (pos > theCurrentSize)std::cout << "删除失败，没有这样的pos值!\n";
	else
	{
		for (int j = pos - 1; j < theCurrentSize - 1; j++)
			arr[j] = arr[j + 1];
		theCurrentSize--;
	}
	if (theCurrentSize <= (theMaxSize / 4))
		resize(theMaxSize / 2);
}

template<typename DataClass>
long int Mylist<DataClass>::at(const DataClass&x)
{
	//学号数据一般是无序存储，采用顺序检索
	for (unsigned int i = 0; i < theCurrentSize; i++)
	{
		//返回第几个元素，不返回实际的内存的相对偏移位置
		if (arr[i] == x)return (i+1);
		
	}
	return -1;
}

template<typename DataClass>
inline DataClass Mylist<DataClass>::operator[](const unsigned int index)
{
	return *(arr+index);
}

template<typename DataClass>
inline DataClass* Mylist<DataClass>::operator()(const unsigned int index)
{
	return (arr+index);
}



