#include "KVPair.h"
//学号： 202230480267 名字：陈志福 完成时间：10月14日
template<typename key, typename val>
inline KVPair<key, val>::KVPair()
{
}

template<typename key, typename val>
inline KVPair<key, val>::KVPair(const key x, const val& g)
{
	_key = x;
	value = g;
}

template<typename key, typename val>
inline KVPair<key, val>::KVPair(const KVPair& rhs)
{
	_key = rhs._key;
	value = rhs.value;
}

template<typename key, typename val>
KVPair<key,val>& KVPair<key, val>::operator=(const KVPair& rhs)
{
	this->value = rhs.value;
	this->_key = rhs._key;
	return *this;
}

template<typename key, typename val>
val KVPair<key, val>::getValue()
{
	return value;
}

template<typename key, typename val>
key KVPair<key, val>::getKey()
{
	return _key;
}

template<typename key, typename val>
void KVPair<key, val>::setOff(const bool &g)
{
	
	isDisplay = g;
	if(isDisplay==false)
	std::cout <<"isremove:"<<_key << "目标对象已下架\n";
	system("pause");
	system("cls");
}

template<typename key, typename val>
bool KVPair<key, val>::getIfRemove()
{
	return isDisplay;
}



