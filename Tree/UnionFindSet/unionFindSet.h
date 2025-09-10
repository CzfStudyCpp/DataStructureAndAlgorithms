#pragma once

#include <vector>
#include<iostream>
using namespace std;

class UnionFind {
private:
    vector<int> parent;
    vector<int> rank;   // 秩（用于按秩合并优化）
    int count;          // 连通分量计数

public:
    
    UnionFind(int n) : count(n) {
        parent.resize(n);
        rank.resize(n, 0);
        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }
    }

    int find(int x) {
        if (x >= parent.size())return -1;
        if (parent[x] != x) {
            parent[x] = find(parent[x]);
        }
        return parent[x];
    }

    void unionSet(int x, int y) {
        int rootX = find(x);
        int rootY = find(y);
        if (rootX == rootY)return;
        if (rank[rootX] > rank[rootY]) {
            parent[rootY] = rootX;
        }
        else if (rank[rootX] < rank[rootY]) {
            parent[rootX] = rootY;
        }
        else {
            parent[rootY] = rootX;
            rank[rootX]++;
        }
        count--;

    }


    // 检查两个元素是否连通
    bool connected(int x, int y) {
        return find(x) == find(y);
    }

    // 返回连通分量数量
    int getCount() {
        return count;
    }

    void printSet() {
        cout<<"打印并查集数组结构：" ;
        for (int& a : parent) {
            cout << a << " ";
        }
        cout << endl;
    }
};
