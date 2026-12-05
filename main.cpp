#include <iomanip>
#include <iostream>
#include <queue>
using namespace std;

struct TreeNode {
  int data;
  TreeNode *left;
  TreeNode *right;
  TreeNode(int data) : data(data), left(NULL), right(NULL) {}
};

//recursive DFS
int maxDepthRecursive(TreeNode *root) {
  if (root == NULL)
    return 0;

  return 1 + max(maxDepthRecursive(root->left), maxDepthRecursive(root->right));
}

//iterative BFS, one loop pass per level
int maxDepthIterative(TreeNode *root) {
  if (root == NULL)
    return 0;

  queue<TreeNode *> nodes;
  nodes.push(root);
  int depth = 0;

  while (!nodes.empty()) {
    int levelSize = nodes.size();

    for (int i = 0; i < levelSize; i++) {
      TreeNode *current = nodes.front();
      nodes.pop();

      if (current->left != NULL)
        nodes.push(current->left);
      if (current->right != NULL)
        nodes.push(current->right);
    }

    depth++;
  }

  return depth;
}

// Free memory
void deleteTree(TreeNode *root) {
  if (root == NULL)
    return;

  deleteTree(root->left);
  deleteTree(root->right);
  delete root;
}

void test(const string &name, TreeNode *root, int expected) {
  cout << left << setw(18) << name + ":"
       << "Recursive = " << maxDepthRecursive(root)
       << ", Iterative = " << maxDepthIterative(root)
       << "  (expected " << expected << ")" << endl;
  deleteTree(root);
}

int main() {
  // empty tree
  test("Empty tree", NULL, 0);

  // single node
  test("Single node", new TreeNode(1), 1);

  // root with a single left child only
  TreeNode *onlyLeft = new TreeNode(1);
  onlyLeft->left = new TreeNode(2);
  test("Only left child", onlyLeft, 2);

  // path that bends every step: 10 -> right 20 -> left 30 -> right 40 -> left 50
  TreeNode *zigzag = new TreeNode(10);
  zigzag->right = new TreeNode(20);
  zigzag->right->left = new TreeNode(30);
  zigzag->right->left->right = new TreeNode(40);
  zigzag->right->left->right->left = new TreeNode(50);
  test("Zigzag path", zigzag, 5);

  // a binary search tree with values 8, 3, 10, 1, 6, 14, 4, 7, 13
  TreeNode *bst = new TreeNode(8);
  bst->left = new TreeNode(3);
  bst->right = new TreeNode(10);
  bst->left->left = new TreeNode(1);
  bst->left->right = new TreeNode(6);
  bst->left->right->left = new TreeNode(4);
  bst->left->right->right = new TreeNode(7);
  bst->right->right = new TreeNode(14);
  bst->right->right->left = new TreeNode(13);
  test("BST example", bst, 4);

  // the longest path is hidden inside the small left branch, the right side is a leaf
  TreeNode *hiddenDeep = new TreeNode(1);
  hiddenDeep->left = new TreeNode(2);
  hiddenDeep->right = new TreeNode(7);
  hiddenDeep->left->right = new TreeNode(3);
  hiddenDeep->left->right->left = new TreeNode(5);
  hiddenDeep->left->right->right = new TreeNode(4);
  hiddenDeep->left->right->left->left = new TreeNode(6);
  test("Deep left branch", hiddenDeep, 5);

  return 0;
}
