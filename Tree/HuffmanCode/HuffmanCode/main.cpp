#include<vector>
#include"Huffman.h"
using namespace std;
//AAAAAAA BBBBBBBBB CC DDDDDD EEEEEEEEEEEEEEEEEEEEEEEEEEEEEEEE FFF
//A7     B9       C2     D6      E32      F3                 59
int main()
{
	
	vector<char>arr;
	for (int i = 0; i < 3;i++)arr.push_back('A');
	for (int i = 0; i < 8; i++)arr.push_back('E');
	for (int i = 0; i < 3; i++)arr.push_back('B');
	for (int i = 0; i < 8; i++)arr.push_back('E');
	for (int i = 0; i < 3; i++)arr.push_back('B');
	for (int i = 0; i < 4; i++)arr.push_back('A');
	for (int i = 0; i < 8; i++)arr.push_back('E');
	for (int i = 0; i < 3; i++)arr.push_back('D');
	for (int i = 0; i < 2; i++)arr.push_back('C');
	for (int i = 0; i < 8; i++)arr.push_back('E');
	for (int i = 0; i < 3; i++)arr.push_back('F');
	for (int i = 0; i < 3; i++)arr.push_back('B');
	for (int i = 0; i < 3; i++)arr.push_back('D');
	Huffman a(arr);
	
	a.translateHuffmanCode(arr);
	std::cout << std::endl;
	a.printCode();
	std::cout << std::endl;
	std::cout << "¶Ô010 011 0000 011 1 1 1 001½âÂë\n";
	std::vector<int>g{ 0,1,0,0,1,1,0,0,0,0,0,1,1,1,1,1,0,0,1 };
	a.decode(g);
}