#include <bits/stdc++.h>
using namespace std;

template <typename S , typename T>
class node
{

public:
    S key;
    T value;
    node *next;

    node(S k, T v)
    {
        key = k;
        value = v;
        next = nullptr;
    }
};

template <typename S, typename T>
class Chain_Hashtable
{

private:
    int table_size;
    int elements;
    vector<node<S,T>*> table;
    int insert_count;
    int delete_count;
    int prev_elements;
    long long total_collisions;
    long long total_hits;
    int hash_type;

public:
    Chain_Hashtable()
    {

        table_size = 13;
        elements = 0;
        table = vector<node<S,T>*>(table_size, nullptr);
        insert_count = 0;
        delete_count = 0;
        prev_elements = 0;
        total_collisions = 0;
        total_hits = 0;
        hash_type = 1;
    }

    Chain_Hashtable(int type)
    {
        table_size = 13;
        elements = 0; 
        table = vector<node<S,T>*>(table_size, nullptr);
        insert_count = 0;
        delete_count = 0;
        prev_elements = 0;
        total_collisions = 0;
        total_hits = 0;
        hash_type = type;
    }

    ~Chain_Hashtable()
    {
        for (int i = 0; i < table_size; i++)
        {
            node<S,T> *head = table[i];
            while (head)
            {
                node<S,T> *temp = head;
                head = head->next;
                delete temp;
            }
        }
    }

    int hash1(S key, int table_size)
    {   
        string str = key;

        if (hash_type == 1)
        {

            // fnv 1a hashing

            const uint64_t fnv_offset = 0xcbf29ce484222325;
            const uint64_t fnv_prime = 0x100000001b3;

            uint64_t hash = fnv_offset;

            for (char c : str)
            {
                hash ^= static_cast<uint8_t>(c);
                hash *= fnv_prime;
            }

            return static_cast<int>(hash % table_size);
        }

        else
        {

            // djb2 hashing
            uint64_t hash = 5381;
            for (char c : str)

            {
                hash = ((hash << 5) + hash) + static_cast<uint8_t>(c);
            }
            return static_cast<int>(hash % table_size);
        }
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

    bool find(S key)
    {

        int idx = hash1(key, table_size);
        node<S,T> *head = table[idx];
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
    

    bool insert(S key, T val)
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
        if (table[idx]) total_collisions++;

        node<S,T> *new_node = new node<S,T>(key, val);
        new_node->next = table[idx];
        table[idx] = new_node;
        elements++;
        insert_count++;
        return true;
    }

    bool remove(S key, T val)
    {

        if (((double)elements / table_size) < 0.25 && delete_count >= prev_elements / 2 && table_size > 26)
        {
            rehash(prev_prime(table_size / 2));
        }

        int idx = hash1(key, table_size);
        node<S,T> *head = table[idx];
        node<S,T> *prev = nullptr;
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

    bool search(S key, T val)
    {

        int idx = hash1(key, table_size);
        node<S,T> *head = table[idx];
        while (head)
        {   
            total_hits++;
            if (head->key == key && head->value == val)
            {
                return true;
            }
            
            head = head->next;
        }

        return false;
    }

    void rehash(int size)
    {
        vector<node<S,T> *> old_table = table;
        int old_size = table_size;
        prev_elements = elements;
        table_size = size;
        table = vector<node<S,T> *>(table_size, nullptr);

        for (int i = 0; i < old_size; i++)
        {   
            node<S,T> *curr = old_table[i];
            

            while (curr != nullptr)
            {
                node<S,T> *next_node = curr->next; 
                int idx = hash1(curr->key, table_size);

                if (table[idx]) total_collisions++;

                curr->next = table[idx];
                table[idx] = curr;

                curr = next_node;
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

// string random_word(int len)
// {

//     string word = "";
//     for (int i = 0; i < len; i++)
//     {
//         char c = 'a' + rand() % 26;
//         word += c;
//     }
//     return word;
// }

// int main()
// {

//     srand(time(0));
//     int n = 10;
//     vector<string> words;
//     vector<pair<string, int>> data;
//     unordered_set<string> duplicateChecker;
//     Chain_Hashtable<string, int> ht;
//     Chain_Hashtable<string, int> ht1(2);
//     int count = 1;

//     while (words.size() < 10000)
//     {
//         string w = random_word(n);
//         if (duplicateChecker.find(w) == duplicateChecker.end())
//         {
//             duplicateChecker.insert(w);
//             words.push_back(w);
//             ht.insert(w, count);
//             ht1.insert(w, count);
//             data.push_back({w, count});
//         }
//         count++;
//     }

//     for (int i = 0; i < 1000; i++)
//     {
//         int idx = rand() % data.size();
//         ht.search(data[idx].first, data[idx].second);
//         ht1.search(data[idx].first, data[idx].second);
//     }


//     cout << "-----Results for Chain Hashing-----" << endl;
//     cout << "FNV-1a Hashing:" << endl;
//     cout << "Total collisions: " << ht.get_total_collisions() << endl;
//     cout << "Average hits: " << (double)ht.get_total_hits() / 1000.0 << endl;

//     cout << "DJB2 Hashing:" << endl;
//     cout << "Total collisions: " << ht1.get_total_collisions() << endl;
//     cout << "Average hits: " << (double)ht1.get_total_hits() / 1000.0 << endl;
// }