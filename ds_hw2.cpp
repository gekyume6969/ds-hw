#include<iostream>
using namespace std;

struct Node
{
    int data;
    bool isRed;
    Node* right;
    Node* left;
};

class rbtree
{
    
    public:
    Node* root;
    rbtree()
    {
        root = NULL;
    }
    Node* left_rotate(Node* root)
    {
        Node* newRoot = root->right;
        root->right = newRoot->left;
        newRoot->left = root;
        return newRoot;
    }
    Node* right_rotate(Node* root)
    {
        Node* newRoot = root->left;
        root->left = newRoot->right;
        newRoot->right = root;
        return newRoot;         
    }
    Node* color_change(Node* root)
    {
        root->isRed = !root->isRed;
        if(root->left != NULL)
        {
            root->left->isRed = !root->left->isRed;
        }
        if(root->right != NULL)
        {
            root->right->isRed = !root->right->isRed;
        }
        return root;
    }
    static bool is_red(const Node* node)
    {
        return node != nullptr && node->isRed;
    }

    void fix_red_pair(Node*& subtree, Node* parent, Node* child)
    {
        Node* grandparent = subtree;
        if (grandparent->left == parent)
        {
            if (parent->right == child)
                grandparent->left = left_rotate(parent);
            subtree = right_rotate(grandparent);
        }
        else
        {
            if (parent->left == child)
                grandparent->right = right_rotate(parent);
            subtree = left_rotate(grandparent);
        }
        subtree->isRed = false;
        grandparent->isRed = true;
    }

    void find_node_to_insert(Node*& subtree, Node*& newNode,
                             Node** parentLink = nullptr,
                             Node** grandparentLink = nullptr)
    {
        Node** currentLink = &subtree;
        Node* current = subtree;
        Node* parent = parentLink == nullptr ? nullptr : *parentLink;

        if (current == nullptr)
        {
            // 3. Insert a red leaf.
            subtree = newNode;

            // 4. Repair a red pair created by insertion.
            if (is_red(parent))
                fix_red_pair(*grandparentLink, parent, newNode);
            return;
        }

        // 1. Flip colors before descending.
        if (is_red(current->left) && is_red(current->right))
        {
            color_change(current);
            if (current == root)
                current->isRed = false;
        }

        // 2. Repair a red pair created by the color change.
        if (is_red(parent) && is_red(current))
        {
            fix_red_pair(*grandparentLink, parent, current);
            if (*grandparentLink == current)
            {
                // A double rotation made current the black subtree root.
                currentLink = grandparentLink;
                parentLink = nullptr;
            }
            else
            {
                // A single rotation made parent the black subtree root.
                parentLink = grandparentLink;
                currentLink = parent->left == current ? &parent->left : &parent->right;
            }
        }

        if (newNode->data < current->data)
            find_node_to_insert(current->left, newNode, currentLink, parentLink);
        else
            find_node_to_insert(current->right, newNode, currentLink, parentLink);
    }

    void insert(int data)
    {
        Node* newNode = new Node();
        newNode->data = data;
        newNode->isRed = true;
        newNode->left = nullptr;
        newNode->right = nullptr;

        if (root == nullptr)
            root = newNode;
        else
            find_node_to_insert(root, newNode);

        // 5. Keep the root black.
        root->isRed = false;
    }
    void level_order_traversal(int nodeCount) const
    {
        if (root == nullptr)
            return;

        Node** queue = new Node*[nodeCount];
        int front = 0;
        int rear = 0;
        queue[rear++] = root;

        while (front < rear)
        {
            Node* current = queue[front++];
            if (front > 1)
                cout << ' ';
            if(current->isRed)
                cout << current->data * -1;
            else
            cout << current->data;

            if (current->left != nullptr)
                queue[rear++] = current->left;
            if (current->right != nullptr)
                queue[rear++] = current->right;
        }

        cout << '\n';
        delete[] queue;
    }

};

int main()
{
    int n;
    if (!(cin >> n) || n < 0)
        return 0;
    rbtree tree;
    for (int i = 0; i < n; ++i)
    {
        int data;
        if (!(cin >> data))
            return 0;
        tree.insert(data);
    }
    tree.level_order_traversal(n);
    return 0;
}
