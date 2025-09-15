#ifndef Arecord_H_
#define Arecord_H_
#include<string>
#include<iostream>
#include<fstream>
#include"Myinput.h"

class Arecord
{
private:
	
	struct bookInformation
	{
		//书的基本信息
		unsigned long int ISBN;
		std::string BookName;
		std::string author;
		double price;
		std::string publisher;
		std::string prints;
		bookInformation& operator =(const bookInformation& rhs) {
			this->ISBN = rhs.ISBN;
			this->BookName = rhs.BookName;
			this->author = rhs.author;
			this->price = rhs.price;
			this->publisher = rhs.publisher;
			this->prints = rhs.prints;
			return *this;
		}
		void display() {
			std::cout << "书名为：" << BookName << '\n';
			std::cout << "ISBN为：" << ISBN << '\n';
			std::cout << "作者为：" << author << '\n';
			std::cout << "价格为：" << price << '\n';
			std::cout << "出版社为：" << publisher << '\n';
			std::cout << "印次为：" << prints << '\n';
			std::cout << '\n';
		}

	}booksInformation;
public:
	Arecord();
	Arecord( unsigned long int _ISBN,
		std::string _BookName,
		std::string _author,
		double _price,
		std::string _publisher,
		std::string _prints);
	Arecord(const Arecord& rhs);

	unsigned int getISBN()const;
	std::string getBookName()const;
	std::string getAuthor()const;
	std::string getPublisher()const;
	std::string getPrints()const;
	double getPrice()const;
	void display();

	 Arecord& operator =(const Arecord& rhs);
	 //重载运算符使得可以对记录类对象进行信息的写入与读取，区分输入输出流与文件输出流
	 friend std::istream& operator>>(std::istream& input, Arecord& record);
	 friend std::ostream& operator<<(std::ostream& os, const Arecord& record);
	 friend std::ofstream& operator<<(std::ofstream& ofs, const Arecord& record);
};
#endif


