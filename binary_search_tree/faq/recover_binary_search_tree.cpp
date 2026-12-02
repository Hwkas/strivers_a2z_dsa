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

TreeNode *previous = nullptr;
TreeNode *first = nullptr;
TreeNode *middle = nullptr;
TreeNode *last = nullptr;

void findViolations(TreeNode *root)
{
    if (!root)
    {
        return;
    }

    findViolations(root->left);

    if (previous && root->val < previous->val)
    {
        if (!first)
        {
            first = previous;
            middle = root;
        }
        else
        {
            last = root;
        }
    }

    previous = root;

    findViolations(root->right);
}

void recoverTree(TreeNode *root)
{
    // Globals keep their values between calls (LeetCode runs all testcases in one process), so reset them
    previous = first = middle = last = nullptr;

    findViolations(root);

    (first && last) ? std::swap(first->val, last->val) : std::swap(first->val, middle->val);
}

// https://leetcode.com/problems/recover-binary-search-tree/description/