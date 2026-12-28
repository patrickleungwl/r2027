# lc patterns

## trees

### dfs

    nav_node(root)
        process_node(root)
        nav_node(left)
        nav_node(right)

### bfs

    nav_node(root, level)
        process_node(root, level)   // remember our level
        nav_node(root->left, level+1)
        nav_node(root->right, level+1)

    nav_node(root)
        queue.push(root)
        while queue not empty
            // only process this level's nodes
            num = queue.size()
            while num>0:
                node = queue.front
                process_node(node)

                // queue up next level's child nodes
                queue.push(node.left)
                queue.push(node.right)
            
            // the next loop process the next level's nodes
            process_end_of_level()

