#include <bits/stdc++.h>
using namespace std;

#define c1 17
#define c2 11

template <typename S, typename T>
class Probing_Hashtable
{

private:
    int table_size;
    int elements;
    vector<pair<S, pair<T, int>>> table; // key , (value, state)  state: 0=empty, 1=occupied, 2=deleted
    int insert_count;
    int delete_count;
    int prev_elements;
    long long total_collisions;
    long long total_hits;
    int hash_type;
    int prime2;

public:
    Probing_Hashtable()
    {

        table_size = 13;
        elements = 0;
        table = vector<pair<S, pair<T, int>>>(table_size, make_pair(S(), make_pair(T(), 0)));
        insert_count = 0;
        delete_count = 0;
        prev_elements = 0;
        total_collisions = 0;
        total_hits = 0;
        hash_type = 1;
        prime2 = 11;
    }

    Probing_Hashtable(int type)
    {
        table_size = 13;
        elements = 0;
        table = vector<pair<S, pair<T, int>>>(table_size, make_pair(S(), make_pair(T(), 0)));
        insert_count = 0;
        delete_count = 0;
        prev_elements = 0;
        total_collisions = 0;
        total_hits = 0;
        hash_type = type;
        prime2 = 11;
    }

    ~Probing_Hashtable()
    {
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

    int auxHash(S key)
    {
        string str = key;
        int hash = 0;
        for (char c : str)
        {
            hash += static_cast<int>(c);
        }
        return prime2 - (hash % prime2);
    }

    T get_val(S key)
    {

        int idx = hash1(key, table_size);
        int hash = idx;

        int aux = auxHash(key);

        int i = 0;
        while (table[idx].second.second != 0)
        {
            total_hits++;
            if (table[idx].first == key && table[idx].second.second == 1)
            {
                return (table[idx].second.first);
            }
            i++;
            idx = (hash + i * aux) % table_size;
            if (i > table_size)
                break;
        }
        return T();
    }

    void print_all()
    {
        bool found = false;
        for (int i = 0; i < table_size; i++)
        {
            if (table[i].second.second == 1)
            {
                cout << "(" << table[i].first << ", " << table[i].second.first << ") ";
                found = true;
            }
        }
        if (!found)
            cout << "Not found";
        cout << endl;
    }

    bool insert(S key, T val)
    {

        if (((double)elements / table_size) > 0.5 && insert_count >= prev_elements / 2)
        {
            rehash(next_prime(2 * table_size));
        }

        int idx = hash1(key, table_size);
        int hash = idx;

        int aux = auxHash(key);

        int i = 0;
        while (table[idx].second.second == 1)
        {
            if (table[idx].first == key)
                return false;
            i++;
            idx = ((long long)hash + (long long)c1 * i * aux + (long long)c2 * i * i) % table_size;
            total_collisions++;
        }
        table[idx] = make_pair(key, make_pair(val, 1));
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
        int hash = idx;

        int aux = auxHash(key);

        int i = 0;
        while (table[idx].second.second != 0)
        {
            if (table[idx].first == key && table[idx].second.first == val)
            {

                elements--;
                delete_count++;
                table[idx] = make_pair(S(), make_pair(T(), 2));
                return true;
            }
            i++;
            idx = ((long long)hash + (long long)c1 * i * aux + (long long)c2 * i * i) % table_size;
        }
        return false;
    }

    bool remove2(S key)
    {

        if (((double)elements / table_size) < 0.25 && delete_count >= prev_elements / 2 && table_size > 26)
        {
            rehash(prev_prime(table_size / 2));
        }

        int idx = hash1(key, table_size);
        int hash = idx;

        int aux = auxHash(key);

        int i = 0;
        while (table[idx].second.second != 0)
        {
            if (table[idx].first == key)
            {

                cout << "Deleted key: " << key << " with value: " << table[idx].second.first << endl;
                elements--;
                delete_count++;
                table[idx] = make_pair(S(), make_pair(T(), 2));
                return true;
            }
            i++;
            idx = ((long long)hash + (long long)c1 * i * aux + (long long)c2 * i * i) % table_size;
        }
        return false;
    }

    bool search(S key, T val)
    {

        int idx = hash1(key, table_size);
        int hash = idx;

        int aux = auxHash(key);

        int i = 0;
        while (table[idx].second.second != 0)
        {
            total_hits++;
            if (table[idx].first == key && table[idx].second.first == val)
            {
                return true;
            }
            i++;
            idx = ((long long)hash + (long long)c1 * i * aux + (long long)c2 * i * i) % table_size;
            if (i > table_size)
                break;
        }
        return false;
    }

    void rehash(int size)
    {
        vector<pair<S, pair<T, int>>> old_table = table;
        int old_size = table_size;
        prev_elements = elements;
        table_size = size;
        prime2 = prev_prime(table_size);
        table = vector<pair<S, pair<T, int>>>(table_size, make_pair(S(), make_pair(T(), 0)));
        elements = 0;

        for (int i = 0; i < old_size; i++)
        {

            if (old_table[i].second.second == 1)
            {
                S key = old_table[i].first;
                T val = old_table[i].second.first;
                int idx = hash1(key, table_size);
                int hash = idx;

                int aux = auxHash(key);

                int j = 0;
                while (table[idx].second.second == 1)
                {
                    j++;
                    idx = ((long long)hash + (long long)c1 * j * aux + (long long)c2 * j * j) % table_size;
                    total_collisions++;
                }
                table[idx] = make_pair(key, make_pair(val, 1));
                elements++;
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

    int max_cluster()
    {
        int max_cluster_size = 0;
        int current_cluster_size = 0;

        for (int i = 0; i < 2 * table_size; i++)
        {
            int index = i % table_size; 

            if (table[index].second.second == 1)
            {
                current_cluster_size++;
            }
            else
            {
                max_cluster_size = max(max_cluster_size, current_cluster_size);
                current_cluster_size = 0;
            }
        }

        max_cluster_size = max(max_cluster_size, current_cluster_size);

        return max_cluster_size;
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
//     Probing_Hashtable<string, int> ht;
//     Probing_Hashtable<string, int> ht1(2);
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

//     cout << "-----Results for Custom Probing-----" << endl;

//     cout << "FNV-1a Hashing:" << endl;
//     cout << "Total collisions: " << ht.get_total_collisions() << endl;
//     cout << "Average hits: " << (double)ht.get_total_hits() / 1000.0 << endl;

//     cout << "DJB2 Hashing:" << endl;
//     cout << "Total collisions: " << ht1.get_total_collisions() << endl;
//     cout << "Average hits: " << (double)ht1.get_total_hits() / 1000.0 << endl;
// }