#include <bits/stdc++.h>
using namespace std;

class node
{

public:
    string key;
    int value;
    node *next;

    node(string k, int v)
    {
        key = k;
        value = v;
        next = nullptr;
    }
};

class Hashtable
{

private:
    int table_size;
    int elements;
    vector<node *> table;
    int insert_count;
    int delete_count;
    int prev_elements;
    long long total_collisions;
    long long total_hits;

public:
    Hashtable()
    {

        table_size = 13;
        elements = 0;
        table = vector<node *>(table_size, nullptr);
        insert_count = 0;
        delete_count = 0;
        prev_elements = 0;
        total_collisions = 0;
        total_hits = 0;
    }

    Hashtable(int size, int num)
    {
        table_size = size;
        elements = 0; // FIXED: Should start at 0, 'num' was incorrectly setting initial count
        table = vector<node *>(table_size, nullptr);
        insert_count = 0;
        delete_count = 0;
        prev_elements = 0;
        total_collisions = 0;
        total_hits = 0;
    }

    ~Hashtable()
    {
        for (int i = 0; i < table_size; i++)
        {
            node *head = table[i];
            while (head)
            {
                node *temp = head;
                head = head->next;
                delete temp;
            }
        }
    }

    // int hash1(string &str, int table_size)
    // {

    //     // fnv 1a hashing

    //     const uint64_t fnv_offset = 0xcbf29ce484222325;
    //     const uint64_t fnv_prime = 0x100000001b3;

    //     uint64_t hash = fnv_offset;

    //     for (char c : str)
    //     {
    //         hash ^= static_cast<uint8_t>(c);
    //         hash *= fnv_prime;
    //     }

    //     return static_cast<int>(hash % table_size);
    // }

    int hash1(string &str, int table_size)
    {

        // djb2 hashing
        uint64_t hash = 5381;
        for (char c : str)

        {
            hash = ((hash << 5) + hash) + static_cast<uint8_t>(c);
        }
        return static_cast<int>(hash % table_size);
    }

    bool check_prime(int n)
    {
        if (n == 1 || n == 0)
            return false;
        if (n <= 3)
            return true;
        for (int i = 2; i * i <= n; i++)
        {
            if (n % i == 0)
                return false;
        }
        return true;
    }

    int next_prime(int n)
    {
        int prime = n;
        bool found = false;
        while (!found)
        {
            prime++;
            if (check_prime(prime))
                found = true;
        }
        return prime;
    }

    int prev_prime(int n)
    {
        int prime = n;
        bool found = false;
        while (!found && prime > 1)
        {
            prime--;
            if (check_prime(prime))
                found = true;
        }
        return prime;
    }

    bool find(string key)
    {

        int idx = hash1(key, table_size);
        node *head = table[idx];
        while (head)
        {
            if (head->key == key)
            {
                return true;
            }
            head = head->next;
        }

        return false;
    }

    bool insert(string key, int val)
    {

        if (((double)elements / table_size) > 0.5 && insert_count >= prev_elements / 2)
        {
            rehash(next_prime(2 * table_size));
        }

        int idx = hash1(key, table_size);
        if (find(key))
        {
            return false;
        }
        if (table[idx])
            total_collisions++;

        node *new_node = new node(key, val);
        new_node->next = table[idx];
        table[idx] = new_node;
        elements++;
        insert_count++;
        return true;
    }

    bool remove(string key, int val)
    {

        if (((double)elements / table_size) < 0.25 && delete_count >= prev_elements / 2 && table_size > 26)
        {
            rehash(prev_prime(table_size / 2));
        }

        int idx = hash1(key, table_size);
        node *head = table[idx];
        node *prev = nullptr;
        while (head)
        {
            if (head->key == key && head->value == val)
            {
                if (!prev)
                {
                    table[idx] = head->next;
                }
                else
                {
                    prev->next = head->next;
                }
                delete head;
                elements--;
                delete_count++;
                return true;
            }
            prev = head;
            head = head->next;
        }
        return false;
    }

    bool search(string key, int val)
    {

        int idx = hash1(key, table_size);
        node *head = table[idx];
        while (head)
        {
            if (head->key == key && head->value == val)
            {
                return true;
            }
            total_hits++;
            head = head->next;
        }

        return false;
    }

    void rehash(int size)
    {
        vector<node *> old_table = table;
        int old_size = table_size;
        prev_elements = elements;
        table_size = size;
        table = vector<node *>(table_size, nullptr);

        // FIXED: Do NOT set elements = 0 here.
        // We are moving existing nodes, so the count stays the same.

        for (int i = 0; i < old_size; i++)
        {
            node *head = old_table[i];
            while (head != nullptr)
            {
                node *next_node = head->next; // Save next pointer

                // Recalculate index
                int idx = hash1(head->key, table_size);

                // Move node to new table (reuse the node, don't use 'new')
                head->next = table[idx];
                table[idx] = head;

                head = next_node; // Move to next in old list
            }
        }
        insert_count = 0;
        delete_count = 0;
    }

    long long get_total_collisions()
    {
        return total_collisions;
    }

    long long get_total_hits()
    {
        return total_hits;
    }
};

string random_word(int len)
{

    string word = "";
    for (int i = 0; i < len; i++)
    {
        char c = 'a' + rand() % 26;
        word += c;
    }
    return word;
}

int main()
{

    srand(time(0));
    int n = 10;
    vector<string> words;
    vector<pair<string, int>> data;
    unordered_set<string> duplicateChecker;
    Hashtable ht;
    int count = 1;

    while (words.size() < 10000)
    {
        string w = random_word(n);
        if (duplicateChecker.find(w) == duplicateChecker.end())
        {
            duplicateChecker.insert(w);
            words.push_back(w);
            ht.insert(w, count);
            data.push_back({w, count});
        }
        count++;
    }

    for (int i = 0; i < 1000; i++)
    {
        int idx = rand() % data.size();
        ht.search(data[idx].first, data[idx].second);
    }

    cout << "Total collisions: " << ht.get_total_collisions() << endl;
    cout << "Average hits: " << (double)ht.get_total_hits() / 1000.0 << endl;
}