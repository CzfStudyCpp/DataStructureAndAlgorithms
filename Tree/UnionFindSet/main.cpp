#include"unionFindSet.h"


int main() {
	UnionFind uf(10); 
    uf.printSet();

    // 执行一些合并操作
    uf.unionSet(0, 1);
    uf.printSet();
    uf.unionSet(1, 2);
    uf.printSet();
    uf.unionSet(2, 3);
    uf.printSet();
    uf.unionSet(4, 5);
    uf.printSet();
    uf.unionSet(6, 7);
    uf.printSet();
    uf.unionSet(8, 9);
    uf.printSet();
    uf.unionSet(1, 4);

    uf.printSet();
   
    // 测试连通性
    cout << "1 and 5 connected: " << uf.connected(1, 5) << endl; // 应该输出1 (true)
    cout << "1 and 7 connected: " << uf.connected(1, 7) << endl; // 应该输出0 (false)

}
