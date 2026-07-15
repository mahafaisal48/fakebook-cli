#pragma once
#include <iostream>
#include <fstream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include "user.h"
#include "DoublyList.h"
using namespace std;

string generatePassword(int length = 8)
{
    string chars = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    string password;
    for (int i = 0; i < length; i++) {
        password += chars[rand() % chars.size()];
    }
    return password;
}

class DummyDataGenerator
{
    bool stringExists(const vector<string>& v, const string& s)
    {
        for (int i = 0; i < v.size(); i++) {
            if (v[i] == s)
                return true;
        }
        return false;
    }
    void UniqueString(vector<string>& v, const string& s)
    {
        if (!stringExists(v, s))
            v.push_back(s);
    }
    bool isConnection(const vector<string>& keys, size_t a, size_t b)
    {
        string k1 = to_string(a) + ":" + to_string(b);
        string k2 = to_string(b) + ":" + to_string(a);
        for (int i = 0; i < keys.size(); i++) {
            if (keys[i] == k1 or keys[i] == k2)
                return true;
        }
        return false;
    }
    void addConnection(vector<string>& keys, size_t a, size_t b)
    {
        if (!isConnection(keys, a, b))
            keys.push_back(to_string(a) + ":" + to_string(b));
    }
    bool requestExists(const vector<string>& keys, size_t a, size_t b)
    {
        string k = to_string(a) + ">" + to_string(b);
        for (int i = 0; i < keys.size(); i++) {
            if (keys[i] == k)
                return true;
        }
        return false;
    }
    void addRequest(vector<string>& keys, size_t a, size_t b)
    {
        string k = to_string(a) + ">" + to_string(b);
        if (!requestExists(keys, a, b))
            keys.push_back(k);
    }
    size_t MaxID(DoublyList<User*>& allUsers)
    {
        size_t maxId = 0;
        for (auto it = allUsers.begin(); it != allUsers.end(); it++)
        {
            User* u = *it;
            if (u && u->getUserId() > maxId)
                maxId = u->getUserId();
        }
        return maxId;
    }
    vector<string> ExistingMails(DoublyList<User*>& allUsers)
    {
        vector<string> emails;
        for (auto it = allUsers.begin(); it != allUsers.end(); it++)
        {
            User* u = *it;
            if (u != nullptr)
                UniqueString(emails, u->getEmail());
        }
        ifstream reader("all_users.txt");
        if (reader)
        {
            string line;
            while (getline(reader, line))
            {
                if (line.empty())
                    continue;

                vector<string> parts;
                string cur;
                for (int i = 0; i < line.size(); i++)
                {
                    char c = line[i];
                    if (c == '#')
                    {
                        parts.push_back(cur);
                        cur.clear();
                    }
                    else
                        cur += c;
                }
                parts.push_back(cur);

                if (parts.size() >= 3)
                    UniqueString(emails, parts[2]);
            }
            reader.close();
        }
        return emails;
    }
    string makeUniqueEmail(const string& UserName, vector<string>& used)
    {
        string name;
        name.reserve(UserName.size());
        for (int i = 0; i < UserName.size(); i++)
        {
            char c = UserName[i];
            name += (c == ' ' ? '_' : (char)tolower(c));
        }
        string mail = name + "@fakebook.com";
        int suffix = 1;
        while (stringExists(used, mail))
        {
            mail = name + to_string(suffix++) + "@fakebook.com";
        }
        used.push_back(mail);
        return mail;
    }
    bool isFriend(User* a, User* b)
    {
        if (a == nullptr or b == nullptr)
            return false;
        for (auto it = a->getFriendsList().begin(); it != a->getFriendsList().end(); it++)
        {
            if (*it != nullptr and (*it)->getUserId() == b->getUserId())
                return true;
        }
        return false;
    }
    bool isPending(User* to, User* from)
    {
        for (auto it = to->getRequestsList().begin(); it != to->getRequestsList().end(); it++)
        {
            if (*it != nullptr and (*it)->getUserId() == from->getUserId())
                return true;
        }
        return false;
    }
public:
    void generate(DoublyList<User*>& allUsers, size_t& userCounter, size_t& postCounter)
    {
        srand((unsigned)time(nullptr));
        size_t startId = MaxID(allUsers);
        if (startId == 0)
            startId = 1;

        ofstream("posts.txt", ios::trunc).close();
        ofstream("friends.txt", ios::trunc).close();
        ofstream("requests.txt", ios::trunc).close();
        vector<string> names = {
            "Belly","Conrad","Jeremiah","Laurel","Steven","Maha","Abeeha","Taiba",
            "Taylor","Cameron","Susannah","Skye","Arif","Mina","Jessa","Salman",
            "Hani","Ayan","Ahmad","Fatima","Bilal","Sania","Ali","Noor","Sara",
            "Tariq","Iman","Nabeel","Sahil","Huma","Yasir","Hira","Rafi","Zoya",
            "Hamza","Zain","Anaya","Ibrahim","Farah","Rania","Nashit","Maryam",
            "Umair","Hassan","Aqsa","Elena","Jonah","Henry","Lola","Sophia",
            "Umer","Fatima","","Kiran","Zanish","Afroze","Mahliqa","Aleeha"
        };
        vector<string> cities = {
            "Lahore","Karachi","Islamabad","Boston","Paris","NewYork","Riyadh","Multan","Faislabad", "Mecca"
        };
        vector<string> societies = {
            "Model Town","DHA","Bahria Town","Gulberg","Johar Town","Cantt","Garden Town","Valencia","Lake City", "Society-404", "Society-505"
        };
        vector<string> countries = {
            "Pakistan","United States","United Kingdom","Canada","Australia","Saudi Arabia", "France", "Korea"
        };
        vector<string> postsText = {
            "Long walk at sunset.","Enjoying coffee.","Weekend vibes.","Debugging again.",
             "DSA made me question all my life decisions.","Walked into ITU 8am class… still half asleep.",
             "Got caught sleeping in Data Structures lecture… worth it.", "Finally passed all test cases .",
             "Wish I was at Cousins Beach instead of debugging right now.",
             "Conrad > Jeremiah. No debate.","Somewhere between Cousins Beach and compiler errors.",
             "POV: You’re debugging with 0 clue what’s happening.",
             "Crying in binary rn.",  "Long walks on campus thinking about memory leaks.","Wrote code, cried, repeated. Aesthetic."
        };
        vector<string> usedEmails = ExistingMails(allUsers);
        ofstream usersFile("all_users.txt", ios::app);
        size_t firstNewId = startId + 1;
        for (size_t i = 0; i < names.size(); i++)
        {
            userCounter = startId++;
            string name = names[i];
            if (name.empty())
                name = "User" + to_string(userCounter);

            string email = makeUniqueEmail(name, usedEmails);
            string pass = generatePassword();
            char gender = (i % 2 == 0) ? 'F' : 'M';
            int age = 18 + rand() % 10;
            bool isPublic = (rand() % 2 == 0);
            address addr(
                cities[rand() % cities.size()],
                societies[rand() % societies.size()],
                countries[rand() % countries.size()]
            );
            date dob(1995 + rand() % 10, 1 + rand() % 12, 1 + rand() % 28);
            User* u = new User(userCounter, email, pass, gender, age, isPublic, addr, dob, name);
            allUsers.push_back(u);
            usersFile << u->getUserId() << "#" << u->get_name() << "#" << u->getEmail() << "#" << u->getPassword()
                << "#" << u->getGender() << "#" << u->getAge() << "#" << (u->getIsPublic() ? "public" : "private")
                << "#" << addr.get_city() << "#" << addr.get_society() << "#" << addr.get_country()
                << "#" << dob.get_yr() << "#" << dob.get_mon() << "#" << dob.get_day() << "\n";
        }
        usersFile.close();

        ofstream postsFile("posts.txt", ios::app);
        for (auto it = allUsers.begin(); it != allUsers.end(); it++)
        {
            User* u = *it;
            if (u->getUserId() < firstNewId)
                continue;

            int n = 1 + rand() % 3;
            for (int j = 0; j < n; j++)
            {
                postCounter++;
                string text = postsText[rand() % postsText.size()];

                time_t now = time(nullptr);
                int randomMinutes = (7 + rand() % 4);
                int tempChoice = (rand() % 2 == 0) ? 1 : -1;
                now += tempChoice * randomMinutes * 60;
                char buffer[26];
                ctime_s(buffer, sizeof(buffer), &now);
                string timeStamp = string(buffer);
                if (!timeStamp.empty() && timeStamp.back() == '\n')
                    timeStamp.pop_back();
                postsFile << postCounter << "#" << u->getUserId() << "#" << text << "#" << timeStamp << "#true\n";
                Post* p = new Post(postCounter, u->getUserId(), text, timeStamp, true);
                u->getPosts().push_back(p);
            }
        }
        postsFile.close();

        vector<User*> Users;
        for (auto it = allUsers.begin(); it != allUsers.end(); it++) {
            if (*it)
                Users.push_back(*it);
        }
        vector<string> userLinks;
        for (int i = 0; i < Users.size(); i++)
        {
            User* tempUser = Users[i];
            int temp = 1 + rand() % 3;
            int count = 0;

            while (temp > 0 && count < 40)
            {
                count++;
                User* v = Users[rand() % Users.size()];
                if (!v || v == tempUser)
                    continue;
                if (isConnection(userLinks, tempUser->getUserId(), v->getUserId()))
                    continue;
                if (isFriend(tempUser, v)) {
                    addConnection(userLinks, tempUser->getUserId(), v->getUserId());
                    continue;
                }
                tempUser->getFriendsList().push_back(v);
                v->getFriendsList().push_back(tempUser);
                addConnection(userLinks, tempUser->getUserId(), v->getUserId());
                temp--;
            }
        }
        ofstream friendsFile("friends.txt", ios::app);
        for (auto it = allUsers.begin(); it != allUsers.end(); it++)
        {
            User* u = *it;
            if (u == nullptr) {
                friendsFile << "\n";
                continue;
            }
            friendsFile << u->getUserId() << ":";
            bool first = true;
            for (auto i = u->getFriendsList().begin(); i != u->getFriendsList().end(); i++)
            {
                if (*i == nullptr)
                    continue;
                if (!first)
                    friendsFile << ",";

                friendsFile << (*i)->getUserId();
                first = false;
            }
            friendsFile << "\n";
        }
        friendsFile.close();

        ofstream reqFile("requests.txt", ios::app);
        vector<string> sentRequests;
        for (int i = 0; i < Users.size(); i++)
        {
            User* from = Users[i];
            if (from->getUserId() < firstNewId)
                continue;
            int reqs = rand() % 3;
            int temp = 0;
            while (reqs > 0 && temp < 40)
            {
                temp++;
                User* to = Users[rand() % Users.size()];
                if (!to or to == from)
                    continue;
                if (isFriend(from, to))
                    continue;
                if (isPending(to, from))
                    continue;
                if (requestExists(sentRequests, from->getUserId(), to->getUserId()))
                    continue;

                to->getRequestsList().push_back(from);
                reqFile << from->getUserId() << "#" << to->getUserId() << "#pending\n";
                addRequest(sentRequests, from->getUserId(), to->getUserId());
                reqs--;
            }
        }
        reqFile.close();
    }
};