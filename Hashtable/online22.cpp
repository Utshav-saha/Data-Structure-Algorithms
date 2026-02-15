#include <bits/stdc++.h>
#include "double_hashing.cpp"
#include "custom_probing.cpp"

using namespace std;

int main()
{

    Double_Hashtable<string, Probing_Hashtable<string, string> *> outer(1);

    string line;
    while (getline(cin, line))
    {
        if (line.empty())
            continue;

        stringstream ss(line);
        string command;
        ss >> command;

        if (command == "INSERT")
        {

            string group_id, user_id, permission;

            if (ss >> group_id >> user_id >> permission)
            {
                Probing_Hashtable<string, string> **inner_table_ptr = outer.get(group_id);

                if (inner_table_ptr == nullptr)
                {
                    Probing_Hashtable<string, string> *new_inner = new Probing_Hashtable<string, string>(2);
                    new_inner->insert(user_id, permission);
                    outer.insert(group_id, new_inner);
                }
                else
                {
                    (*inner_table_ptr)->insert(user_id, permission);
                }
            }
        }
        else if (command == "SEARCH")
        {
            string group_id, user_id;
            ss >> group_id;

            if (ss >> user_id)
            {
                Probing_Hashtable<string, string> **inner_table_ptr = outer.get(group_id);

                if (inner_table_ptr == nullptr)
                {
                    cout << "Group not found" << endl;
                }
                else
                {
                    string perm = (*inner_table_ptr)->get_val(user_id);
                    if (perm == "")
                    {
                        cout << "User not found" << endl;
                    }
                    else
                    {
                        cout << perm << endl;
                    }
                }
            }
            else
            {
                Probing_Hashtable<string, string> **inner_table_ptr = outer.get(group_id);

                if (inner_table_ptr == nullptr)
                {
                    cout << "Group not found" << endl;
                }
                else
                {
                    (*inner_table_ptr)->print_all();
                }
            }
        }
        else if (command == "DELETE")
        {
            string group_id, user_id;
            if (ss >> group_id >> user_id)
            {
                Probing_Hashtable<string, string> **inner_table_ptr = outer.get(group_id);

                if (inner_table_ptr == nullptr)
                {
                    cout << "Group not found" << endl;
                }
                else
                {
                    bool deleted = (*inner_table_ptr)->remove2(user_id);
                    if (!deleted)
                    {
                        cout << "User not found" << endl;
                    }
                }
            }
        }
    }
    return 0;
}