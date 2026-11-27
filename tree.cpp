#include <iostream>
#include <queue>

using namespace std;
class NodeTree {
 public:
  int data;
  NodeTree* left;
  NodeTree* right;
  NodeTree(int data) {
    this->data = data;
    this->left = NULL;
    this->right = NULL;
  }
};
class Tree {
  NodeTree* root;  // Parent Start of Tree
  NodeTree* getNodeByData(int data) {
    NodeTree* current = root;
    while (current != NULL) {
      if (data == current->data) {
        return current;
      } else if (data > current->data) {
        current = current->right;
      } else {
        current = current->left;
      }
    }
    return NULL;
  }
  NodeTree* getParent(int data) {
    NodeTree* current = getNodeByData(data);
    if (current == NULL || current == root) {
      return NULL;
    } else {
      NodeTree* parent = root;  // Counter
      while (parent != NULL) {
        if (parent->left == current || parent->right == current) {
          return parent;
        } else {
          // JUMP ==> check data ??
          if (current->data > parent->data) {
            parent = parent->right;
          } else {
            parent = parent->left;
          }
        }
      }
      return NULL;  // might not be used but as a best practice and to remove
                    // the warning
    }
  }

  void inOrder(NodeTree* current)  // lda = inorder i assume

  {
    if (!current) return;
    inOrder(current->left);
    cout << current->data << "\t";
    inOrder(current->right);
  }

  int maxDepth(NodeTree* current) {
    if (!current) return 0;
    int l = maxDepth(current->left);
    int r = maxDepth(current->right);
    return (l > r ? l + 1 : r + 1);
  }

  int maxDepthQ(NodeTree* current) {
    if (!current) return 0;
    queue<NodeTree*> q;
    q.push(current);
    int count = 0;
    int currLevel = 1;
    int nextLevel = 0;
    while (!q.empty()) {
      nextLevel = 0;  // reseting next level
      for (int i = 0; i < currLevel; i++) {
        if (q.front()->left) {
          q.push(q.front()->left);
          nextLevel++;
        }
        if (q.front()->right) {
          q.push(q.front()->right);
          nextLevel++;
        }
        q.pop();
      }
      count++;
      currLevel = nextLevel;
    }
    return count;
  }

 public:
  Tree() { root = NULL; }
  void add(int data) {
    // Create Node
    NodeTree* newNode = new NodeTree(data);
    // Tree Empty
    if (root == NULL) {
      root = newNode;
      root->left = NULL;
      root->right = NULL;
    } else {
      // Tree Not Empty
      NodeTree* current = root;
      NodeTree* parent = NULL;
      while (current != NULL) {
        parent = current;
        if (data < current->data) {
          current = current->left;
        } else if (data == current->data) {
          delete newNode;
          return;
        } else  //(data >current->data)
        {
          current = current->right;
        }
      }
      if (parent != NULL) {
        if (data > parent->data) {
          parent->right = newNode;
        } else {
          parent->left = newNode;
        }
      }
    }
  }

  bool getNodeData(int data) {
    NodeTree* current = getNodeByData(data);
    if (current != NULL) {
      return true;
    } else {
      return false;
    }
  }
  int getParentData(int data) {
    NodeTree* current = getParent(data);
    if (current != NULL) {
      return current->data;
    } else {
      return -1;
    }
  }
  NodeTree* maxRight(int data) {
    NodeTree* current = getNodeByData(data);
    // Root
    if (current == NULL) {
      return NULL;
    }
    while (current->right != NULL) {
      current = current->right;
    }

    return current;
  }
  int maxRightData(int data) {
    NodeTree* current = maxRight(data);
    if (current == NULL) {
      return -1;
    } else {
      return current->data;
    }
  }

  void removeNode(int data) {
    NodeTree* current = getNodeByData(data);
    if (current == NULL) {
      return;
    }
    if (current == root) {  // Root
      // ROOT Only
      if (current->right == NULL && current->left == NULL) {
        root = NULL;
      } else if (current->right == NULL) {  // ROOT & leftSide
        root = root->left;

      } else if (current->left == NULL) {  // Root & Right Side
        root = root->right;
      } else {                           // RooT Right Side &Left Side
        NodeTree* newRoot = root->left;  // Arwa
        NodeTree* maxRightNode = maxRight(newRoot->data);  // Skills
        maxRightNode->right = root->right;                 // Team2
        root = newRoot;                                    //
      }

    }
    // not a leafe node and not a root
    else if (current->left || current->right) {
      NodeTree* parent = getParent(current->data);
      if (current->left && current->right)  // both cildren
      {
        NodeTree* newNode = current->left;
        NodeTree* maxRightNode = maxRight(
            newNode->data);  // if it has no right it will be the node itself
        maxRightNode->right = current->right;  // Team2

        // am i on the left or right of my parent
        parent->left == current ? parent->left = newNode
                                : parent->right = newNode;

      } else if (current->left) {  // only one node on the left
        // am i on the left or right of my parent
        parent->left == current ? parent->left = current->left
                                : parent->right = current->left;
      } else {  //  only one node on the right
        // am i on the left or right of my parent
        parent->left == current ? parent->left = current->right
                                : parent->right = current->right;
      }
    } else {  // leaf node
      NodeTree* parent = getParent(current->data);
      parent->left == current ? parent->left = NULL : parent->right = NULL;
    }

    delete current;
  }
  void display() { inOrder(root); }
  int maxDepth() { return maxDepth(root); }
  int maxDepthQ() { return maxDepthQ(root); }
};

int main() {
  Tree t;
  t.add(50);
  t.add(50);
  t.add(40);
  t.add(30);
  t.add(45);
  t.add(60);
  t.add(70);
  t.add(65);

  // t.removeNode(30);
  // t.removeNode(40);
  // t.removeNode(45);
  // t.removeNode(50);
  // t.removeNode(60);
  // t.removeNode(70);
  // t.removeNode(65);

  t.display();
  cout << endl;
  cout << t.maxDepth();
  cout << endl;
  cout << t.maxDepthQ();

  return 0;
}
