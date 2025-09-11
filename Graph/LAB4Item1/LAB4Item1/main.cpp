
#include<random>
#include"GraphOfList.h"
#include"GraphOfMatrix.h"
int main()
{
	GraphOfList a(10);
	GraphOfMatrix b(10);
	std::random_device rd;
	std::mt19937 gen(rd());  // 使用 Mersenne Twister 引擎

	// 创建一个分布对象，指定随机数的范围
	std::uniform_int_distribution<> dis(0, 9);
	for (int i = 0; i < 30; i++)
	{
		a.addEdge(dis(gen), dis(gen));
	}


	std::uniform_int_distribution<> gte(0, 9);

	for (int i = 0; i < 50; i++)
	{
		b.addEdge(gte(gen), gte(gen));
	}
	a.print();
	a.DFSTraversal();
	a.BFSTraversal();

	b.print();
	b.BFSTraversal();
	b.DFSTraversal();

}