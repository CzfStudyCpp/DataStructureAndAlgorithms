#include<random>
#include"Graph.h"
int main()
{
	//std::random_device rd;
	//std::mt19937 gen(rd());  // 使用 Mersenne Twister 引擎

	//// 创建一个分布对象，指定随机数的范围
	//std::uniform_int_distribution<> dis(0, 9);
	/*for (int i = 0; i < 20; i++)
{
	a.addEdge(dis(gen),dis(gen));
}*/
	Graph a(7);

	a.addEdge(0, 3);
	a.addEdge(0, 1);
	a.addEdge(0, 2);
	a.addEdge(1, 3);
	a.addEdge(1, 4);
	a.addEdge(2, 5);
	a.addEdge(3, 2);
	a.addEdge(3, 4);
	a.addEdge(3, 5);
	a.addEdge(3, 6);
	a.addEdge(4, 3);
	a.addEdge(4, 6);
	a.addEdge(6, 5);
	a.printMatrix();
  // a.display();
	a.topologicalSort();
}
