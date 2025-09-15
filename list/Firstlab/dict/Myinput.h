#ifndef MyInput_H_
#define MyInput_H_
#include<string>
//学号： 202230480267 名字：陈志福 完成时间：10月14日
//用来处理数据的，方便区分开每个数据
class MyInput
{

private:
	std::string data[10];
	int len;
public:
	MyInput(std::string in = ""); // 把输入的字符串按逗号分成单独的字符串

	std::string operator [](int index);

	int GetLen();

};
#endif


