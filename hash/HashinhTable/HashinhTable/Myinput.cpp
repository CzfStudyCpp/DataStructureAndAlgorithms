#include "MyInput.h"
//学号： 202230480267 名字：陈志福 完成时间：10月14日
MyInput::MyInput(std::string in)
{
	{
		int j = 0;
		std::string temp = "";
		len = 0;
		for (int i = 0; i < in.size(); i++)
		{
			//针对三种间隔符进行隔断
			if (in[i] == ':' || in[i] == ','||in[i]==' ')
			{
				data[j++] = temp;
				temp = "";
			}
			else
				temp = temp + in[i];
		}
		data[j] = temp;
		len = j + 1;
	}
}

std::string MyInput::operator[](int index)
{

	return data[index];

}

int MyInput::GetLen()
{
	return len;
}

