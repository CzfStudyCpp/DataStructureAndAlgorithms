#include"RBTree.h"
#include <queue>

template class RedBlackTree<int>;

template <class Comparable>
RedBlackTree<Comparable>::RedBlackTree(const Comparable& neginf) {
    nullNode = new RedBlackNode;
    nullNode->left = nullNode->right = nullNode->parent = nullNode;
    nullNode->color = BLACK;

    header = new RedBlackNode(neginf);
    header->left = header->right = nullNode;
    header->parent = nullptr;
    header->color = BLACK;
}

template<class Comparable>
RedBlackTree<Comparable>::RedBlackTree(const RedBlackTree& rhs)
{
    nullNode = new RedBlackNode;
    nullNode->left = nullNode->right = nullNode->parent = nullNode;
    nullNode->color = BLACK;

    header = new RedBlackNode(rhs.header->element);
    header->color = BLACK;
    header->parent = nullptr;
    header->left = clone(rhs.header->left, header);
    header->right = nullNode;

}

template<class Comparable>
  RedBlackTree<Comparable>::RedBlackTree(RedBlackTree&& rhs) noexcept:header(rhs.header), nullNode(rhs.nullNode)
{
      rhs.header = new RedBlackNode(rhs.header->element);
      rhs.nullNode = new RedBlackNode;
      rhs.header->left = rhs.nullNode;
      rhs.header->right = rhs.nullNode;
     
}

  template<class Comparable>
  RedBlackTree<Comparable>::~RedBlackTree()
  {
      makeEmpty();
      delete header;
      delete nullNode;
      header = nullptr;
      nullNode = nullptr;
  }

  template<class Comparable>
  RedBlackTree<Comparable>& RedBlackTree<Comparable>::operator=(const RedBlackTree& rhs)
  {
      if (this != &rhs) {
          makeEmpty();
          header->element = rhs.header->element;
          header->left = clone(rhs.header->left, header);
          header->right = nullNode;

      }
      return *this;
  }

  template<class Comparable>
  RedBlackTree<Comparable>& RedBlackTree<Comparable>::operator=(RedBlackTree&& rhs) noexcept
  {
      if (this != &rhs) {
          makeEmpty();
          std::swap(header, rhs.header);
          std::swap(nullNode, rhs.nullNode);
      }
      return *this;

  }

  template<class Comparable>
  const Comparable& RedBlackTree<Comparable>::findMin() const
  {
      RedBlackNode* minNode = findMinNode(header->left);
      return minNode->element;
  }

  template<class Comparable>
  const Comparable& RedBlackTree<Comparable>::findMax() const
  {
      RedBlackNode* maxNode = findMaxNode(header->left);
      return maxNode->element;
  }

  template<class Comparable>
  bool RedBlackTree<Comparable>::contains(const Comparable& x) const
  {
      return findNode(x) != nullNode;
  }

  template<class Comparable>
  bool RedBlackTree<Comparable>::isEmpty() const
  {
      return header->left==nullNode;
  }

  template<class Comparable>
  void RedBlackTree<Comparable>::printTree(const std::string& msg) const
  {
      if (!msg.empty()) {
          std::cout << msg << std::endl;
      }

      if (isEmpty()) {
          std::cout << "Empty tree" << std::endl;
      }
      else {
          std::cout << "Inorder traversal: ";
          printTreeInorder(header->left);
          std::cout << std::endl;

          std::cout << "Level order traversal:" << std::endl;
          printLevelOrder();
      }

  }

  template<class Comparable>
  void RedBlackTree<Comparable>::makeEmpty()
  {
      reclaimMemory(header->left);
      header->left = nullNode;
  }

  template<class Comparable>
  void RedBlackTree<Comparable>::insert(const Comparable& x)
  {
      
      RedBlackNode *y = header;
      RedBlackNode *xNode = header->left;
      while (xNode != nullNode) {
          y = xNode;
          if (xNode->element < x) {
              xNode = xNode->right;
          }
          else if (xNode->element > x) {
              xNode = xNode->left;
          }
          else return;
      }
      RedBlackNode* newNode = new RedBlackNode(x, nullNode, nullNode, RED, y);

      if (y == header) {
          y->left = newNode;
      }
      else if (y->element > newNode->element) {
          y->left = newNode;
      }
      else {
          y->right = newNode;
      }
      fixInsert(newNode);

  }

  template<class Comparable>
  void RedBlackTree<Comparable>::remove(const Comparable& x)
  {
      RedBlackNode* z = findNode(x);
      if (z == nullNode)return;
      RedBlackNode* y = z;//最终要被删除的结点
      RedBlackNode* xNode = nullNode;//将替代被删除节点的位置 破坏红黑树性质的结点
      Color yOriginColor = y->color;
      if (z->left == nullNode) {
          xNode = z->right;
          transplant(z, z->right);
      }
      else if (z->right == nullNode) {
          xNode = z->left;
          transplant(z, z->left);
      }
      else {
          y = findMinNode(z->right);
          yOriginColor = y->color;
          xNode = y->right;
            
          if (y->parent == z) {
              xNode->parent = y;
          }
          else {
              transplant(y,y->right);
              y->right = z->right;
              y->right->parent = y;
          }
          transplant(z, y);
          y->left = z->left;
          y->left->parent = y;
          y->color = z->color;
          
      }
      delete z;
      if (yOriginColor == BLACK) {
          fixDelete(xNode);
      }
      nullNode->parent = nullptr;
  }




  template<class Comparable>
  void RedBlackTree<Comparable>::rotateWithRightChild(RedBlackNode* x)
  {
      RedBlackNode* y = x->right;
      x->right = y->left;
      if (y->left != nullNode) {
          y->left->parent = x;
      }
      y->parent = x->parent;

      if (x == x->parent->left) {
          x->parent->left = y;
      }
      else {
          x->parent->right = y;
      }
      y->left = x;
      x->parent = y;

  }

  template<class Comparable>
  void RedBlackTree<Comparable>::rotateWithLeftChild(RedBlackNode* x)
  {
      RedBlackNode* y = x->left;
      x->left = y->right;
      if (y->right != nullNode) {
          y->right->parent = x;
      }
      y->parent = x->parent;

      if (x == x->parent->left) {
          x->parent->left = y;
      }
      else {
          x->parent->right = y;
      }
      y->right = x;
      x->parent = y;
  }

  template<class Comparable>
  void RedBlackTree<Comparable>::fixInsert(RedBlackNode* x)
  {
      //只有父节点是红色的情况下才需要调整
      while (x->parent->color == RED) {
          //x所在子树是爷爷结点的左子树的情况下
          if (x->parent == x->parent->parent->left) {
              //如果叔叔结点是红色，叔叔和父亲结点变黑色，祖父结点变红色，此时要修正的结点为祖父结点，这是情况1
              RedBlackNode* uncle = sibling(x->parent);
              if (uncle->color == RED) {
                  uncle->color = BLACK;
                  x->parent->color = BLACK;
                  x->parent->parent->color = RED;
                  x = x->parent->parent;
              }
              else {
                  //情况2，修正结点在父节点的右侧，为LR情况，先进行一次左单旋，将修正结点向上提高一层，此时转化为下面的情况3，只需进行LL处理
                  if (x->parent->right==x) {
                      x = x->parent;
                      rotateWithRightChild(x);
                  }
                  //情况三，修正结点位于祖父结点的左孩子的左结点，那么对它的祖父结点进行右旋转，并交换父亲结点和祖父结点的颜色，因为祖父结点必然是黑色的，而将祖父结点变为红色而将染黑后的父节点
                  // 提高到祖父结点的位置，此时黑高平衡
                  x->parent->parent->color = RED;
                  x->parent->color = BLACK;
                  rotateWithLeftChild(x->parent->parent);

              }
          }
          else {
              //镜像处理
              RedBlackNode* uncle = sibling(x->parent);
              //1
              if (uncle->color == RED) {
                  uncle->color = BLACK;
                  x->parent->color = BLACK;
                  x->parent->parent->color = RED;
                  x = x->parent->parent;
              }
              else {
                  //2
                  if (x->parent->left == x) {
                      x = x->parent;
                      rotateWithLeftChild(x);
                  }
                  x->parent->parent->color = RED;
                  x->parent->color = BLACK;
                  rotateWithRightChild(x->parent->parent);
              }
          }
      }
      //对一切根结点的情况都保证为黑色
      header->left->color = BLACK;
  }

  template<class Comparable>
  void RedBlackTree<Comparable>::fixDelete(RedBlackNode* x)
  {
      while (x != header->left && x->color == BLACK) {
          if (x == x->parent->left) {
              RedBlackNode* w =sibling(x);
              if (w->color == RED) {
                  // Case 1: 兄弟是红色
                  w->color = BLACK;
                  x->parent->color = RED;
                  rotateWithRightChild(x->parent);
                  w = x->parent->right;
              }
              if (w->left->color == BLACK && w->right->color == BLACK) {
                  // Case 2: 兄弟是黑色，且兄弟的两个孩子都是黑色
                  w->color = RED;
                  x = x->parent;
              }
              else {
                  if (w->right->color == BLACK) {
                      // Case 3: 兄弟是黑色，兄弟的左孩子是红色，右孩子是黑色
                      w->left->color = BLACK;
                      w->color = RED;
                      rotateWithLeftChild(w);
                      w = x->parent->right;
                  }
                  // Case 4: 兄弟是黑色，兄弟的右孩子是红色
                  w->color = x->parent->color;
                  x->parent->color = BLACK;
                  w->right->color = BLACK;
                  rotateWithRightChild(x->parent);
                  
                  x = header->left; // 终止循环
              }
          }
          else {
              RedBlackNode* w = sibling(x);
              if (w->color == RED) {
                  w->color = BLACK;
                  x->parent->color = RED;
                  rotateWithLeftChild(x->parent);
                  w = x->parent->left;
              }

              if (w->right->color == BLACK && w->left->color == BLACK) {
                  w->color = RED;
                  x = x->parent;
              }
              else {
                  if (w->left->color == BLACK) {
                      w->right->color = BLACK;
                      w->color = RED;
                      rotateWithRightChild(w);
                      w = x->parent->left;
                  }
                  w->color = x->parent->color;
                  x->parent->color = BLACK;
                  w->left->color = BLACK;
                  rotateWithLeftChild(x->parent);
                  x = header->left;
              }
          }
      }
      //一定要修正，对于从情况1跳到情况四的时候的节点上滤，这步是必须的
      //还有就是待删除结点的替换结点是红色的时候，这时候为了平衡黑高需要将这个节点也改为黑色
      x->color = BLACK;
  }

  template<class Comparable>
  typename  RedBlackTree<Comparable>::RedBlackNode* RedBlackTree<Comparable>::sibling(RedBlackNode* node) const
  {
      if (node == node->parent->left) {
          return node->parent->right;
      }
      else return node->parent->left;
  }

  template<class Comparable>
  void RedBlackTree<Comparable>::transplant(RedBlackNode* u, RedBlackNode* v)
  {

      if (u == u->parent->left) {
          u->parent->left = v;
      }
      else {
          u->parent->right = v;
      }
      v->parent = u->parent;

  }

  template<class Comparable>
  typename  RedBlackTree<Comparable>::RedBlackNode* RedBlackTree<Comparable>::clone(RedBlackNode* t, RedBlackNode* parent)
  {
      if (t == nullNode) return nullNode;
      
      RedBlackNode* newNode = new RedBlackNode(
          t->element,
          nullNode, 
          nullNode, 
          t->color,
          parent
      );

      
      newNode->left = clone(t->left, newNode);
      newNode->right = clone(t->right, newNode);

      
      return newNode;
  }

  template<class Comparable>
  void RedBlackTree<Comparable>::reclaimMemory(RedBlackNode* t)
  {
      if (t != nullNode) {
          reclaimMemory(t->left);
          reclaimMemory(t->right);
          delete t;
      }
  }

  template<class Comparable>
  void RedBlackTree<Comparable>::printTreeInorder(RedBlackNode* t) const
  {
      if (t != nullNode) {
          printTreeInorder(t->left);
          std::cout << t->element << "(" << (t->color == RED ? "RED" : "BLACK") << ") ";
          printTreeInorder(t->right);
      }
  }

  template<class Comparable>
  void RedBlackTree<Comparable>::printLevelOrder() const
  {
      if (header->left == nullNode)return;
      std::queue<RedBlackNode*>q;
      q.push(header->left);
      while (!q.empty()) {
          int levelSize = q.size();
          for (int i = 0; i < levelSize; i++) {
              RedBlackNode* curNode = q.front();
              q.pop();
              if (curNode->left != nullNode)q.push(curNode->left);
              if (curNode->right != nullNode)q.push(curNode->right);
              std::cout << curNode->element << "(" << (curNode->color == RED ? "RED" : "BLACK") << ") ";
          }
          std::cout << std::endl;
      }
  }

  template<class Comparable>
  typename RedBlackTree<Comparable>::RedBlackNode* RedBlackTree<Comparable>::findMinNode(RedBlackNode* t) const
  {
      if (t == nullNode)return nullNode;
      while (t->left != nullNode) {
          t = t->left;
      }
      return t;
  }

  template<class Comparable>
  typename RedBlackTree<Comparable>::RedBlackNode* RedBlackTree<Comparable>::findMaxNode(RedBlackNode* t) const
  {
      if (t == nullNode)return nullNode;
      while (t->right != nullNode) {
          t = t->right;
      }
      return t;
  }



  template<class Comparable>
  typename RedBlackTree<Comparable>::RedBlackNode* RedBlackTree<Comparable>::findNode(const Comparable& t) const
  {
      RedBlackNode* currentNode = header->left;
      while (currentNode!=nullNode&&currentNode->element != t) {
          if (currentNode->element < t) {
              currentNode = currentNode->right;
          }
          else if (currentNode->element > t) {
              currentNode = currentNode->left;
          }
      }
      return currentNode;
  }
