#include <bits/stdc++.h>
#include "double_hashing.cpp"
#include "custom_probing.cpp"

using namespace std;

int global_time = 0;

Double_Hashtable<string, string> *getOrCreateInnerTable(
    Double_Hashtable<string, Double_Hashtable<string, string> *> &outerTable,
    string outer_key)
{
    Double_Hashtable<string, string> **inner_ptr_ptr = outerTable.get(outer_key);

    if (inner_ptr_ptr == nullptr)
    {
        Double_Hashtable<string, string> *new_inner = new Double_Hashtable<string, string>(10);
        outerTable.insert(outer_key, new_inner);
        return new_inner;
    }
    else
    {
        return *inner_ptr_ptr;
    }
}

int main()
{

    Double_Hashtable<string, Double_Hashtable<string, string> *> follower(10);
    Double_Hashtable<string, Double_Hashtable<string, string> *> tweets(10);

    string line;
    while (getline(cin, line))
    {
        if (line.empty())
            continue;

        stringstream ss(line);
        string command;
        ss >> command;

        if (command == "postTweet")
        {
            string user_id, tweet_id;
            if (ss >> user_id >> tweet_id)
            {
                Double_Hashtable<string, string> *tweetTable = getOrCreateInnerTable(tweets, user_id);

                string content = to_string(++global_time) + "_" + "some_content";
                tweetTable->insert(tweet_id, content);

                Double_Hashtable<string, string> *followTable = getOrCreateInnerTable(follower, user_id);
                followTable->insert(user_id, "following");
            }
        }
        else if (command == "follow")
        {
            string follower_id, followee_id;
            if (ss >> follower_id >> followee_id)
            {
                Double_Hashtable<string, string> *followTable = getOrCreateInnerTable(follower, follower_id);
                followTable->insert(followee_id, "following");

                cout << follower_id << " is now following " << followee_id << endl;
            }
        }
        else if (command == "unfollow")
        {
            string follower_id, followee_id;
            if (ss >> follower_id >> followee_id)
            {
                Double_Hashtable<string, string> **followTablePtr = follower.get(follower_id);

                if (followTablePtr == nullptr)
                {
                    cout << "User " << follower_id << " does not exist or follows no one." << endl;
                }
                else
                {
                    (*followTablePtr)->remove(followee_id, followee_id);
                    cout << follower_id << " unfollowed " << followee_id << endl;
                }
            }
        }
        else if (command == "getNewsFeed")
        {
            string user_id;
            if (ss >> user_id)
            {
                cout << "News Feed for " << user_id << ":" << endl;

                // 1. Get the Inner Table of people this user follows
                Double_Hashtable<string, string> **followTablePtr = follower.get(user_id);

                if (followTablePtr == nullptr)
                {
                    cout << "User follows no one." << endl;
                    continue;
                }

                // 2. Get list of all Followee IDs
                vector<pair<string, string>> followees = (*followTablePtr)->get_all_elements();

                // Vector to store all tweets: <Timestamp, TweetID>
                vector<pair<int, string>> feed;

                for (auto p : followees)
                {
                    string followee_id = p.first; 

                    // Get that followee's tweet table
                    Double_Hashtable<string, string> **tweetTablePtr = tweets.get(followee_id);

                    if (tweetTablePtr != nullptr)
                    {
                        // Get all tweets for this followee
                        vector<pair<string, string>> user_tweets = (*tweetTablePtr)->get_all_elements();

                        for (auto t : user_tweets)
                        {
                            string t_content = t.second; 
                            string t_id = t.first;

                            size_t delim = t_content.find('_');
                            if (delim != string::npos)
                            {
                                int time = stoi(t_content.substr(0, delim));
                                feed.push_back({time, t_id});
                            }
                        }
                    }
                }

                // 4. Sort by Time 
                sort(feed.rbegin(), feed.rend());

                int count = 0;
                for (auto f : feed)
                {
                    cout << f.second << endl; 
                    if (++count == 10)
                        break;
                }
            }
        }
    }
    return 0;
}