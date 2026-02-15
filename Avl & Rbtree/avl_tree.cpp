#include <bits/stdc++.h>
using namespace std;

template <typename K, typename V>
class Node
{
public:
    K key;
    Node *left;
    Node *right;
    int height;
    V val;

    Node(K k)
    {
        key = k;
        left = nullptr;
        right = nullptr;
        height = 1;
        val = V();
    }
};

template <typename K, typename V>
int get_height(Node<K, V> *n)
{
    if (!n)
        return 0;
    return n->height;
}

template <typename K, typename V>
Node<K, V> *right_rotate(Node<K, V> *y)
{
    Node<K, V> *x = y->left;
    Node<K, V> *r = x->right;

    x->right = y;
    y->left = r;

    y->height = 1 + max(get_height(y->left), get_height(y->right));
    x->height = 1 + max(get_height(x->left), get_height(x->right));

    return x;
}

template <typename K, typename V>
Node<K, V> *left_rotate(Node<K, V> *x)
{
    Node<K, V> *y = x->right;
    Node<K, V> *l = y->left;

    y->left = x;
    x->right = l;

    x->height = 1 + max(get_height(x->left), get_height(x->right));
    y->height = 1 + max(get_height(y->left), get_height(y->right));

    return y;
}

template <typename K, typename V>
Node<K, V> *insert(Node<K, V> *node, K key, int &flag)
{
    if (!node)
    {
        flag = 1;
        return new Node<K, V>(key);
    }

    if (key < node->key)
        node->left = insert(node->left, key, flag);
    else if (key > node->key)
        node->right = insert(node->right, key, flag);
    else
    {
        flag = 0;
        return node;
    }

    node->height = 1 + max(get_height(node->left), get_height(node->right));

    int diff = get_height(node->left) - get_height(node->right);

    // Left Left
    if (diff > 1 && key < node->left->key)
        return right_rotate(node);

    // Right Right
    if (diff < -1 && key > node->right->key)
        return left_rotate(node);

    // Left Right
    if (diff > 1 && key > node->left->key)
    {
        node->left = left_rotate(node->left);
        return right_rotate(node);
    }

    // Right Left
    if (diff < -1 && key < node->right->key)
    {
        node->right = right_rotate(node->right);
        return left_rotate(node);
    }

    return node;
}

template <typename K, typename V>
Node<K, V> *successor(Node<K, V> *root)
{
    Node<K, V> *curr = root;
    while (curr && curr->left)
    {
        curr = curr->left;
    }

    return curr;
}

template <typename K, typename V>
Node<K, V> *remove(Node<K, V> *root, K key, int &flag)
{
    if (!root)
    {
        flag = 0;
        return root;
    }

    if (key < root->key)
        root->left = remove(root->left, key, flag);
    else if (key > root->key)
        root->right = remove(root->right, key, flag);
    else
    {
        flag = 1;
        if ((!root->left) || (!root->right))
        {
            Node<K, V> *temp = root->left ? root->left : root->right;

            if (!temp)
            {
                temp = root;
                root = nullptr;
            }
            else
                *root = *temp;

            delete temp;
        }
        else
        {
            Node<K, V> *temp = successor(root->right);
            root->key = temp->key;
            int dummy = 0;
            root->right = remove(root->right, temp->key, dummy);
        }
    }

    if (!root)
        return root;

    root->height = 1 + max(get_height(root->left), get_height(root->right));
    int diff = get_height(root->left) - get_height(root->right);

    // Left Left
    if (diff > 1 && key < root->left->key)
        return right_rotate(root);

    // Right Right
    if (diff < -1 && key > root->right->key)
        return left_rotate(root);

    // Left Right
    if (diff > 1 && key > root->left->key)
    {
        root->left = left_rotate(root->left);
        return right_rotate(root);
    }

    // Right Left
    if (diff < -1 && key < root->right->key)
    {
        root->right = right_rotate(root->right);
        return left_rotate(root);
    }

    return root;
}

template <typename K, typename V>
void pre_order(Node<K, V> *root)
{
    if (root != nullptr)
    {
        cout << root->key << " ";
        pre_order(root->left);
        pre_order(root->right);
    }
}

template <typename K, typename V>
void in_order(Node<K, V> *root)
{
    if (root != nullptr)
    {
        in_order(root->left);
        cout << root->key << " ";
        in_order(root->right);
    }
}

template <typename K, typename V>
void post_order(Node<K, V> *root)
{
    if (root != nullptr)
    {
        post_order(root->left);
        post_order(root->right);
        cout << root->key << " ";
    }
}

template <typename K, typename V>
void level_order(Node<K, V> *root)
{
    if (!root)
        return;
    queue<Node<K, V> *> q;
    q.push(root);
    while (!q.empty())
    {
        Node<K, V> *temp = q.front();
        q.pop();
        cout << temp->key << " ";
        if (temp->left)
            q.push(temp->left);
        if (temp->right)
            q.push(temp->right);
    }
}

int main()
{

    Node<int, int> *root = nullptr;
    int n;
    if (cin >> n)
    {
        cout << n << endl;
        while (n--)
        {
            int e, x;
            cin >> e >> x;
            int flag = -1;

            if (e == 1)
            {
                root = insert(root, x, flag);
                cout << e << " " << x << " " << flag << endl;
            }
            else if (e == 0)
            {
                root = remove(root, x, flag);
                cout << e << " " << x << " " << flag << endl;
            }
            else if (e == 2)
            {
                if (x == 1)
                    pre_order(root);
                else if (x == 2)
                    in_order(root);
                else if (x == 3)
                    post_order(root);
                else if (x == 4)
                    level_order(root);
                cout << endl;
            }
        }
    }
    return 0;
}
