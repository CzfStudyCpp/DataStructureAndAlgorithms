#include "Arecord.h"
#include<string>

//学号： 202230480267 名字：陈志福 完成时间：10月14日
Arecord::Arecord()
{
}

Arecord::Arecord( unsigned long int _ISBN, std::string _BookName, std::string _author, double _price, std::string _publisher, std::string _prints)
{
	
	booksInformation.ISBN = _ISBN;
	booksInformation.author = _author;
	booksInformation.BookName = _BookName;
	booksInformation.price = _price;
	booksInformation.publisher = _publisher;
	booksInformation.prints = _prints;
}

Arecord::Arecord(const Arecord& rhs)
{
	this->booksInformation = rhs.booksInformation;
}

unsigned int Arecord::getISBN()const
{
	return booksInformation.ISBN;
}

std::string Arecord::getBookName()const
{
	return 	booksInformation.BookName;
}

std::string Arecord::getAuthor() const
{
	return booksInformation.author;
}

std::string Arecord::getPublisher() const
{
	return booksInformation.publisher;
}

std::string Arecord::getPrints() const
{
	return booksInformation.prints;
}

double Arecord::getPrice() const
{
	return booksInformation.price;
}

void Arecord::display() 
{
	booksInformation.display();
}






Arecord& Arecord::operator=(const Arecord& rhs)
{
	this->booksInformation = rhs.booksInformation;
	return *this;
}

//实现对数据的读入
std::istream& operator>>(std::istream& input, Arecord& x)
{
	std::string obj;
	std::getline(input, obj);
	MyInput in(obj);
	x.booksInformation.ISBN = std::stoul(in[0]);
	x.booksInformation.author = in[2];
	x.booksInformation.BookName = in[1];
	x.booksInformation.price = std::stod(in[3]);
	x.booksInformation.publisher = in[4];
	x.booksInformation.prints = in[5];

	return input;
}
//实现数据的打印
std::ostream& operator<<(std::ostream& os, const Arecord& record)
{

	os << "书名：" << record.getBookName() << '\n';
		os << "ISBN：" << record.getISBN() << '\n';
		os << "作者：" << record.getAuthor() << '\n';
		os << "价格：" << record.getPrice() << '\n';
		os << "出版社：" << record.getPublisher() << '\n';
		os << "印次：" << record.getPrints() << '\n';
		return os;
	
}
//对文件实现数据的写入
std::ofstream& operator<<(std::ofstream& ofs, const Arecord& record)
{
	ofs << record.booksInformation.ISBN << ' '
	<< record.booksInformation.BookName << ' '
	<< record.booksInformation.author << ' '
	<< record.booksInformation.price << ' '
	<< record.booksInformation.publisher << ' '
	<< record.booksInformation.prints<<'\n';
	return ofs;
}
