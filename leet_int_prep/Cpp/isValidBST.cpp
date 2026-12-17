#include <limits>

using namespace std;

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};

class Solution {
public:
    void recursion(TreeNode* root, int lower, int higher, bool &isBST, int limitInfo) { // limitInfo: 0 -> no limit reached, 1 -> +ve limit reached, 2 -> -ve limit reached, 3 -> +ve and -ve limit reached
        if (root == nullptr) {
            return;
        }

        if (root->val == numeric_limits<int>::max()) {
            if (higher == numeric_limits<int>::max()) {
                if (root->right != nullptr) {
                    isBST = false;
                    return;
                }
                if (limitInfo == 1 || limitInfo == 3) {
                    isBST = false;
                    return;
                }
                if (limitInfo == 2) {
                    limitInfo = 3;
                } else {
                    limitInfo = 1;
                }
                recursion(root->left, lower, higher, isBST, limitInfo);
            } else {
                isBST = false;
                return;
            }
        } else if (root->val == numeric_limits<int>::min()) {
            if (lower == numeric_limits<int>::min()) {
                if (root->left != nullptr) {
                    isBST = false;
                    return;
                }
                if (limitInfo == 2 || limitInfo == 3) {
                    isBST = false;
                    return;
                }
                if (limitInfo == 1) {
                    limitInfo = 3;
                } else {
                    limitInfo = 2;
                }
                recursion(root->right, lower, higher, isBST, limitInfo);
            } else {
                isBST = false;
                return;
            }
        } else if (isBST) {
            if (root->val > lower && root->val < higher) {
                recursion(root->left, lower, root->val, isBST, limitInfo);
                recursion(root->right, root->val, higher, isBST, limitInfo);
            } else {
                isBST = false;
                return;
            }
        }
    }

    bool isValidBST(TreeNode* root) {
        bool isBST = true;
        recursion(root, numeric_limits<int>::min(), numeric_limits<int>::max(), isBST, 0);
        return isBST;
    }
};

/*
IDEA

we need to recurse the tree
each instance check
    if the current node value falls between the lower limit and upper limit allowed
    else bst = false
when recursing right change the lower limit
when recursing left change the upper limit

*/

// https://leetcode.com/problems/validate-binary-search-tree/
