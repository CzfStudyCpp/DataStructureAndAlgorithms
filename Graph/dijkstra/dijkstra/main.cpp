#include<vector>
#include<string>
#include<iostream>
#include"Graph.h"
using namespace std;
int trmain()
{
	string a1 = "肖邦的乐谱";
	string a2 = "周杰伦海报";
	string a3 = "陈奕迅的限量版黑胶唱片";
	string a4 = "鼓";
	string a5 = "吉他";
	string a6 = "古筝";
	vector<string>arr{ a1,a2,a3,a4,a5,a6 };
	Graph obj(arr);
	obj.addEdge(a1, a2, 0);
	obj.addEdge(a1, a3, 50);
	obj.addEdge(a2, a4, 300);
	obj.addEdge(a2, a5, 350);
	obj.addEdge(a3, a4, 150);
	obj.addEdge(a3, a5, 200);
	obj.addEdge(a4, a6, 100);
	obj.addEdge(a5, a6, 200);
	obj.calculateShortestPaths(a1);
	obj.printShortestPath(a6);
    return 0;
	//arr.push_back("肖邦的乐谱");
}



int PKmain() {
    try {
        // 创建顶点名称
        std::string a1 = "肖邦的乐谱";
        std::string a2 = "周杰伦海报";
        std::string a3 = "陈奕迅的限量版黑胶唱片";
        std::string a4 = "鼓";
        std::string a5 = "吉他";
        std::string a6 = "古筝";

        // 创建顶点向量
        std::vector<std::string> arr{ a1, a2, a3, a4, a5, a6 };

        // 使用初始化构造函数创建图
        Graph obj(arr);

        // 添加无向边（双向边）
        obj.addUndirectedEdge(a1, a2, 0);
        obj.addUndirectedEdge(a1, a3, 50);
        obj.addUndirectedEdge(a2, a4, 300);
        obj.addUndirectedEdge(a2, a5, 350);
        obj.addUndirectedEdge(a3, a4, 150);
        obj.addUndirectedEdge(a3, a5, 200);
        obj.addUndirectedEdge(a4, a6, 100);
        obj.addUndirectedEdge(a5, a6, 200);

        // 使用Prim算法计算最小生成树
        obj.calculateMST(a1);
        obj.printMST();

        std::cout << "\n";

        // 使用Kruskal算法计算最小生成树
        obj.calculateMSTKruskal();

    }
    catch (const std::exception& e) {
        std::cerr << "错误: " << e.what() << std::endl;
    }
    return 0;
}


int main() {
    try {
        // 创建顶点名称
        std::string a1 = "肖邦的乐谱";
        std::string a2 = "周杰伦海报";
        std::string a3 = "陈奕迅的限量版黑胶唱片";
        std::string a4 = "鼓";
        std::string a5 = "吉他";
        std::string a6 = "古筝";

        // 创建顶点向量
        std::vector<std::string> arr{ a1, a2, a3, a4, a5, a6 };

        // 使用初始化构造函数创建图
        Graph obj(arr);

        // 添加边
        obj.addEdge(a1, a2, 0);
        obj.addEdge(a1, a3, 50);
        obj.addEdge(a2, a4, 300);
        obj.addEdge(a2, a5, 350);
        obj.addEdge(a3, a4, 150);
        obj.addEdge(a3, a5, 200);
        obj.addEdge(a4, a6, 100);
        obj.addEdge(a5, a6, 200);

        // 计算所有顶点对最短路径
        obj.calculateAllPairsShortestPaths();

        // 打印所有顶点对最短路径
        obj.printAllPairsShortestPaths();

        // 打印特定顶点对最短路径
        std::cout << "\n";
        obj.printPathBetween(a1, a6);
        obj.printPathBetween(a3, a5);

    }
    catch (const std::exception& e) {
        std::cerr << "错误: " << e.what() << std::endl;
    }

    return 0;
}