#include <iostream>
#include <string>
#include <vector>

 struct TreeNode {
     int val;
     TreeNode *left;
     TreeNode *right;
     TreeNode() : val(0), left(nullptr), right(nullptr) {}
     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};
 
class Solution {
    std::vector<std::vector<int>> result;

    void nav_bfs(TreeNode *root, int level) {
        if (root == nullptr) {
            return;
        }

        // record our values on this left
        if (result.size() <= level) {
            result.emplace_back(std::vector<int>());
        }
        std::vector<int>& level_vals = result[level];
        level_vals.push_back(root->val);
        std::cout << "pushed val:" << root->val << " to level:" << level << '\n';
        
        // dive down
        nav_bfs(root->left, level+1);
        nav_bfs(root->right, level+1);
    }

public:
    std::vector<std::vector<int>> levelOrder(TreeNode* root) {
        nav_bfs(root,0); 
        return result;
    }
};

//    3
//  9   20
// - - 7  15
// expect traverse left to right, level by level
// 3
// 9,20
// 15,7

int main() {
    TreeNode root;
    root.val = 3;
    root.right = new TreeNode(20);
    root.left = new TreeNode(9);
    root.right->right = new TreeNode(7);
    root.right->left = new TreeNode(15);

    Solution s;
    auto result = s.levelOrder(&root);
    for (const auto &level : result) {
        for (const auto &v : level) {
            std::cout << v << ' ';
        }
        std::cout << '\n';
    }
}
