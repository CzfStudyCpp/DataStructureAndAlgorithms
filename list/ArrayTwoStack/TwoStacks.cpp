#include<iostream>

/*
			题目要求一个数组实现两个栈
			需求解析：为什么要一个数组实现两个栈，本质上就是为了实现最大化的利用一个数组的空间，不造成内存浪费
			逻辑结构：
			为了实现这个需求，我们可以采用指针动态分配空间
			共采用两个指针，一个指针指向数组的头部，一个指针指向数组的尾部，当两个指针相遇时候，就表明数组已经满了
			可以选择扩容，也可以重新创建一个栈，重新分配空间
			
			编写一个栈类，实现题目要求，由这个类完成对这个共享数组的操作
			
			这段代码实现了使用一个数组来实现两个栈的功能。下面是它的逻辑结构和存储结构：

			逻辑结构：

			程序包含两个栈，前端栈（ahead stack）和后端栈（rear stack）。
			每个栈支持两个主要操作：push（入栈）和 pop（出栈），分别用于在栈顶插入元素和从栈顶删除元素。
			这两个栈共享同一个数组，并使用两个下标 ahead 和 rear 来管理数组中的元素。
			ahead 用于前端栈，rear 用于后端栈。它们的初始值都为 -1，表示栈为空。
			当 ahead 和 rear 相遇，或者其中一个下标走到数组的另一端时，表示数组已满，需要执行扩容操作。
			append 方法用于数组扩容，将原数组的元素移动到新的数组中，并将 ahead 和 rear 调整到正确的位置。
			存储结构：

			存储结构基于一个动态分配的数组，用于存储栈元素。
			代码中使用了以下成员变量：
			arr：一个指向存储元素的数组。
			ahead：整数，前端栈的栈顶下标，初始值为 -1。
			rear：整数，后端栈的栈顶下标，初始值为 -1。
			theSize：长整数，表示数组的当前容量，初始值为 2。
			当数组需要扩容时，会创建一个新的数组 newArr，将元素从旧数组复制到新数组中，然后交换 arr 和 newArr 数组，以及更新 theSize 和 rear。
			ifAppendRear 是一个布尔值，用于标志在进行数组扩容时是否需要对 rear 进行特殊处理。
			算法伪代码实现：
		类 ArraysStack<T>:
    私有成员变量：
        arr: T 类型的数组，用于存储栈元素
        ahead: 整数，前端栈的栈顶下标，初始值为 -1
        rear: 整数，后端栈的栈顶下标，初始值为 -1
        theSize: 长整数，数组的当前容量，初始值为 2

    构造函数 ArraysStack():
        初始化数组 arr 和 ahead、rear
        设置 theSize 为 2

    构造函数 ArraysStack(size: 整数):
        初始化数组 arr 和指针 ahead、rear
        设置 theSize 为传入的 size

    方法 initArray():
        创建数组 arr，大小为 theSize，分配内存空间
        初始化 ahead 和 rear 为 -1

    方法 push_ahead(x: T):
        如果 (ahead + 1 不等于 rear 且 ahead + 1 < theSize):
            将元素 x 压入数组 arr 的 ahead 位置
            增加 ahead 的值
        否则如果 (ahead + 1 等于 rear 或 ahead + 1 等于 theSize):
            调用方法 append() 扩容数组
            如果 rear 不等于 -1，则增加 rear 的值
            将元素 x 压入数组 arr 的 ahead 位置
            增加 ahead 的值

    方法 pop_ahead():
        如果 ahead 大于等于 0：
            获取数组 arr 中 ahead 位置的元素保存在 tempData 中
            减小 ahead 的值
            返回 tempData
        否则：
            输出错误信息 "前端栈为空，请先push再pop"

    方法 push_rear(x: T):
        输入：要插入的元素 x
        输出：无

        如果 rear 等于 -1 且 ahead 不等于 (theSize - 1)：
            将 rear 设置为 (theSize - 1)。
            将 arr[rear] 设置为 x。
        否则，如果 rear 不等于 -1 且 rear - 1 不等于 -1 且 rear - 1 不等于 ahead：
            将 arr[--rear] 设置为 x。
        
        否则，如果 ahead 等于 (theSize - 1) 或 rear - 1 等于 ahead 或 rear - 1 等于 -1：
            调用 append() 方法。
            将 arr[--rear] 设置为 x。

    方法 pop_rear():
        如果 ahead 大于等于 rear：
            输出错误信息 "pop后端元素出错."
        否则：
            如果 rear 小于 theSize：
                获取数组 arr 中 rear 位置的元素保存在 tempData 中
                增加 rear 的值
                返回 tempData

    方法 append():
        创建新的数组 newArr，大小为 theSize 的两倍
        如果 ahead 不等于 -1：
            复制数组 arr 中前端部分到新数组 newArr
        如果 rear 不等于 -1：
            设置 newSize 为 theSize 的两倍
            设置 tempRear 为 theSize
            循环 (从 (theSize - rear) 到 1)：
                将数组 arr 中的元素移动到新数组 newArr 中
            设置 rear 为 theSize + rear
        交换 arr 和 newArr 数组
        更新 theSize 为 theSize 的两倍
        释放 newArr 数组的内存空间

    析构函数 ~ArraysStack():
        释放数组 arr 的内存空间

    主函数 main():
        用来对代码的测试






	


*/

template<class Object>
class ArraysStack
{
private:
	 Object* arr;
	 int  ahead;
	  int rear;
	 long int theSize;
	 //判断rear为-1时，append操作需要对rear使用哪种加法
	 bool ifAppendRear = false;
public:
	//构造函数，提供一个带参和一个不带参的，支持使用者对数组进行自主开辟
	ArraysStack();
	ArraysStack(int size);
	//初始化数组
	void initArray();
	//执行前端部分操作
	void push_ahead(const Object &x);
	Object pop_ahead();
	//执行后端部分操作
	void push_rear(const Object& x);
	Object pop_rear();
	//增加元素
	void append(const bool &ifAppendREAR );
	//展示栈的元素，
	void show_ahead();
	void show_rear();
	//检查下标是否越界，debug时候用来检查
	void check() const;
	~ArraysStack();
};

template<class Object>
ArraysStack<Object>::ArraysStack():theSize(2)
{
	initArray();
}

template<class Object>
ArraysStack<Object>::ArraysStack(int size):theSize(size)
{
	initArray();
}

template<class Object>
void ArraysStack<Object>::initArray()
{
	arr = new Object[theSize];
	ahead = -1;
	rear =-1;
}

template<class Object>
void ArraysStack<Object>::push_ahead(const Object& x)
{
	//很明显的是，前端部分受rear的限制并没有很高，所以扩容起来很方便
	if (ahead + 1 != rear&&ahead+1<theSize)
		arr[++ahead] = x;
	else if((ahead+1==rear)||(ahead+1==theSize))
	{
		append(ifAppendRear);//扩容
		
		arr[++ahead] = x;
	}

}
//弹出前端元素
template<class Object>
Object ArraysStack<Object>::pop_ahead()
{
	if (ahead >= 0)
	{
		Object tempData = arr[ahead];
		ahead--;
		return tempData;
	}
	else
		std::cerr << "前端栈为空，请先push再pop" << std::endl;
}

template<class Object>
void ArraysStack<Object>::push_rear(const Object& x)
{

		//后端栈比较复杂，
		//初始状态，判断后端栈是否存在，而且前端栈是否占用了整个空间
	if (rear == -1 && ahead != (theSize - 1))
	{
		rear = theSize - 1;
		arr[rear] = x;
		//rear--;
	}
	//中间状态，判断是否在中间位置，是否与前端栈相遇
	else if (rear != -1 && rear != 0 && rear - 1 != ahead)
	{
		arr[--rear] = x;
	}
	//满栈状态，判断栈是否满了，然后进行扩容
	
	else if (ahead == (theSize - 1) &&rear==-1)
	{
		//此时对应的是前端栈占用了空间，而后端栈没占用一个的情况
		ifAppendRear = true;
		append(ifAppendRear);
		arr[--rear] = x;
		//使用完毕进行还原，虽然一般不需要
		ifAppendRear = false;
	}
	else if (rear == 0||rear-1==ahead)
	{
		append(ifAppendRear);
		arr[--rear] = x;
	}
}


template<class Object>
Object ArraysStack<Object>::pop_rear()
{
	if (ahead >= rear)
	{
		std::cerr << "pop后端栈元素出错，请确保所弹出的后端栈不为空" << std::endl;
		return 0;
	}
	else if (rear < theSize)
	{
		Object tempData = arr[rear];
		rear++;
		return tempData;
	}
	else
	{
		std::cerr << "pop后端栈元素出错，请确保所弹出的后端栈是否已空" << std::endl;
		return 0;
	}
	
}
//对栈空间进行扩容
template<class Object>
void ArraysStack<Object>::append(const bool &ifAppendREAR)
{
	//如果依次只增加一个元素空间，如果多次扩容，那么就会延缓程序运作
	//无论容量大小，翻2倍，可以应付很多场景
	Object* newArr = new Object[theSize*2];
	
	if (ahead != -1)
	{
		for (int i = 0; i <= ahead; i++)
			newArr[i] = std::move(arr[i]);
	}
	//标准库函数的使用，move和swap，能够减少性能上的损失，这在vector算法设计对数组扩容里使用，对栈也可以使用
	//本质上两者都是数组实现
	
	if (rear != -1)
	{
		long int newSize = theSize * 2;
		long int tempRear = theSize;

		for (long int i = (theSize-rear); i > 0; i--)
		{
			newArr[--newSize] = std::move(arr[--tempRear]);
		}
		
	}
	//交换指针
	std::swap(arr, newArr);
	if (rear != -1)
	{
		rear +=theSize;
		
	}
	else if (rear == -1 && ifAppendREAR)
	{
		rear = (theSize * 2) ;
		
	}
	theSize *= 2;
	//std::cout << "执行了扩容函数\n";
	delete[]newArr;
}
template<class Object>
void ArraysStack<Object>::show_ahead()
{
	if (ahead == -1 || (ahead<theSize&&ahead >= rear))
	{
		std::cerr<< "请确保前端栈不为空或者栈是否已满\n";
	}
	else
	{
		for (int i = ahead; i >= 0; i--)
		{
			std::cout << arr[i] << " ";
		}
		std::cout << std::endl;
	}
}
template<class Object>
void ArraysStack<Object>::show_rear()
{
	if (rear>=theSize || rear <= ahead)
	{
		std::cerr << "请确保后端栈不为空或者栈是否已满\n";
	}
	else
	{
		//std::cout << rear << std::endl;
		for (int i = rear; i <theSize; i++)
		{
			
			std::cout << arr[i] << " ";
			//std::cout << i << std::endl;
		}
		std::cout << std::endl;
	}
}
template<class Object>
void ArraysStack<Object>::check()const
{
	std::cout << "ahead值为" << ahead << std::endl;
	std::cout << "rear值为" << rear << std::endl;
	std::cout << "theSize为：" <<theSize << std::endl;
}
//释放空间，避免内存泄漏
template<class Object>
ArraysStack<Object>::~ArraysStack()
{
	delete [] arr;
}


int main()
{

	//在这里对代码进行测试
	const int testData = 20;
	const int testShort = 3;
	ArraysStack<int>stacks(5);
	
	
	for (int i = 0; i < testData*testShort; i++)
		stacks.push_ahead(i + 1);
	
	
	
	for (int i = 1; i <=testData*testShort; i++)
		stacks.push_rear( i);
	
//	stacks.check();
		for (int i = 0; i < testData*testShort; i++)
			stacks.push_ahead(i + 1);

		//stacks.check();
		for (int i = 0; i < testData; i++)
			stacks.pop_ahead();
	
		
		for (int i = 0; i < testData; i++)
			stacks.pop_ahead();

		for (int i = 0; i < testData * testShort; i++)
			stacks.push_ahead(i + 1);

		for (int i = 1; i <= testData * testShort; i++)
			stacks.push_rear(i);

		for (int i = 0; i < testData; i++)
			stacks.pop_rear();
		
		for (int i = 0; i < testData; i++)
			stacks.pop_ahead();
	/*	for (int i = 0; i < testData; i++)
			stacks.pop_ahead();
		for (int i = 0; i < testData; i++)
			stacks.pop_ahead();
		for (int i = 0; i < testData; i++)
			stacks.pop_ahead();
		for (int i = 0; i < testData; i++)
			stacks.pop_rear();
		for (int i = 0; i < testData; i++)
			stacks.pop_rear();*/
	//	stacks.check();
		stacks.show_ahead();
		stacks.show_rear();
	
}