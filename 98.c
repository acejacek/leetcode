/*
    Given the root of a binary tree, determine if it is a valid binary search tree (BST).

    A valid BST is defined as follows:

    - The left subtree of a node contains only nodes with keys strictly less than the node's key.
    - The right subtree of a node contains only nodes with keys strictly greater than the node's key.
    - Both the left and right subtrees must also be binary search trees.
*/

/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     struct TreeNode *left;
 *     struct TreeNode *right;
 * };
 */

#include <limits.h>

static bool traverseLeft(struct TreeNode*, long int, long int, long int);
static bool traverseRight(struct TreeNode*, long int, long int, long int);

static bool traverseRight(struct TreeNode* node, long int parent, long int min, long int max)
{  
    if (!node) return true;
    if (node->val <= parent) return false;
    if (node->val >= max) return false;

    bool result = traverseLeft(node->left, node->val, min, node->val) &&
                  traverseRight(node->right, node->val, node->val, max);

    return result;
}

static bool traverseLeft(struct TreeNode* node, long int parent, long int min, long int max)
{  
    if (!node) return true;
    if (node->val >= parent) return false;
    if (node->val <= min) return false;

    bool result = traverseLeft(node->left, node->val, min, node->val) &&
                  traverseRight(node->right, node->val, node->val, max);

    return result;
}

bool isValidBST(struct TreeNode* root)
{
    return traverseLeft(root->left, root->val, LONG_MIN, root->val) &&
           traverseRight(root->right, root->val, root->val, LONG_MAX);
}

