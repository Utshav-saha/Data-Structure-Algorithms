#include <bits/stdc++.h>
#include "double_hashing.cpp"
#include "custom_probing.cpp"

using namespace std;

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

    Double_Hashtable<string, int> db1(1);
    Double_Hashtable<string, int> db2(2);

    Probing_Hashtable<string, int> cp1(1);
    Probing_Hashtable<string, int> cp2(2);

    vector<string> words;
    vector<pair<string, int>> data;
    unordered_set<string> duplicateChecker;
    int count = 1;

    while (words.size() < 10000)
    {
        string w = random_word(n);
        if (duplicateChecker.find(w) == duplicateChecker.end())
        {
            duplicateChecker.insert(w);
            words.push_back(w);
            data.push_back({w, count});

            
            db1.insert(w, count);
            db2.insert(w, count);
            cp1.insert(w, count);
            cp2.insert(w, count);
        }
        count++;
    }

    for (int i = 0; i < 1000; i++)
    {
        int idx = rand() % data.size();
        string key = data[idx].first;
        int val = data[idx].second;

        
        db1.search(key, val);
        db2.search(key, val);
        cp1.search(key, val);
        cp2.search(key, val);
    }

    cout << "======================================" << endl;

    cout << "----- Results for Double Hashing -----" << endl;
    cout << "FNV-1a Hashing:" << endl;
    cout << "Total collisions: " << db1.get_total_collisions() << endl;
    cout << "Average hits: " << (double)db1.get_total_hits() / 1000.0 << endl;
    cout << "DJB2 Hashing:" << endl;
    cout << "Total collisions: " << db2.get_total_collisions() << endl;
    cout << "Average hits: " << (double)db2.get_total_hits() / 1000.0 << endl;

    
    cout << "Max Cluster Size: " << db1.max_cluster() << endl;
    cout << "Max Cluster Size: " << db2.max_cluster() << endl;

    cout << endl;

    cout << "----- Results for Custom Probing -----" << endl;
    cout << "FNV-1a Hashing:" << endl;
    cout << "Total collisions: " << cp1.get_total_collisions() << endl;
    cout << "Average hits: " << (double)cp1.get_total_hits() / 1000.0 << endl;
    cout << "DJB2 Hashing:" << endl;
    cout << "Total collisions: " << cp2.get_total_collisions() << endl;
    cout << "Average hits: " << (double)cp2.get_total_hits() / 1000.0 << endl;


    cout << "Max Cluster Size: " << cp1.max_cluster() << endl;
    cout << "Max Cluster Size: " << cp2.max_cluster() << endl;
    return 0;
}