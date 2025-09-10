#include "Mylist.h"
#include<utility>
#include<iostream>
#include<fstream>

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

	std::cout << "当前元素数量为：" << theCurrentSize <<" " << "最大容量为：" << theMaxSize << '\n';
	for (long int i = 0; i < theCurrentSize;i++)std::cout << arr[i] << '\n';
}

template<typename DataClass>
void Mylist<DataClass>::resize(const unsigned int& x)
{
	if (x < 0)std::cerr << "the input size data is negative!";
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
	if (x < theCurrentSize)
	{
		theCurrentSize = x;
	}
	if (x < theMaxSize)
	{
		std::cout << "完成了一次缩容操作\n";
	}
	else if (x > theMaxSize)
	{
		std::cout << "完成了一次扩容操作\n";
	}
		theMaxSize = x;
}

template<typename DataClass>
void Mylist<DataClass>::append(const DataClass& x)
{
	if (theMaxSize == 0)
	{
		theMaxSize = 5;
		resize(theMaxSize);
	}
	else if (theCurrentSize == theMaxSize)resize(theMaxSize * 2);
	arr[theCurrentSize++] = x;
	std::cout << "完成了append操作\n";
	print();
}

template<typename DataClass>
DataClass Mylist<DataClass>::find(const unsigned & pos)
{
	
	if (pos - 1 < theCurrentSize)
	{
		std::cout << "find 操作成功\n";
		return arr[pos - 1];
	}
	std::cout << "find 操作失败\n";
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
	if (pos > theCurrentSize)
	{
		//std::cout << "invalid pos,the list has not such pos\n";
		std::cout << "插入操作失败，是一个越界值\n";
	}
	else
	{
		// 如果为0，设置为5
		if (theMaxSize == 0)
		{
			theMaxSize = 5;
			resize(theMaxSize);
		}
		//扩容翻倍
		else if (theCurrentSize == theMaxSize)resize(theMaxSize * 2);
		//进行数据的调整
		unsigned  p1 = theCurrentSize - 1;
		unsigned  p2 = pos - 1;
		for (; p1 >= p2; p1--)
			arr[p1 + 1] = arr[p1];

		arr[p2] = x;
		theCurrentSize++;
		std::cout << "插入操作成功\n";
	}
	print();
}

template<typename DataClass>
void Mylist<DataClass>::remove(const unsigned & pos)
{
	//删除第pos个元素
	if (pos > theCurrentSize)
	{
		std::cout << "删除失败，没有这样的元素!\n";

	}
	else
	{
		//将删除元素覆盖
		for (int j = pos - 1; j < theCurrentSize - 1; j++)
			arr[j] = arr[j + 1];
		theCurrentSize--;
		std::cout << "删除成功\n";
	}
	if (theCurrentSize <= (theMaxSize / 4))
		resize(theMaxSize / 2);
	print();
}

template<typename DataClass>
long int Mylist<DataClass>::at(const DataClass&x)
{
	//学号数据一般是无序存储，采用顺序检索
	for (unsigned int i = 0; i < theCurrentSize; i++)
	{
		//返回第几个元素，不返回实际的内存的相对偏移位置
		if (arr[i] == x)
		{
			std::cout << "at操作成功\n";
			return (i + 1);

		}
	}
	std::cout << "at操作失败,没有这样的元素\n";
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



