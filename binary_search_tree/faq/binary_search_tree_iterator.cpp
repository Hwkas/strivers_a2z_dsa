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
// class BSTIterator
// {
//     std::queue<int> q;

//     void populate_q(TreeNode *root)
//     {
//         if (!root)
//         {
//             return;
//         }

//         populate_q(root->left);

//         q.push(root->val);

//         populate_q(root->right);
//     }

// public:
//     BSTIterator(TreeNode *root)
//     {
//         populate_q(root);
//     }

//     int next()
//     {
//         if (q.empty())
//         {
//             return -1;
//         }

//         int val = q.front();

//         q.pop();

//         return val;
//     }

//     bool hasNext()
//     {
//         return !q.empty();
//     }
// };

// Striver's Solution
class BSTIterator
{
    std::stack<TreeNode *> st;

    void push_left(TreeNode *node)
    {
        while (node)
        {
            st.push(node);
            node = node->left;
        }
    }

public:
    BSTIterator(TreeNode *root)
    {
        push_left(root);
    }

    int next()
    {
        TreeNode *curr = st.top();
        st.pop();

        push_left(curr->right);

        return curr->val;
    }

    bool hasNext()
    {
        return !st.empty();
    }
};

/**
 * Your BSTIterator object will be instantiated and called as such:
 * BSTIterator* obj = new BSTIterator(root);
 * int param_1 = obj->next();
 * bool param_2 = obj->hasNext();
 */

//  https://leetcode.com/problems/binary-search-tree-iterator/