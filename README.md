
# 数据结构与算法实现

## 文档记录


[数据结构与算法的伴生学习记录文档](https://ncntx1jig03i.feishu.cn/wiki/I1phw9I49iF2jYkrxwNc31B9ndy?from=from_copylink)

## 目录

### 线性表结构实现

1. ​​ArrayTwoStack​​ - 单数组双栈结构
使用单个数组实现前向栈与后向栈的同步操作

2. ​​ChangeList​​ - 动态顺序表
支持自动扩容/缩容机制的变长顺序表实现

3. ​​LinkedList​​ - 链式存储结构
包含单向链表与双向链表的完整实现

4. MyList   动态数组的实例化应用
基于​​ChangeList​​ - 动态顺序表的实现，实现一个图书表的实现

### 树形结构实现

1. ​​AVLTree​​ - 自平衡二叉搜索树
通过旋转操作维护高度平衡性（平衡因子≤1）

2. ​​BST​​ - 二叉搜索树核心操作

插入/删除/查找算法实现
基于遍历序列的二叉树重构（ThreadTree实现线索二叉树）

3. ​​CompareTree​​ - 二叉树同构判定
结构等价性验证算法实现

4. ​​ExpressionTree​​ - 表达式树
中缀表达式→二叉树转换与求值算法

5. ​​HuffmanCode​​ - 哈夫曼编码
最优前缀码生成与压缩算法实现

6. ​​RBTree​​ - 红黑树
五色规则维护与旋转/重着色操作
支持红黑树的插入和删除功能，支持层级遍历和中序遍历观察操作结果

7. ​​UnionFind​​ - 并查集
路径压缩与按秩合并优化实现


### Graph的实现

1. LAB4都是基于图的邻接矩阵以及邻接表的实现
2. Item2增加了拓扑排序算法的实现，用于检测图是否存在环,增加了逆拓扑排序的实现，以及使用拓展DFS和BFS实现拓扑和逆拓扑排序的实现
3. OrthogonalList 有向图的十字链表法的存储实现
4. AdjacencyMultiListGraph 无向图的多重邻接表的存储实现
5. dijkstra dijkstra算法，floyd 算法，prim 普里姆算法，kruskal 克鲁斯卡尔算法，支持有向图和无向图的最小生成树以及最短路径算法，在类的设计中，可根据实际需求选择实现无向图或者有向图以及选择是否带权


### 哈希表的实现

1. HashTable 基于动态数组的哈希表实现
    双散列解决哈希冲突，再哈希来实现哈希表的扩容，当负载因子超过阈值（为0.75）时，系统自动执行再哈希操作：
    系统采用双散列策略，包含两个独立的哈希函数：

    ​​主哈希函数​​：计算元素的初始位置

    ​​次级哈希函数​​：确定冲突时的探测步长
    系统预定义了两组经过数学优化的质数序列，确保哈希值分布的均匀性：
    次级质数始终小于对应主质数，保证探测序列的完备性
    渐进式扩容策略减少再哈希操作的频率
   ```C++

    //散列表使用的质数大小
	int priNum[10] = { 7,29,71,109,173,211,283,317,383,421 };

	//  双散列使用的R大小
	int RpriNum[10] = { 5,19,61,97,163,199,271,293,353,401 };

    unsigned int PhoneContact::hash(const std::string& key)
    {
        unsigned int hashVal = 0;
        for (char c : key)
        {
            hashVal = 2 * hashVal +(c-'0');
        }

        return hashVal %priNum[changeCounter];
    }
    unsigned int PhoneContact::hash2(const std::string& key)
    {
        unsigned int hashVal = 0;
        for (char c : key)
        {
            hashVal = 2 * hashVal + (c - '0');
        }
        //R由头文件里的质数表RpriNum提供
        return RpriNum[changeCounter]-(hashVal % RpriNum[changeCounter]);
    }

  ```

通过质数选择最小化聚集现象
双散列提供均匀的探测分布
动态扩容保持低负载因子



### 排序算法

1. 插入排序，直接插入排序，折半插入排序，希尔排序
2. 交换排序，冒泡排序，快速排序(包括选择队头元素，中间元素，以及三路元素取中值的策略实现，同时设置元素最小阈值的优化实现)
3. 选择排序，堆排序，归并排序
4. 基数排序，计数计数排序