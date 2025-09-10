#include<iostream>

/*
		题目的第二个要求使用链表实现，由于题目要求实现前端插入，
		
		那么我们只需要使用向链表就可以实现题目的要求

		需求分析：如果只是单纯的插入前端，那么只需要一个单向链表，但是题目要求find函数查找
		然后移动到前端，那么我们就需要使用双向链表，使用双向链表的原因是，当移动一个节点到前端的时候
		我们需要把这个断掉的地方进行连接，就是这个节点的上一部分和下一部分进行连接，那么就必须使用
		双向链表才能使该节点的上一个节点和下一个节点相互联系起来
		逻辑结构：

			LinkedList 类是链表的主要逻辑结构，包含一个指向头节点和尾节点的指针。
			每个节点（Node）包含一个存储数据的字段，以及指向前一个节点和后一个节点的指针。
			LinkedList 类包括以下方法：
			initNode() 用于初始化链表，创建头节点和尾节点。
			insert(const Object& x) 允许在链表的前端插入一个新元素。
			find(const Object& x) 查找链表中具有特定数据值 x 的节点，并将其移到链表的前端。
			show() 用于显示链表中的所有元素。

			存储结构：

			链表的存储结构由节点组成，每个节点包含以下部分：

			数据 (data)：存储节点的有效数据。
			前一个节点指针 (prev)：指向链表中前一个节点的指针。
			后一个节点指针 (next)：指向链表中后一个节点的指针。
			头节点 (head) 和尾节点 (tail) 是链表的特殊节点，它们不包含有效数据。
			头节点的 next 指针指向链表的第一个节点，尾节点的 prev 指针指向链表的最后一个节点。

			在逻辑结构中，创建了一个双向链表，可以在前端插入元素并查找特定元素，然后将其移到前端。
			insert 方法在链表的前端插入新元素，并且 find 方法查找具有特定数据值的元素并将其移到链表的前端。
			最后，show 方法用于显示链表中的所有元素。



		算法伪代码实现：
			类 LinkedList<T>:
		节点<T> head, tail

		构造函数 LinkedList():
			调用 初始化节点()

		方法 初始化节点():
			head = 新建 节点()
			tail = 新建 节点()
			head.data = 0
			head.next = 空
			head.prev = 空
			tail.next = 空
			tail.prev = 空

		方法 插入(x: T):
			新节点 = 新建 节点(x)
			如果 head.next == 空:
				临时节点 = tail
				tail = 新节点
				head.next = tail
				tail.prev = head
				tail.next = 空
				删除 临时节点
			否则:
				新节点.next = head.next
				新节点.prev = head
				head.next.prev = 新节点
				head.next = 新节点

		方法 查找(x: T):
			当前节点 = head.next
			是否找到 = 假
			当前节点不为空:
				如果 当前节点.data == x:
					当前节点.prev.next = 当前节点.next
					如果 当前节点.next 不为空:
						当前节点.next.prev = 当前节点.prev
					临时节点 = 当前节点
					当前节点 = 当前节点.next
					临时节点.prev = head
					临时节点.next = head.next
					head.next.prev = 临时节点
					head.next = 临时节点
					是否找到 = 真
				否则:
					当前节点 = 当前节点.next
			如果 未找到:
				输出 "没有所找元素"

		方法 显示():
			当前节点 = head.next
			当前节点不为空:
				输出 当前节点.data
				当前节点 = 当前节点.next

	结构体 节点<T>:
		T data
		节点<T> prev, next

		构造函数 节点(data: T):
			this.data = data
			prev = 空
			next = 空

			关于这段代码的运行时间复杂度，很明显的是：
			由链表执行的每一个操作
			都是依次进行的线性操作，每段操作都是常数时间操作，时间复杂度为O(1);

*/

template<class Object>
class LinkedList
{
private:
	struct Node {
		Object data;
		Node* prev;  //指向上一个节点
		Node* next;

		Node(const Object& x = Object{}) :data(x), prev(nullptr), next(nullptr) {};
		Node(Object&& x) :data(x), prev(nullptr), next(nullptr) {};
		//重载赋值运算符，通过人为设计赋值，清晰明朗，避免产生其他错误
		Node& operator =(const Node* rhs)
		{
			if (this != rhs)
			{
				this->data = rhs->data;
				this->next = rhs->next;
				this->prev = rhs->prev;
			}
			return *this;
		}
	};
	//一个头节点，一个尾部节点
	Node* head;
	Node* tail;

public:
	//初始化空链表
	LinkedList();
	void initNode();

	//前端插入方法
	void insert(const Object& x);
	void find(const Object& x);
	void show();
};

template<class Object>
LinkedList<Object>::LinkedList()
{
	initNode();
}

template<class Object>
void LinkedList<Object>::initNode()
{
	//规定头节点不记录有效数据
	head = new Node;
	tail = new Node;
	head->data = 0;
	head->next = nullptr;
	head->prev = nullptr;
	tail->next = nullptr;
	tail->prev = nullptr;
	
}
//插入到前端，只需区分链表是否为空，始终保持head和tail的地位
template<class Object>
void LinkedList<Object>::insert(const Object& x)
{
	Node* newNode = new Node(x);

	if (head->next == nullptr)
	{
		Node* temp = tail;
		tail = newNode;
		head->next = tail;
		tail->prev = head;
		tail->next = nullptr;
		delete temp;
	}
	else
	{
		newNode->next = head->next;
		newNode->prev = head;
		head->next->prev = newNode;
		head->next = newNode;
	}

}
//查找data为x的节点，并把这个节点插入到前端
template <class Object>
void LinkedList<Object>::find(const Object& x)
{
	Node* p = head->next;
	bool check = false;
	while (p != nullptr)
	{
		if (p->data == x)
		{
			
			p->prev->next = p->next;
			//要检查是否为最后一个节点，避免冲突
			if (p->next != nullptr)
				p->next->prev = p->prev;

			Node* temp = p;
			p = p->next;
			temp->prev = head;
			temp->next = head->next;
			head->next->prev = temp;
			head->next = temp;
			check = true;
		}
		else
		{
			p = p->next;
		}
	}
	if(!check)
	std::cout << "没有所找元素\n";
}
//show检测输出，检测是否有问题
template<class Object>
void LinkedList<Object>::show()
{
	Node* p = head->next;
	if (!p)
		std::cerr << "链表为空，请对链表进行增加操作" << std::endl;
	while (p!=nullptr)
	{
		std::cout << p->data << " ";
		p = p->next;
	}
	std::cout << std::endl;
}

int main()
{
	LinkedList<int>test;
	test.show();
	for(int i=0;i<10;i++)
		test.insert(i+1);
	for (int i = 0; i < 10; i++)
		test.find(i);
		
	test.show();
}