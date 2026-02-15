#include <bits/stdc++.h>
#include "chain_hashing.cpp"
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

    Chain_Hashtable<string, int> ch1(1);
    Chain_Hashtable<string, int> ch2(2);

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

            ch1.insert(w, count);
            ch2.insert(w, count);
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

        ch1.search(key, val);
        ch2.search(key, val);
        db1.search(key, val);
        db2.search(key, val);
        cp1.search(key, val);
        cp2.search(key, val);
    }

    cout << "======================================" << endl;

    cout << "----- Results for Chaining -----" << endl;
    cout << "FNV-1a Hashing:" << endl;
    cout << "Total collisions: " << ch1.get_total_collisions() << endl;
    cout << "Average hits: " << (double)ch1.get_total_hits() / 1000.0 << endl;
    cout << "DJB2 Hashing:" << endl;
    cout << "Total collisions: " << ch2.get_total_collisions() << endl;
    cout << "Average hits: " << (double)ch2.get_total_hits() / 1000.0 << endl;
    cout << endl;

    cout << "----- Results for Double Hashing -----" << endl;
    cout << "FNV-1a Hashing:" << endl;
    cout << "Total collisions: " << db1.get_total_collisions() << endl;
    cout << "Average hits: " << (double)db1.get_total_hits() / 1000.0 << endl;
    cout << "DJB2 Hashing:" << endl;
    cout << "Total collisions: " << db2.get_total_collisions() << endl;
    cout << "Average hits: " << (double)db2.get_total_hits() / 1000.0 << endl;
    cout << endl;

    cout << "----- Results for Custom Probing -----" << endl;
    cout << "FNV-1a Hashing:" << endl;
    cout << "Total collisions: " << cp1.get_total_collisions() << endl;
    cout << "Average hits: " << (double)cp1.get_total_hits() / 1000.0 << endl;
    cout << "DJB2 Hashing:" << endl;
    cout << "Total collisions: " << cp2.get_total_collisions() << endl;
    cout << "Average hits: " << (double)cp2.get_total_hits() / 1000.0 << endl;

    return 0;
}