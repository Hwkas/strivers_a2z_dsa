#include <iostream>

struct TreeNode
{
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};

// My Solution
TreeNode *buildBST(std::vector<int> &preorder, int idx, int min, int max)
{
    if (
        idx == preorder.size() ||
        preorder[idx] < min ||
        preorder[idx] > max)
    {
        return nullptr;
    }

    TreeNode *root = new TreeNode(preorder[idx]);

    int right_start = idx + 1;

    while (right_start < preorder.size() && preorder[right_start] < root->val)
    {
        right_start++;
    }

    root->left = buildBST(preorder, idx + 1, min, root->val);
    root->right = buildBST(preorder, right_start, root->val, max);

    return root;
}

// Striver's Solution
TreeNode *buildBST(std::vector<int> &preorder, int &idx, int max)
{
    if (
        idx == preorder.size() ||
        preorder[idx] > max)
    {
        return nullptr;
    }

    TreeNode *root = new TreeNode(preorder[idx++]);

    root->left = buildBST(preorder, idx, root->val);
    root->right = buildBST(preorder, idx, max);

    return root;
}

TreeNode *bstFromPreorder(std::vector<int> &preorder)
{
    // return buildBST(preorder, 0, INT_MIN, INT_MAX);

    int idx = 0;
    return buildBST(preorder, idx, INT_MAX);
}

int main()
{
    std::vector<int> preorder = {8, 5, 1, 7, 10, 12};

    bstFromPreorder(preorder);

    return 0;
}

// https://leetcode.com/problems/construct-binary-search-tree-from-preorder-traversal/description/