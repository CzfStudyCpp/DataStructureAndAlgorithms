#ifndef Dictionary_H_
#define Dictionary_H_
#include<string>
//学号： 202230480267 名字：陈志福 完成时间：10月14日
template<typename key,typename val>
class Dictionary
{
	//字典抽象类接口
protected:
	virtual val find(const key&k) = 0;
	virtual void insert(const key& k,const val &x) = 0;
	virtual void add(const key& k, const val& x) = 0;
	virtual void takenOff(const key& k) = 0;
	virtual void remove(const key& k) = 0;
	virtual void clear(const std::string &rhs) = 0;
};
#endif // !Dictionary_H_

