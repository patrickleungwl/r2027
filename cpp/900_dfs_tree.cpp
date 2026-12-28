#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};

class Solution {
    std::vector<std::string> result;

    void nav_tree(TreeNode* node, std::string s) {
        if (s.size()>0) {
            s.append("->");
        }
        s.append(std::to_string(node->val));

        // reached the end
        if (node->left == nullptr && node->right == nullptr) {
            result.push_back(s);
            return;
        }

        if (node->left != nullptr) {
            nav_tree(node->left, s); 
        }
        if (node->right != nullptr) {
            nav_tree(node->right, s); 
        }
    }

public:
    std::vector<std::string> binaryTreePaths(TreeNode* root) {
        std::string s;
        nav_tree(root, s);   
        return result;
    }
};

//     1
//  2    3
// - 5  - -

int main() {
    TreeNode root;
    root.val = 1;
    root.right = new TreeNode(3);
    root.left = new TreeNode(2);
    root.left->right = new TreeNode(5);

    Solution s;
    auto result = s.binaryTreePaths(&root);
    for (const auto &r : result) {
        std::cout << r << '\n';
    }
}
