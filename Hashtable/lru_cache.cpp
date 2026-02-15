#include <bits/stdc++.h>
using namespace std;

list<int> lru_list;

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

        table_size = 2;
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
        table_size = 2;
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
        string str = to_string(key);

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

        if (elements == table_size) 
        {
            evict();
        }

        int idx = hash1(key, table_size);
        if (find(key))
        {
            return false;
        }
        
        int sz = lru_list.size();
        for(int i =0; i<sz; i++){
            if(lru_list.front() == idx){
                lru_list.pop_front();
                break;
            }
            lru_list.push_back(lru_list.front());
            lru_list.pop_front();
        }

        lru_list.push_back(idx);

        
        if (table[idx]) total_collisions++;

        node<S,T> *new_node = new node<S,T>(key, val);
        new_node->next = table[idx];
        table[idx] = new_node;
        elements++;
        insert_count++;
        return true;
    }

    void evict(){

        int idx = lru_list.front();
        node<S, T> *oldest = table[idx];
        node<S, T> *prev = nullptr;

        while(oldest->next){
            prev = oldest;
            oldest = oldest->next;
        }

        if(prev){
            prev->next = nullptr;
        } else {
            table[idx] = nullptr;
            lru_list.remove(idx);
        }
        delete oldest;
        elements--;
    }

    T search(S key)
    {

        int idx = hash1(key, table_size);

        int sz = lru_list.size();
        for(int i =0; i<sz; i++){
            if(lru_list.front() == idx){
                lru_list.pop_front();
                break;
            }
            lru_list.push_back(lru_list.front());
            lru_list.pop_front();
        }

        lru_list.push_back(idx);

        
        node<S,T> *head = table[idx];
        while (head)
        {   
            total_hits++;
            if (head->key == key)
            {
                return head->value;
            }
            
            head = head->next;
        }

        return T();
    }

};

int main() {
    
    cout << "--- Starting Test Case ---" << endl;
    Chain_Hashtable<int, int> lRUCache(1); 

    cout << "put(1, 1)" << endl;
    lRUCache.insert(1, 1);

    cout << "put(2, 2)" << endl;
    lRUCache.insert(2, 2);

    
    // Expected: 1
    // Logic: Key 1 is now MRU (Most Recently Used). Key 2 is LRU.
    int res1 = lRUCache.search(1);
    cout << "get(1) -> Result: " << res1 << endl;

    // Expected: Evicts key 2 (because 1 was just accessed, so 2 is LRU).
    cout << "put(3, 3)" << endl;
    lRUCache.insert(3, 3);

    // Expected: -1 (or 0 in your code) because 2 was evicted.
    int res2 = lRUCache.search(2);
    cout << "get(2) -> Result: " << res2<< endl;

    // Expected: Evicts key 1 (because 1 is now LRU compared to 3).
    cout << "put(4, 4)" << endl;
    lRUCache.insert(4, 4);

    // Expected: -1 (or 0 in your code) because 1 was evicted.
    int res3 = lRUCache.search(1);
    cout << "get(1) -> Result: " << res3  << endl;

    // Expected: 3
    int res4 = lRUCache.search(3);
    cout << "get(3) -> Result: " << res4 << endl;

    // Expected: 4
    int res5 = lRUCache.search(4);
    cout << "get(4) -> Result: " << res5<< endl;

    return 0;
}