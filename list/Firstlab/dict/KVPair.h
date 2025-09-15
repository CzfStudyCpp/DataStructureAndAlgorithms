#ifndef KVPair_H_
#define KVPair_H_
#include<iostream>
#include<fstream>
//学号： 202230480267 名字：陈志福 完成时间：10月14日
template<typename key,typename val>
class KVPair
{
private:
	key _key;
	val value;
	//判断是否下架，实现懒删除
	bool isDisplay=true;
public:
	KVPair();
	KVPair(const key x,const val &g );
	KVPair(const KVPair& rhs);

	KVPair& operator=(const KVPair& rhs);

	val getValue();
	key getKey();
	//设置值的状态
	void setOff(const bool &g);
	bool getIfRemove();
	
	friend std::ostream& operator<<(std::ostream& os, const KVPair& pair)
	{
			os << pair.value;
			return os;
	}
	friend std::ofstream& operator<<(std::ofstream& ofs, const KVPair& pair)
	{
		ofs << pair.value;
		return ofs;
	}
};

#endif // !KVPair_H_


