#ifndef HUFFMAN_H_  
#define HUFFMAN_H_
#include<vector>
#include<map>
#include<iostream>
class Huffman
{
private :
	//霍夫曼树的节点
	struct HuffmanNode
	{
		 int weight;
		char data ;
		HuffmanNode* leftNode = nullptr;
		HuffmanNode* fatherNode = nullptr;
		HuffmanNode* rightNode = nullptr;
		int code;
		std::vector<int>path;
		HuffmanNode();
		HuffmanNode(char _data, int counter);
		HuffmanNode(const HuffmanNode& other);
		HuffmanNode& operator=(const HuffmanNode& other);
	};
	//适用于charArr的结构体，用于对电报数据的处理
	struct charCount {
		char data;
		int counter = 0;
		std::vector<int>charCode;

		charCount() {};

		charCount(const char& rhs, const int count)
		{
			data = rhs;
			counter = count;
		}

		charCount(const charCount& rhs)
		{
			this->counter = rhs.counter;
			this->data = rhs.data;
		}
		charCount operator =(const charCount& rhs)
		{
			this->counter = rhs.counter;
			this->data = rhs.data;
			return *this;
		}
	};
	//当前节点数量

	unsigned int currentSize;
	//节点队列
	std::vector<HuffmanNode*>array;
	//字符队列
	std::vector<charCount>charArr;
	//编码散列表
	std::map<char, std::vector<int>>char_code;

	//建立二叉堆,最小堆
	void buildHeap();
	//实行下滤
	void percolateDowm(unsigned int hole);
	//检测字符是否在charArr中
	bool contain(const char& c);
	//bool contain(const char& c);
	void insert(HuffmanNode* rhs);
	//得到最小节点
	void deleteMin();
	//建立树
	void buildTree();

	HuffmanNode* root = nullptr;
	//进行编码
	int Code(HuffmanNode*rhs);
	//查找
	HuffmanNode* find(HuffmanNode*rhs,const char Data);
	//记录编码
	void recordAccount();
public:
	
	Huffman();
	Huffman(const std::vector<char>& arr);

	void translateHuffmanCode(std::vector<char>& arr);

	void printCode();
	//解码
	void decode(const std::vector<int>& encodedBits);
	friend std::ostream &operator<< (std::ostream &os,std::vector<int>&spath);
};
#endif // ! 
