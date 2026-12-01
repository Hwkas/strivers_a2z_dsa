#include <iostream>

class TreeNode
{
public:
    int data;
    TreeNode *left, *right;
    TreeNode() : data(0), left(NULL), right(NULL) {}
    TreeNode(int x) : data(x), left(NULL), right(NULL) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : data(x), left(left), right(right) {}
};

struct NodeData
{
    int min;
    int max;
    int size;
};

NodeData findLargestBSTSize(TreeNode *root)
{
    if (!root)
    {
        return {INT_MAX, INT_MIN, 0};
    }

    NodeData left = findLargestBSTSize(root->left);
    NodeData right = findLargestBSTSize(root->right);

    if (root->data > left.max && root->data < right.min)
    {
        return {
            std::min(root->data, left.min),
            std::max(root->data, right.max),
            left.size + right.size + 1};
    }
    return {INT_MIN, INT_MAX, std::max(left.size, right.size)};
}

int largestBST(TreeNode *root)
{
    return findLargestBSTSize(root).size;
}

// https://www.naukri.com/code360/problems/largest-bst-subtree_893103