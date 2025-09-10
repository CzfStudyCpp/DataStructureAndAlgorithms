#include"RBTree.h"
#include <queue>

bool debug = true;
template class RedBlackTree<int>;

template<class Comparable>
  RedBlackTree<Comparable>::RedBlackTree( const Comparable& neginf)
{
	 nullNode = new RedBlackNode();
	 nullNode->color = BLACK;  // 确保 nullNode 为黑色
	 nullNode->element = neginf;
	 nullNode->left = nullNode->right = nullNode;
	 header = new RedBlackNode(neginf);
	 header->left = header->right = nullNode;
	 std::cout << "初始化nullNode为" << nullNode->element << std::endl << std::endl;
}

 template<class Comparable>
 RedBlackTree<Comparable>::RedBlackTree(const RedBlackTree& rhs) {
	 header = new RedBlackNode(rhs.header->element); // 复制头节点
	 header->right = clone(rhs.header->right);
 }


 template<class Comparable>
 RedBlackTree<Comparable>::RedBlackTree(RedBlackTree&& rhs) 
	 : header(rhs.header), nullNode(rhs.nullNode) {
	 rhs.header = nullptr;
	 rhs.nullNode = nullptr;
 }

 template<class Comparable>
 RedBlackTree<Comparable>::~RedBlackTree() {
	 reclaimMemory(header->right);
	 delete header;
	 delete nullNode;
 }

 template<class Comparable>
 typename const Comparable& RedBlackTree<Comparable>::findMin() const {
	 RedBlackNode* t = header->right; // 进入实际树的根节点
	 while (t->left != nullNode) { // 不断向左移动
		 t = t->left;
	 }
	 return t->element; // 返回最左端节点的值
 }

 template<class Comparable>
 typename const Comparable& RedBlackTree<Comparable>::findMax() const {
	 RedBlackNode* t = header->right; // 进入实际树的根节点
	 while (t->right != nullNode) { // 不断向右移动
		 t = t->right;
	 }
	 return t->element; // 返回最右端节点的值
 }

 template<class Comparable>
 typename bool RedBlackTree<Comparable>::contains(const Comparable& x) const {
	 RedBlackNode* t = header->right; // 进入实际树的根节点
	 while (t != nullNode) { // 递归查找
		 if (x < t->element) {
			 t = t->left; // 向左搜索
		 }
		 else if (x > t->element) {
			 t = t->right; // 向右搜索
		 }
		 else {
			 return true; // 找到了
		 }
	 }
	 return false; // 没找到
 }


 template<class Comparable>
 void RedBlackTree<Comparable>::remove(const Comparable& x) {
	 if (!contains(x)) return; // 如果树中不存在 x，则无需删除

	 grand = parent = current = header->right;
	 RedBlackNode* deletedNode = nullptr;
	 std::cout << "nullNode为" << nullNode->element << std::endl << std::endl;
	 // **查找要删除的节点，并记录父节点和祖父节点**
	 while (current != nullNode) {
		 

		 if (x < current->element) {
			 grand = parent;
			 parent = current;
			 current = current->left;
		 }
		 else if (x > current->element) {
			 grand = parent;
			 parent = current;
			 current = current->right;
		 }
		 else {
			 deletedNode = current;
			 break;
		 }
	 }

	 if (!deletedNode) return; // 没找到要删除的节点

	 Color deletedColor = (Color)deletedNode->color;

	 if (debug) {
		 std::cout << "当前删除节点: " << deletedNode->element << "\n";
		 std::cout << "左子节点: " << (deletedNode->left == nullNode ? "nullNode" : std::to_string(deletedNode->left->element)) << "\n";
		 std::cout << "右子节点: " << (deletedNode->right == nullNode ? "nullNode" : std::to_string(deletedNode->right->element)) << "\n";
	 }

	 // **处理不同类型的删除情况**
// **处理不同类型的删除情况**
	 RedBlackNode* child = nullNode;
	 RedBlackNode* successorParent = parent;
	 RedBlackNode* successorGrand = grand;  // **维护祖父节点**
	 std::cout<< "nullNode为" << nullNode->element << std::endl << std::endl;
	 if (deletedNode->left == nullNode && deletedNode->right == nullNode) {
		 // **情况 1：叶子节点**
		 std::cout << "删除叶子节点: " << deletedNode->element << "\n";
		 child = nullNode;
		 std::cout << "父节点的值为:" << parent->element << "\t" << "祖父节点的值为:" << grand->element << "\t" << "child为" << child->element << std::endl << std::endl;
	 }
	 else if (deletedNode->left != nullNode && deletedNode->right != nullNode) {
		 // **情况 2：有两个子节点**
		 RedBlackNode* successor = getSuccessor(deletedNode);
		 deletedNode->element = successor->element;

		 // **找到后继的父节点，同时维护祖父节点**
		 successorParent = deletedNode;
		 successorGrand = grand;  // **保持祖父节点追踪**
		 RedBlackNode* temp = deletedNode->right;
		 while (temp != successor) {
			 successorGrand = successorParent;
			 successorParent = temp;
			 temp = temp->left;
		 }

		 deletedNode = successor;
		 parent = successorParent;  // **更新 parent 指向正确的父节点**
		 grand = successorGrand;  // **更新 grand 指向后继的祖父**
		 child = (deletedNode->right != nullNode) ? deletedNode->right : nullNode;
	 }
	 else {
		 // **情况 3：只有一个子节点**
		 child = (deletedNode->left != nullNode) ? deletedNode->left : deletedNode->right;
	 }

	 // **确保根节点不会被误设为空**
	 if (header->right == deletedNode) {
		 header->right = (child != nullNode) ? child : nullNode;
	 }
	 std::cout << "执行了祖父和父节点更新\n\n";
	 // **更新父节点指针**
	 if (parent != nullNode) {
		 if (parent->left == deletedNode)
			 parent->left = child;
		 else
			 parent->right = child;
	 }

	 // **确保祖父节点正确更新**
	 bool leftOrRight = true;
	 if (grand != nullNode) {
		 if (grand->left == parent) {
			 
			 grand->left = parent;
			 leftOrRight = true;
		 }
		 else {
			 grand->right = parent;
			 leftOrRight = false;
		 }
	 }

	 // **删除节点**
	 delete deletedNode;
	 if (debug) {
		 std::cout << "父节点的值为:" << parent->element << "\t" << "祖父节点的值为:" << grand->element <<"\t" << "child为" << child->element << std::endl << std::endl;
	}
	 // **处理双黑问题**
	 if (deletedColor == BLACK) {
		 std::cout << "执行了修正黑色节点操作\n\n";
		 std::cout << "修改前" << "父节点的值为:" << parent->element << "\t" << "祖父节点的值为:" << grand->element << std::endl << std::endl;
		 fixDelete(child, parent);

		 // **确保祖父指向正确的 parent**
		 if (grand != nullNode) {
			 if (leftOrRight) {
				
				 grand->left = parent;
				 std::cout << "父节点在组节点的左边，修改后" << "父节点的值为:" << parent->element << "\t" << "祖父节点的值为:" << grand->element << std::endl << std::endl;
				
			 }
			 else {
				
				 grand->right = parent;
				 std::cout << "父节点在组节点的右边，修改后" << "父节点的值为:" << parent->element << "\t" << "祖父节点的值为:" << grand->element << std::endl << std::endl;
			 }
		 }
	 }
	/* if (validateRedBlackTree())std::cout << "符合红黑树性质!\n\n";
	 else std::cout << "不符合红黑树性质!\n\n";*/
	 // **调整红黑树**
	 fixRedBlackProperties(header->right, nullptr, nullptr);

 }


 template<class Comparable>
 typename RedBlackTree<Comparable>::RedBlackNode*
	 RedBlackTree<Comparable>::getSuccessor(RedBlackNode* node) {
	 if (!node || node == nullNode) return nullNode;

	 // 处理后继节点（右子树最左端）
	 if (node->right != nullNode) {
		 RedBlackNode* successor = node->right;
		 while (successor->left != nullNode) {
			 successor = successor->left;
		 }
		 return successor;
	 }

	 // 处理前驱节点（左子树最右端）
	 if (node->left != nullNode) {
		 RedBlackNode* predecessor = node->left;
		 while (predecessor->right != nullNode) {
			 predecessor = predecessor->right;
		 }
		 return predecessor;
	 }

	 return nullNode;
 }

 template<class Comparable>
 void RedBlackTree<Comparable>::fixDelete(RedBlackNode*& node, RedBlackNode*& parent) {
	 std::cout << "执行修正操作\n\n";
	 if (!node || !parent || parent == nullNode) return; // 避免访问空指针
	 std::cout << "获取兄弟节点\n\n";
	 // **获取兄弟节点**
	 RedBlackNode* sibling = (parent->left == node) ? parent->right : parent->left;
	
	 if (!sibling || sibling == nullNode) return; // 兄弟节点为空，无法调整
	 if(debug)
	   std::cout << "兄弟节点的值为:" << sibling->element << "\n\n";
	 std::cout << "兄弟节点不为空\n\n";


	 // **情况 1：兄弟节点是红色**，父节点必定为黑色，且必定有黑色子节点，否则黑高不平衡 ，所以只需要对父节点进行单旋转，当兄弟节点是父节点左儿子的时候则右旋转，兄弟节点是右儿子的时候则左旋转
	 if (sibling->color == RED) {
		 std::cout << "兄弟节点是红色**，父节点必定为黑色情况\n\n";
		 parent->color = RED;
		 sibling->color = BLACK;
		 if (parent->left == node)
		 {
			 rotateWithRightChildRemove(parent);
			 std::cout << "删除节点在右边，执行了左旋转，parent值为:" << parent->element << "\n\n";
		 }
		 else {

			
			rotateWithLeftChildRemove(parent);
			 std::cout << "执行了左旋转，parent值为:" << parent->element << "\n\n";
		 }
		 sibling = (parent->left == node) ? parent->right : parent->left;
		 std::cout << "修改后，兄弟节点的值为:" << sibling->element << "\n\n";
	 }

	 // **情况 2：兄弟节点的子节点都是黑色**
	 //如果兄弟是黑色节点，而且父亲节点是红色，只需要将兄弟节点变为红色，将父节点变为黑色即可，体现在下方的else部分
	 /*
	   如果父亲是黑色，不能在以父节点为根节点的子树范围内，保持黑高不变，此子树黑高必须减一，再扩大调整的范围，向上继续修复红黑树。
	   将兄弟节点染为红色（以父节点为根节点的子树黑高减一），再以父亲节点为删除节点，修复红黑树，体现在if部分
	 * */
	 else if (sibling->left->color == BLACK && sibling->right->color == BLACK) {
		 std::cout << "兄弟节点的子节点都是黑色的情况\n\n";
		 sibling->color = RED;
		 if (parent->color == BLACK) {
			 fixDelete(parent, grand); // 递归调整父节点
		 }
		 else {
			 parent->color = BLACK;
		 }
	 }
	 //**情况 3：兄弟节点有红色子节点**
	 /*兄弟节点的左子节点是红色，
	   此时父亲节点的右子树为空，左子树为ll（兄弟节点在父亲节点的左侧，兄弟节点的左子节点在兄弟节点的左侧 left-left）
	   将兄弟节点的颜色染为原来父亲节点的颜色，再将兄弟节点的左子节点和父亲节点染为黑色， 再对父亲节点右旋。
	 */
	 /*
		 兄弟节点的右子节点是红色，此时父亲节点的右子树为空，左子树为lR（left-right）
		  对兄弟节点进行左旋，并交换兄弟节点与兄弟节点的右子节点的颜色，

	 */
	 else {
		 //如果要求的节点在父节点左儿子上。且兄弟节点的左儿子为红色，
		 if (parent->left == node && sibling->right->color == BLACK) {
			 std::cout << "兄弟节点的左儿子为红色的情况\n\n";
			 sibling->left->color = BLACK;
			 sibling->color = RED;
			 rotateWithLeftChildRemove(sibling);

			 sibling = parent->right;
		 }
		 else if (parent->right == node && sibling->left->color == BLACK) {
			 std::cout << "兄弟节点的右儿子为红色的情况\n\n";
			 sibling->right->color = BLACK;
			 sibling->color = RED;
			 rotateWithRightChildRemove(sibling);
			 sibling = parent->left;
		 }

		 std::cout << "再次翻转，兄弟节点的颜色为父节点颜色，父节点颜色染为黑色\n\n";
		 sibling->color = parent->color;
		 parent->color = BLACK;
		 if (parent->left == node) {
			 std::cout << "删除节点在父节点左边\n\n";
			 sibling->right->color = BLACK;
			 std::cout << "旋转前: parent=" << parent->element << ", sibling=" << sibling->element << std::endl;
			 rotateWithRightChildRemove(parent);
			 std::cout << "旋转后: parent=" << parent->element << ", sibling=" << sibling->element << std::endl;
		 }
		 else {
			 std::cout << "删除节点在父节点右边\n\n";
			 sibling->left->color = BLACK;
			 std::cout << "旋转前: parent=" << parent->element << ", sibling=" << sibling->element << std::endl;
			 rotateWithLeftChildRemove(parent);
			 std::cout << "旋转后: parent=" << parent->element << ", sibling=" << sibling->element << std::endl;

		 }
	 }
 }







 template<class Comparable>
 typename bool RedBlackTree<Comparable>::isEmpty() const {
	 return  header->right == nullNode; // 检查根节点是否为空
 }

 template<class Comparable>
 typename void RedBlackTree<Comparable>::makeEmpty() {
	 reclaimMemory(header->right); // 递归释放右链（即整个树）
	 header->right = nullNode; // 让根节点变为空
 }

 template<class Comparable>
 typename RedBlackTree<Comparable>& RedBlackTree<Comparable>::operator=(const RedBlackTree& rhs) {
	 if (this != &rhs) { // 避免自赋值
		 makeEmpty(); // 清空当前树
		 header->right = clone(rhs.header->right); // 复制右链（根节点）
	 }
	 return *this;
 }
 template<class Comparable>
 typename RedBlackTree<Comparable>& RedBlackTree<Comparable>::operator=(RedBlackTree&& rhs) noexcept {
	 if (this != &rhs) { // 避免自赋值
		 makeEmpty(); // 清空当前树
		 header = rhs.header; // 直接转移指针
		 nullNode = rhs.nullNode;

		 rhs.header = nullptr;
		 rhs.nullNode = nullptr;
	 }
	 return *this;
 }


 template<class Comparable>
 typename RedBlackTree<Comparable>::RedBlackNode*
	 RedBlackTree<Comparable>::clone(RedBlackNode* t) const {
	 if (t == nullNode) return nullNode; // 终止条件：遇到 nullNode（叶子节点）

	 // 递归复制当前节点及其左右子树
	 return new RedBlackNode(t->element,
		 clone(t->left),
		 clone(t->right),
		 t->color);
 }

 template<class Comparable>
 typename void RedBlackTree<Comparable>::printTree(const std::string rhs) const {
	 if (isEmpty()) {
		 std::cout << "Empty tree" << std::endl;
	 }
	 else {
		 if (rhs == "中序遍历") {
			 std::cout << "中序遍历:\n\n";
			 printTreeInorder(header->right); // 从根节点开始打印
		 }
		 else if (rhs == "层级遍历") {
			 std::cout << "层级遍历:\n\n";
			 printLevelOrder(header->right); // 从根节点开始打印
		 }
	 }
 }

 template<class Comparable>
 void RedBlackTree<Comparable>::printLevelOrder(RedBlackNode* root) const
 {
	 if (!root || root == nullNode) return; // 防止遍历无效节点

	 std::queue<RedBlackNode*> q;
	 q.push(root);

	 while (!q.empty()) {
		 int levelSize = q.size();
		 for (int i = 0; i < levelSize; i++) {
			 auto node = q.front();
			 q.pop();

			 if (node == nullNode) continue; // 直接跳过 nullNode

			 // 打印节点值和颜色
			 std::cout << node->element << (node->color == RedBlackTree<Comparable>::RED ? "[R] " : "[B] ") << " ";

			 // 只加入 **真实节点** 到队列
			 if (node->left && node->left != nullNode) q.push(node->left);
			 if (node->right && node->right != nullNode) q.push(node->right);
		 }
		 std::cout << std::endl; // 换行表示新的一层
	 }
 }



 template<class Comparable>
 typename void RedBlackTree<Comparable>::printTreeInorder(RedBlackNode* t) const {
	 if (t != nullNode) { // 递归遍历
		 printTreeInorder(t->left); // 先打印左子树
		 std::cout << t->element << " "; // 打印当前节点
		 printTreeInorder(t->right); // 再打印右子树
	 }
 }





 template<class Comparable>
 typename void RedBlackTree<Comparable>::reclaimMemory(RedBlackNode* t) {
	 if (t != nullNode && t != header) {
		 reclaimMemory(t->left);
		 reclaimMemory(t->right);
		 delete t;
	 }

 }


 template<class Comparable>
 typename void RedBlackTree<Comparable>::handleReorient(const Comparable& item)
 {
	 current->color = RED;
	 current->left->color = BLACK;
	 current->right->color = BLACK;
	 /*
	 * 如果 parent 也是红色，则意味着出现了 两个连续的红色节点，违反了红黑树规则。

		为了修正这种情况，我们将 grand 变为红色，尝试调整树的结构。
	 */
	 if (parent->color == RED) {
		 grand->color = RED;
		 if ((item < grand->element) != (item < parent->element)) {
			 parent = rotate(item, grand);
		 }
		 current = rotate(item, great);
		 current->color = BLACK;
	 }
	 header->right->color = BLACK;
 }
 template<class Comparable>
 typename void RedBlackTree<Comparable>::insert(const Comparable& x)
 {
	 current = parent = grand = header;
	 nullNode->element = x;
	 while (current->element != x) {
		 great = grand;
		 grand = parent;
		 parent = current;
		 current = x < current->element ? current->left : current->right;
		 //有两个红儿子
		 if (current->left->color == RED && current->right->color == RED) {
			 handleReorient(x);
		 }
	 }
	 //已经存在节点，插入失败
	 if (current != nullNode)return;
	 nullNode->element =-1;
	 current = new RedBlackNode(x, nullNode, nullNode);
	 //附接到父节点上
	 if (x < parent->element)
		 parent->left = current;
	 else
		 parent->right = current;
	 handleReorient(x);
 }



 template<class Comparable>
 typename RedBlackTree<Comparable>::RedBlackNode* RedBlackTree<Comparable>::rotate(const Comparable& item, RedBlackNode* theParent)
 {
	 if (item < theParent->element) {
		 item < theParent->left->element ?
			 rotateWithLeftChild(theParent->left) :   //LL
			 rotateWithRightChild(theParent->left);  //LR
		 return theParent->left;
	 }
	 else {
		 item < theParent->right->element ?
			 rotateWithLeftChild(theParent->right) :   //RL
			 rotateWithRightChild(theParent->right);  //RR
		 return theParent->right;
	 }
 }

 template<class Comparable>
 void RedBlackTree<Comparable>::rotateWithLeftChild(RedBlackNode*& k2) {
	 RedBlackNode* k1 = k2->left;

	 k2->left = k1->right;  // 连接 k1 的右子树到 k2 的左子树
	 k1->right = k2;        // k2 变成 k1 的右子节点

	 // **更新颜色：新根节点继承原根的颜色**
	 k1->color = k2->color;
	 k2->color = RED;

	 // **更新父节点指向**
	 k2 = k1;
 }

 template<class Comparable>
 void RedBlackTree<Comparable>::rotateWithRightChild(RedBlackNode*& k1) {
	 RedBlackNode* k2 = k1->right;

	 k1->right = k2->left;  // 连接 k2 的左子树到 k1 的右子树
	 k2->left = k1;         // k1 变成 k2 的左子节点

	 // **更新颜色：新根节点继承原根的颜色**
	 k2->color = k1->color;
	 k1->color = RED;

	 // **更新父节点指向**
	 k1 = k2;
 }

 template<class Comparable>
 void RedBlackTree<Comparable>::rotateWithLeftChildRemove(RedBlackNode*& k2) {
	 RedBlackNode* k1 = k2->left;

	 k2->left = k1->right;  // 连接 k1 的右子树到 k2 的左子树
	 k1->right = k2;        // k2 变成 k1 的右子节点

	 // **更新父节点指向**
	 k2 = k1;
 }






