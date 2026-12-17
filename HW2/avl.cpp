// Implement only this file. See avl.h and the assignment for contracts.
#include "avl.h"

int nodeHeight(const Node *node) { return node ? node->height : 0; } // TODO

void updateHeight(Node *node) {
  int l = nodeHeight(node->left);
  int r = nodeHeight(node->right);
  node->height = 1 + (l > r ? l : r);
} // TODO

int balanceFactor(const Node *node) {
  if (!node)
    return 0;
  return nodeHeight(node->left) - nodeHeight(node->right);
} // TODO

Node *rotateLeft(Node *root) {
  Node *pivot = root->right;
  root->right = pivot->left;
  pivot->left = root;
  updateHeight(root);
  updateHeight(pivot);
  return pivot;
} // TODO

Node *rotateRight(Node *root) {
  Node *pivot = root->left;
  root->left = pivot->right;
  pivot->right = root;
  updateHeight(root);
  updateHeight(pivot);
  return pivot;
} // TODO

Node *rebalance(Node *root) {
  if (!root)
    return root;
  updateHeight(root);

  int bf = balanceFactor(root);
  if (bf > 1) {
    if (balanceFactor(root->left) < 0)
      root->left = rotateLeft(root->left);
    return rotateRight(root);
  }

  if (bf < -1) {
    if (balanceFactor(root->right) > 0)
      root->right = rotateRight(root->right);
    return rotateLeft(root);
  }
  return root;
} // TODO

Node *insertNode(Node *root, Node *newNode) {
  if (!root)
    return newNode;

  if (newNode->data.departure < root->data.departure)
    root->left = insertNode(root->left, newNode);
  else
    root->right = insertNode(root->right, newNode);
  return rebalance(root); // TODO
}

Node *deleteNode(Node *root, int departure) {
  if (!root)
    return nullptr;
  if (departure < root->data.departure) {
    root->left = deleteNode(root->left, departure);
  } else if (departure > root->data.departure) {
    root->right = deleteNode(root->right, departure);
  } else {
    if (!root->left || !root->right) {
      Node *child = root->left ? root->left : root->right;
      delete root;
      return child;
    }
    Node *succ = root->right;
    while (succ->left)
      succ = succ->left;
    root->data = succ->data;
    root->right = deleteNode(root->right, succ->data.departure);
  }
  return rebalance(root); // TODO
}

const Node *findNode(const Node *root, int departure) {
  while (root) {
    if (departure == root->data.departure)
      return root;
    root = departure < root->data.departure ? root->left : root->right;
  }
  return nullptr; // TODO
}

const Node *earliestNode(const Node *root, int departure) {
  const Node *best = nullptr;
  while (root) {
    if (root->data.departure >= departure) {
      best = root;
      root = root->left;
    } else {
      root = root->right;
    }
  }
  return best; // TODO
}

void findRange(const Node *root, int start, int end, const Node *results[],
               int &count) {
  if (!root || start > end)
    return;
  if (start < root->data.departure)
    findRange(root->left, start, end, results, count);
  if (root->data.departure >= start && root->data.departure <= end)
    results[count++] = root;
  if (end > root->data.departure)
    findRange(root->right, start, end, results, count); // TODO
}
