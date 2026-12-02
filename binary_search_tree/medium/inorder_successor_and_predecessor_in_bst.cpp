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

// int findCeil(TreeNode *node, int x)
// {
//     int ceil = -1;

//     while (node)
//     {
//         if (node->data > x)
//         {
//             ceil = node->data;
//             node = node->left;
//         }
//         else
//         {
//             node = node->right;
//         }
//     }

//     return ceil;
// }

// int findfloor(TreeNode *root, int X)
// {
//     int floor = -1;

//     while (root)
//     {
//         if (root->data < X)
//         {
//             floor = root->data;
//             root = root->right;
//         }
//         else
//         {
//             root = root->left;
//         }
//     }

//     return floor;
// }

// std::pair<int, int> predecessorSuccessor(TreeNode *root, int key)
// {
//     return {findfloor(root, key), findCeil(root, key)};
// }

std::pair<int, int> predecessorSuccessor(TreeNode *root, int key)
{
    int predecessor = -1, successor = -1;

    TreeNode *curr = root;

    while (curr)
    {
        if (curr->data < key)
        {
            predecessor = curr->data;
            curr = curr->right;
        }
        else
        {
            curr = curr->left;
        }
    }

    curr = root;

    while (curr)
    {
        if (curr->data > key)
        {
            successor = curr->data;
            curr = curr->left;
        }
        else
        {
            curr = curr->right;
        }
    }

    return {predecessor, successor};
}

// https://www.naukri.com/code360/problems/predecessor-and-successor-in-bst_893049?leftPanelTabValue=PROBLEM