#include "Huffman.h"
#include<utility>
void Huffman::buildHeap()
{
	//二叉堆的下滤
	for (unsigned int i = currentSize / 2; i >= 1; i--)
	{
		percolateDowm(i);
	}
}

void Huffman::deleteMin()
{
	//得到最小权重的节点
	if (array.size() <= 0)
		return void(0);

	//HuffmanNode temp = array[1];
	array[1] = array[currentSize--];
	percolateDowm(1);
	
}
void Huffman::percolateDowm(unsigned int hole)
{
	//二叉堆的驱动程序，实行下滤
	unsigned int child;
	HuffmanNode *temp = array[hole];
	for (; hole * 2 <= currentSize; hole = child)
	{
		child = hole * 2;
		if (child != currentSize && array[child + 1]->weight < array[child]->weight)
			child++;
		if (array[child]->weight < temp->weight)
			array[hole] = array[child];
		else break;
	}
	array[hole] = temp;
}

//Huffman::Huffman(int capacity=13):array(capacity),currentSize(0)
//{
//
//}

bool Huffman::contain(const char& c)
{
	//检测是否包含某个字符
	for (unsigned int i=0;i<charArr.size();i++)
	{
		if (charArr[i].data == c)
		{
			charArr[i].counter++;
			return true;
		}
	}
	charCount* temp = new charCount(c, 1);
	charArr.push_back(*temp);
	return false;
}

Huffman::Huffman() :array(13),currentSize(0)
{

}

Huffman::Huffman(const std::vector<char>& arr)
{
	for (char a : arr)
	{
		contain(a);
	}
	array.resize(charArr.size()*2+1);
	currentSize = 0;
	
	for (charCount temp : charArr)
	{
		//此处出现了异常
		HuffmanNode* temp1 = new HuffmanNode(temp.data, temp.counter);
		array[++currentSize] = temp1;
		/*array[currentSize]->data = new char(temp.data);
		array[currentSize++]->weight = new  int(temp.counter);*/
	}
	buildHeap();
	buildTree();
}

void Huffman::insert(HuffmanNode* rhs)
{
	//用于对二叉堆插入节点，主要是建立霍夫曼树的时候在此入队
	if (currentSize == array.size() - 1)array.resize(array.size() * 2);
	if (currentSize == 0)
	{
		array[1] = rhs;
		return void(0);
	}
	unsigned int hole = ++currentSize;

	HuffmanNode *copy =rhs;

	array[0] = copy;
	//上滤策略
	for (; copy->weight < array[hole / 2]->weight; hole /= 2)array[hole] = array[hole / 2];
	array[hole] = array[0];

}

void Huffman::buildTree()
{
	while (currentSize > 1)
	{
		HuffmanNode* temp1 = array[1];
		temp1->code = 0;
		deleteMin();
		HuffmanNode* temp2 = array[1];
		temp2->code = 1;
		deleteMin();
		HuffmanNode *Node=new HuffmanNode();
		Node->weight = temp1->weight + temp2->weight;
		Node->leftNode = temp1;
		temp1->fatherNode = Node;

		Node->rightNode=temp2;

		temp2->fatherNode = Node;
		insert(Node);
	}
	root = array[1];
	root->fatherNode = nullptr;
	root->code = -1;
	root->path.empty();//建立霍夫曼树完毕，得到根节点
	Code(root);//除了根节点，对每个节点进行编码
	recordAccount();
}

int Huffman::Code(HuffmanNode* rhs)
{
	if (  rhs->fatherNode && rhs->fatherNode->code != -1)
	{
		//继承非根节点的父节点的编码
		rhs->path.assign(rhs->fatherNode->path.begin(), rhs->fatherNode->path.end());
	}
	if (rhs->code != -1)rhs->path.push_back(rhs->code);
	if (rhs->leftNode == nullptr && rhs->rightNode == nullptr)return 0;
	else
	{
		Code(rhs->leftNode);
		Code(rhs->rightNode);
	}
}


Huffman::HuffmanNode* Huffman::find( HuffmanNode* rhs,const char Data )
{
	//if (rhs->data == Data)return rhs;
	//else if (rhs->leftNode != nullptr && rhs->rightNode != nullptr)
	//{
	//	find(rhs->leftNode, Data);
	//	find(rhs->rightNode, Data);
	//}
	//return nullptr;

	if (rhs == nullptr) {
		return nullptr;  // Base case: node not found
	}

	if (rhs->data == Data) {
		return rhs;  // Found the node
	}

	// Search in the left and right subtrees
	HuffmanNode* leftResult = find(rhs->leftNode, Data);
	if (leftResult != nullptr) {
		return leftResult;  // Node found in the left subtree
	}

	return find(rhs->rightNode, Data);  // Node may be in the ri
}

void Huffman::translateHuffmanCode(std::vector<char>& arr)
{
	//打印编码
	for (char c : arr)
	{
		for (unsigned int i = 0; i < char_code[c].size(); i++)
			std::cout << char_code[c][i];

		std::cout << " ";
	}
	
}

void Huffman::recordAccount()
{
	for (unsigned int i = 0; i < charArr.size(); i++)
	{
		//散列表记录每个字符的编码
	//	charArr[i].charCode.assign(find(root, charArr[i].data)->path.begin(), find(root, charArr[i].data)->path.end());
		std::vector<int>*newpath = new std::vector<int>(find(root, charArr[i].data)->path.begin(), find(root, charArr[i].data)->path.end());
		char_code.insert(std::pair<char, std::vector<int>>(charArr[i].data, *newpath));
	}
}



Huffman::HuffmanNode::HuffmanNode()
{
}

Huffman::HuffmanNode::HuffmanNode(const HuffmanNode& other)
{
	// 复制权重和数据
	
		this->weight =other.weight;
	

	
		this->data = other.data;
	

	// 递归复制左右子节点
	/*if (other.leftNode)
	{
		this->leftNode = new HuffmanNode(*other.leftNode);
	}

	if (other.rightNode)
	{
		this->rightNode = new HuffmanNode(*other.rightNode);
	}*/
}

Huffman::HuffmanNode& Huffman::HuffmanNode::operator=(const HuffmanNode& other)
{
	if (this != &other) // 避免自我赋值
	{
		
	
			this->weight = other.weight;

			this->data = other.data;
		
		// 递归复制左右子节点
		/*if (other.leftNode)
		{
			this->leftNode =other.leftNode;
		}

		if (other.rightNode)
		{
			this->rightNode =other.rightNode;
		}*/
	}

	return *this;
}
void Huffman::printCode()
{
	std::cout << "每个字母的编码为：";
	for (unsigned int a = 0; a < charArr.size(); a++)
	{
		std::cout << charArr[a].data<<":";
		for (unsigned int i = 0; i < char_code[charArr[a].data].size(); i++)
		{
			std::cout << char_code[charArr[a].data][i];
		}
		std::cout << " ";
	}
}
Huffman::HuffmanNode::HuffmanNode(char _data, int counter)
{
	data = _data;
	weight = counter;
}

void Huffman::decode(const std::vector<int>& encodedBits) {
	HuffmanNode* current = root;

	for (int bit : encodedBits) {
		if (bit == 0) {
			// 往左子树移动
			current = current->leftNode;
		}
		else if (bit == 1) {
			// 右子树
			current = current->rightNode;
		}

		// 检测是否是叶子节点
		if (current->leftNode == nullptr && current->rightNode == nullptr) {
			
			std::cout << current->data;

			//复位
			current = root;
		}
	}

	std::cout << std::endl;
}
std::ostream &operator<<(std::ostream& os, std::vector<int>& spath)
{
	for (int a : spath)
		os << a;
	return os;
}
