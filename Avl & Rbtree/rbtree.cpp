#include <bits/stdc++.h>
using namespace std;

template <typename K, typename V>
class Node
{
public:
    K key;
    Node *parent;
    Node *left;
    Node *right;
    int color; // red = 1 black = 0
    V value;
    int subtree_size;

    Node(K k, V v)
    {
        key = k;
        value = v;
        parent = nullptr;
        left = nullptr;
        right = nullptr;
        color = 1;
        subtree_size = 1;
    }
};

template <typename K, typename V>
class rb_tree
{

public:
    Node<K, V> *root;

    rb_tree()
    {
        root = nullptr;
    }

    int get_subtree_size(Node<K, V> *n)
    {
        if (!n)
            return 0;
        return n->subtree_size;
    }

    int getColor(Node<K, V> *n)
    {
        if (!n)
            return 0;
        return n->color;
    }

    void right_rotate(Node<K, V> *x)
    {
        Node<K, V> *new_parent = x->left;
        x->left = new_parent->right;

        if (new_parent->right)
        {
            new_parent->right->parent = x;
        }

        new_parent->parent = x->parent;
        if (!x->parent)
        {
            root = new_parent;
        }
        else if (x == x->parent->left)
        {
            x->parent->left = new_parent;
        }
        else
        {
            x->parent->right = new_parent;
        }

        new_parent->right = x;
        x->parent = new_parent;

        x->subtree_size = 1 + get_subtree_size(x->left) + get_subtree_size(x->right);
        new_parent->subtree_size = 1 + get_subtree_size(new_parent->left) + get_subtree_size(new_parent->right);
    }

    void left_rotate(Node<K, V> *x)
    {
        Node<K, V> *new_parent = x->right;
        x->right = new_parent->left;

        if (new_parent->left)
        {
            new_parent->left->parent = x;
        }

        new_parent->parent = x->parent;
        if (!x->parent)
        {
            root = new_parent;
        }
        else if (x == x->parent->left)
        {
            x->parent->left = new_parent;
        }
        else
        {
            x->parent->right = new_parent;
        }

        new_parent->left = x;
        x->parent = new_parent;

        x->subtree_size = 1 + get_subtree_size(x->left) + get_subtree_size(x->right);
        new_parent->subtree_size = 1 + get_subtree_size(new_parent->left) + get_subtree_size(new_parent->right);
    }

    void balance_insert(Node<K, V> *child)
    {
        Node<K, V> *uncle;

        // Red - Red
        while (child->parent && child->parent->color == 1)
        {

            Node<K, V> *grand = child->parent->parent;

            // Parent on Left
            if (child->parent == grand->left)
            {
                uncle = grand->right;

                // Uncle Red
                if (uncle && uncle->color == 1)
                {
                    uncle->color = 0;
                    child->parent->color = 0;
                    grand->color = 1;

                    child = grand;
                }

                // Uncle Black
                else
                {

                    // Left - Right ---> Left - Left
                    if (child == child->parent->right)
                    {
                        child = child->parent;
                        left_rotate(child);
                    }

                    // Left - Left

                    // Parent - Granndpa color swap
                    child->parent->color = 0;
                    Node<K, V> *new_grand = child->parent->parent;
                    new_grand->color = 1;
                    right_rotate(new_grand);
                }
            }

            // Parent on Right
            else
            {
                uncle = grand->left;

                // Uncle Red
                if (uncle && uncle->color == 1)
                {
                    uncle->color = 0;
                    child->parent->color = 0;
                    grand->color = 1;

                    child = grand;
                }

                // Uncle Black
                else
                {

                    // Right - Left ---> Right - Right
                    if (child == child->parent->left)
                    {
                        child = child->parent;
                        right_rotate(child);
                    }

                    // Right - Right

                    // Parent - Granndpa color swap
                    child->parent->color = 0;
                    Node<K, V> *new_grand = child->parent->parent;
                    new_grand->color = 1;
                    left_rotate(new_grand);
                }
            }
        }
        root->color = 0;
    }

    int insert(K key, V value)
    {
        if (search(key))
            return 0;

        Node<K, V> *child = new Node<K, V>(key, value);
        if (!root)
        {
            root = child;
            root->color = 0;
            return 1;
        }

        Node<K, V> *parent = nullptr;
        Node<K, V> *current = root;

        while (current)
        {
            parent = current;
            current->subtree_size++;

            if (child->key < current->key)
            {
                current = current->left;
            }
            else
            {
                current = current->right;
            }
        }
        child->parent = parent;
        if (child->key < parent->key)
        {
            parent->left = child;
        }
        else
        {
            parent->right = child;
        }
        child->color = 1;

        balance_insert(child);
        return 1;
    }

    int search(K key)
    {
        Node<K, V> *curr = root;
        while (curr)
        {
            if (curr->key == key)
            {
                return 1;
            }
            else if (key < curr->key)
            {
                curr = curr->left;
            }
            else
            {
                curr = curr->right;
            }
        }
        return 0;
    }

    Node<K, V> *successor(Node<K, V> *x)
    {
        Node<K, V> *curr = x;
        while (curr && curr->left)
        {
            curr = curr->left;
        }

        return curr;
    }

    void transplant(Node<K, V> *u, Node<K, V> *v)
    {
        if (!u->parent)
        {
            root = v;
        }
        else if (u == u->parent->left)
        {
            u->parent->left = v;
        }
        else
        {
            u->parent->right = v;
        }

        if (v)
        {
            v->parent = u->parent;
        }
    }

    void balance_remove(Node<K, V> *x, Node<K, V> *parent)
    {
        Node<K, V> *sibling;

        // X not red cases (3,4)
        while (x != root && getColor(x) == 0)
        {
            // X on left
            if (x == parent->left)
            {
                sibling = parent->right;

                // Sibling Red (Case 3) -- > convert to case 4
                if (getColor(sibling) == 1)
                {
                    sibling->color = 0;
                    parent->color = 1;
                    left_rotate(parent);
                    sibling = parent->right;
                }

                // Sibling Black (Case 4)
                Node<K, V> *left_nephew = sibling->left;
                Node<K, V> *right_nephew = sibling->right;

                // Both nephews black - 4.3
                if ((!left_nephew || left_nephew->color == 0) && (!right_nephew || right_nephew->color == 0))
                {
                    sibling->color = 1;
                    x = parent; // check upwards recursively
                    parent = x->parent;
                }
                else
                {
                    // Right nephew black , left nephew red
                    if (!right_nephew || right_nephew->color == 0)
                    {
                        if (sibling->left)
                            left_nephew->color = 0;
                        sibling->color = 1;
                        right_rotate(sibling);
                        sibling = parent->right;
                    }

                    else
                    {

                        // Right nephew red
                        sibling->color = parent->color;
                        parent->color = 0;
                        if (sibling->right)
                            sibling->right->color = 0;
                        left_rotate(parent);
                        x = root;
                    }
                }
            }

            // X on right
            else
            {
                sibling = parent->left;

                // Sibling Red (Case 3) -- > convert to case 4
                if (getColor(sibling) == 1)
                {
                    sibling->color = 0;
                    parent->color = 1;
                    right_rotate(parent);
                    sibling = parent->left;
                }

                // Sibling Black (Case 4)
                Node<K, V> *left_nephew = sibling->left;
                Node<K, V> *right_nephew = sibling->right;

                // Both nephews black
                if ((!left_nephew || left_nephew->color == 0) && (!right_nephew || right_nephew->color == 0))
                {
                    sibling->color = 1;
                    x = parent; // check recursively up
                    parent = x->parent;
                }
                else
                {
                    // Left nephew black , right nephew red
                    if (!left_nephew || left_nephew->color == 0)
                    {
                        if (right_nephew)
                            right_nephew->color = 0;
                        sibling->color = 1;
                        left_rotate(sibling);
                        sibling = parent->left;
                    }

                    // Left nephew red
                    sibling->color = parent->color;
                    parent->color = 0;
                    if (sibling->left)
                        sibling->left->color = 0;
                    right_rotate(parent);
                    x = root;
                }
            }
        }
        if (x)
        {
            x->color = 0;
        }
    }

    int remove(Node<K, V> *x)
    {
        Node<K, V> *curr = root;
        Node<K, V> *parent;
        while (curr)
        {
            if (curr->key == x->key)
            {
                break;
            }
            else if (x->key < curr->key)
            {
                curr = curr->left;
            }
            else
            {
                curr = curr->right;
            }
        }
        if (!curr)
        {
            return 0;
        }
        int color = curr->color;
        Node<K, V> *temp;
        if (!curr->left)
        {
            temp = curr->right;
            parent = curr->parent;
            transplant(curr, curr->right);
        }
        else if (!curr->right)
        {
            temp = curr->left;
            parent = curr->parent;
            transplant(curr, curr->left);
        }
        else
        {
            Node<K, V> *succ = successor(curr->right);
            color = succ->color;
            temp = succ->right;
            if (succ->parent == curr)
            {
                parent = succ;
            }
            else
            {
                parent = succ->parent;
                transplant(succ, succ->right);
                succ->right = curr->right;
                succ->right->parent = succ;
            }
            transplant(curr, succ);
            succ->left = curr->left;
            succ->left->parent = succ;
            succ->color = curr->color;
            succ->subtree_size = curr->subtree_size;
        }

        Node<K, V> *mover = parent;
        while (mover)
        {
            mover->subtree_size = 1 + get_subtree_size(mover->left) + get_subtree_size(mover->right);
            mover = mover->parent;
        }

        delete curr;
        if (color == 0)
        {
            balance_remove(temp, parent);
        }
        return 1;
    }

    int num_less_than(K key)
    {
        Node<K, V> *curr = root;
        int count = 0;
        while (curr)
        {
            if (key <= curr->key)
            {
                curr = curr->left;
            }
            else
            {
                count += 1 + get_subtree_size(curr->left);
                curr = curr->right;
            }
        }
        return count;
    }
};

int main()
{

    int n;
    if (cin >> n)
    {
        cout << n << endl;
        rb_tree<int, int> tree;
        for (int i = 0; i < n; i++)
        {
            int e, x;
            cin >> e >> x;
            int result = 0;

            if (e == 0)
            {
                Node<int, int> program(x, 0);
                result = tree.remove(&program);
                cout << e << " " << x << " " << result << endl;
            }
            else if (e == 1)
            {
                result = tree.insert(x, 0);
                cout << e << " " << x << " " << result << endl;
            }
            else if (e == 2)
            {
                result = tree.search(x);
                cout << e << " " << x << " " << result << endl;
            }
            else if (e == 3)
            {
                result = tree.num_less_than(x);
                cout << e << " " << x << " " << result << endl;
            }
        }
    }
    return 0;
}