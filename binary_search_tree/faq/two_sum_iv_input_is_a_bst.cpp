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

class BSTIterator
{
private:
    std::stack<TreeNode *> left_st;
    std::stack<TreeNode *> right_st;

    void pushLeft(TreeNode *node)
    {
        while (node)
        {
            left_st.push(node);
            node = node->left;
        }
    }

    void pushRight(TreeNode *node)
    {
        while (node)
        {
            right_st.push(node);
            node = node->right;
        }
    }

public:
    BSTIterator(TreeNode *root)
    {
        pushLeft(root);
        pushRight(root);
    }

    int next()
    {
        TreeNode *curr = left_st.top();
        left_st.pop();

        pushLeft(curr->right);

        return curr->val;
    }

    int previous()
    {
        TreeNode *curr = right_st.top();
        right_st.pop();

        pushRight(curr->left);

        return curr->val;
    }
};

bool findTarget(TreeNode *root, int k)
{
    if (!root)
    {
        return false;
    }

    BSTIterator it(root);

    int left = it.next();
    int right = it.previous();

    while (left < right)
    {
        if (left + right == k)
        {
            return true;
        }

        if (left + right < k)
        {
            left = it.next();
        }
        else
        {
            right = it.previous();
        }
    }

    return false;
}

// https://leetcode.com/problems/two-sum-iv-input-is-a-bst/