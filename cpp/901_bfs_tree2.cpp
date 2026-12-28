#include <iostream>
#include <queue>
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
    std::queue<TreeNode *> q;

    void nav_bfs(TreeNode *root) {
        q.push(root);
        while (q.empty() == false) {
            int num_in_queue = q.size();
            std::vector<int> level_results;

            while (num_in_queue-- > 0) {
                TreeNode *n = q.front();
                q.pop();
                if (n == nullptr) {
                    continue;
                }
                level_results.push_back(n->val);

                q.push(n->left);
                q.push(n->right);
            }
            if (level_results.size()>0) {
                result.push_back(level_results);
            }
        }
    }

public:
    std::vector<std::vector<int>> levelOrder(TreeNode* root) {
        nav_bfs(root); 
        return result;
    }
};

//    3
//  9   20
// - -15  7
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
