# bfs

One level at a time. 

## remember

    nav_node(root, level)
        process_node(root, level)   // remember our level
        nav_node(root->left, level+1)
        nav_node(root->right, level+1)

### or using queues

    nav_node(root)
        queue.push(root)
        while (queue not empty)
            // only process this level's nodes
            num_in_queue = queue.size()
            while num_in_queue:
                node = queue.front()
                queue.pop()
                process_node(node)  // work on this node

                // queue up next level's child nodes
                queue.push(node.left)
                queue.push(node.right)

            // the next loop process the next level's nodes
            process_end_of_level()


## code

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

### second solution using queues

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

