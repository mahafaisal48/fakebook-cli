#pragma once
#include<string>
#include<vector>
#include<ctime>
#include<fstream>
#include<algorithm>
#include "DoublyList.h"
#include "post.h"
#include"date.h"
#include"address.h"
using namespace std;

string toLowerCase(const string& s)
{
    string result = s;
    for (auto& c : result)
        c = tolower(c);
    return result;
}

string capitalizeFirstLetters(const string& temp)
{
    string res = temp;
    bool next_char = true;

    for (size_t i = 0; i < res.size(); ++i)
    {
        char& c = res[i];

        if (c == ' ')
        {
            next_char = true;
        }
        else
        {
            if (next_char && ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')))
            {
                c = toupper(c);
                next_char = false;
            }
            else
            {
                c = tolower(c);
            }
        }
    }
    return res;
}

int parent_ind(int index)
{
    if (index == 0)
        return -1;
    return((index - 1) / 2);
}
int childL_ind(int index)
{
    return (index * 2) + 1;
}
int childR_ind(int index)
{
    return(index * 2) + 2;
}

template<typename T>
void heapify_up(vector<T>& data, int index)
{

    if (index == 0)
        return;
    int p_idx = 0;
    p_idx = parent_ind(index);
    if (data[index]->getTimestamp() > data[p_idx]->getTimestamp())
        swap(data[p_idx], data[index]);
    else
        return;
    heapify_up(data, p_idx);
}

template<typename T>
void heapify_down(vector<T>& data, int index)
{
    int largest = index;
    int left = childL_ind(index);
    int right = childR_ind(index);

    if (left < data.size() && data[left]->getTimestamp() > data[largest]->getTimestamp())
        largest = left;
    if (right < data.size() && data[right]->getTimestamp() > data[largest]->getTimestamp())
        largest = right;

    if (largest != index)
    {
        swap(data[index], data[largest]);
        heapify_down(data, largest);
    }
}

template<typename T>
vector<T> buildHeap(const vector<T>& arr)
{
    vector<T> data;
    for (int i = 0; i < arr.size(); i++)
    {
        data.push_back(arr[i]);
        heapify_up(data, data.size() - 1);
    }
    return data;
}

class User
{
private:
    size_t userId;
    string name;
    string email;
    string password;
    char gender;
    int age;
    bool isPublic;
    address Address;
    date birthdate;
    DoublyList<Post*> posts;
    DoublyList<User*> friends;
    DoublyList<User*> requests;

    string time_stamp()
    {
        time_t t_now = time(nullptr);
        char buffer[26];
        errno_t err = ctime_s(buffer, sizeof(buffer), &t_now);
        string s;
        if (err == 0)
            s = string(buffer);
        else
            s = "Time not determined";
        if (!s.empty() && s.back() == '\n')
            s.pop_back();
        return s;
    }


public:

    User() :email("N/A") {}
    User(size_t t_userId, const string& t_email, const string& t_password, char t_gender, int t_age, bool t_isPublic, const address& t_address, const date& t_birthday, string t_name)
        : userId(t_userId), email(t_email), password(t_password), gender(t_gender), age(t_age),
        isPublic(t_isPublic), Address(t_address), birthdate(t_birthday), name(t_name) {
    }

    size_t getUserId() const
    {
        return userId;
    }

    const string& getEmail() const
    {
        return email;
    }

    const string& getPassword() const
    {
        return password;
    }

    const char& getGender() const
    {
        return gender;
    }

    int getAge() const
    {
        return age;
    }

    date getBirthDate()const
    {
        return birthdate;
    }

    const address getAddress() const
    {
        return Address;
    }

    bool getIsPublic() const
    {
        return isPublic;
    }
    DoublyList<Post*>& getPosts()
    {
        return posts;
    }

    DoublyList<User*>& getFriendsList()
    {
        return friends;
    }
    DoublyList<User*>& getRequestsList()
    {
        return requests;
    }

    string get_name()
    {
        return name;
    }

    void edit_name(const string& other)
    {
        name = other;
    }

    void edit_addr(const address& other)
    {
        Address = other;
    }

    void edit_gender(char g)
    {
        gender = g;
    }

    void edit_age(int t_age)
    {
        age = t_age;
    }

    void edit_isPublic()
    {
        bool temp = isPublic;
        isPublic = !temp;
    }

    void edit_birthDate(const date& other)
    {
        birthdate = other;
    }

    void addPost(size_t postID, const string& content, bool isVisible)
    {
        string t = time_stamp();
        Post* obj = new Post(postID, userId, content, t, isVisible);
        posts.push_front(obj);
        ofstream write("posts.txt", ios::app);
        if (!write)
        {
            cout << "File doesn't exist!\n";
            return;
        }
        write << postID << "#" << userId << "#" << content << "#" << t << "#" << (isVisible ? "true" : "false") << "\n";
    }

    void deletePost(size_t PostID)
    {
        for (auto i = posts.begin(); i != posts.end(); i++)
        {
            Post* temp = *i;
            if (temp && temp->getPostId() == PostID)
            {
                posts.erase_at(i);
                delete temp;
                break;
            }
        }
    }

    void acceptFriend(size_t otherUserID)
    {
        for (auto i = requests.begin(); i != requests.end(); i++)
        {
            User* temp = *i;
            if (temp && temp->getUserId() == otherUserID)
            {
                friends.push_back(temp);
                requests.erase_at(i);
                break;
            }
        }
    }

    void removeFriend(size_t otherUserID)
    {
        for (auto i = friends.begin(); i != friends.end(); i++)
        {
            User* temp = *i;
            if (temp && temp->getUserId() == otherUserID)
            {
                friends.erase_at(i);
                break;
            }
        }
    }

    void sendFriendRequest(User* other)
    {
        other->getRequestsList().push_back(this);
    }

    void removeFriendRequest(size_t other_userid)
    {
        for (auto i = requests.begin(); i != requests.end(); i++)
        {
            User* temp = *i;
            if (temp && temp->getUserId() == other_userid)
            {
                requests.erase_at(i);
                break;
            }
        }
    }

    void review_our_profile()
    {
        string t = toLowerCase(name);
        cout << "Name: " << capitalizeFirstLetters(t) << "\n";
        cout << "Email: " << email << "\n";
        if (gender == 'F')
            cout << "Gender: Female\n";
        else if (gender == 'M')
            cout << "Gender: Male\n";
        cout << "Lives In: ";
        string a1 = toLowerCase(Address.get_city());
        string a2 = toLowerCase(Address.get_country());
        string a3 = toLowerCase(Address.get_society());
        cout << capitalizeFirstLetters(a1) << " , " << capitalizeFirstLetters(a2) << " , " << capitalizeFirstLetters(a3) << "\n";
        cout << "BirthDate: " << birthdate << "\n";
        cout << "Friends:\n";
        int count = 1;
        for (auto i = friends.begin(); i != friends.end(); i++)
        {
            User* temp = *i;
            if (temp)
            {
                string n = toLowerCase(temp->get_name());
                cout << count << ": " << capitalizeFirstLetters(n) << "\n";
                count++;
            }
        }
        cout << "Pending Friend Requests:\n";
        int c2 = 1;
        for (auto i = requests.begin(); i != requests.end(); i++)
        {
            User* temp = *i;

            if (temp)
            {
                string n = toLowerCase(temp->get_name());
                cout << count << ": " << capitalizeFirstLetters(n) << "\n";
                count++;
            }
        }
        cout << "Posts:\n";
        for (auto i = posts.begin(); i != posts.end(); i++)
        {
            Post* temp = *i;
            if (temp)
                cout << *temp << "\n";
        }
    }

    void view_other_prof(User* obj)
    {
        bool canView = false;
        for (auto i = friends.begin(); i != friends.end(); i++)
        {
            User* temp = *i;
            if (temp && temp->getUserId() == obj->getUserId())
            {
                canView = true;
                break;
            }
        }
        if (!canView && !obj->getIsPublic())
        {
            string n = toLowerCase(obj->get_name());
            cout << "Name: " << capitalizeFirstLetters(n) << "\n";
            if (obj->getGender() == 'F')
                cout << "Gender: Female\n";
            else if (obj->getGender() == 'M')
                cout << "Gender: Male\n";
            cout << "BirthDate: " << obj->getBirthDate() << "\n\n\n";
            cout << "\t\tProfile is Locked\n";
        }
        else if (canView)
        {
            string n = toLowerCase(obj->get_name());
            cout << "Name: " << capitalizeFirstLetters(n) << "\n";
            if (obj->getGender() == 'F')
                cout << "Gender: Female\n";
            else if (obj->getGender() == 'M')
                cout << "Gender: Male\n";
            cout << "BirthDate: " << obj->getBirthDate() << "\n";
            cout << "Lives In: ";
            string a1 = toLowerCase(obj->getAddress().get_city());
            string a2 = toLowerCase(obj->getAddress().get_country());
            string a3 = toLowerCase(obj->getAddress().get_society());
            cout << capitalizeFirstLetters(a1) << " , " << capitalizeFirstLetters(a2) << " , " << capitalizeFirstLetters(a3) << "\n";
            cout << "Friends:\n";
            int count = 1;
            for (auto i = obj->getFriendsList().begin(); i != obj->getFriendsList().end(); i++)
            {
                User* temp = *i;
                if (temp)
                {
                    string n = toLowerCase(temp->get_name());
                    cout << count << ": " << capitalizeFirstLetters(n) << "\n";
                    count++;
                }
            }
            cout << "Posts:\n";
            int c2 = 1;
            for (auto i = obj->getPosts().begin(); i != obj->getPosts().end(); i++)
            {
                Post* temp = *i;
                if (temp)
                    cout << c2 << ": " << *temp << "\n";
                c2++;
            }
        }
        else
        {
            string n = toLowerCase(obj->get_name());
            cout << "Name: " << capitalizeFirstLetters(n) << "\n";
            if (obj->getGender() == 'F')
                cout << "Gender: Female\n";
            else if (obj->getGender() == 'M')
                cout << "Gender: Male\n";
            cout << "BirthDate: " << obj->getBirthDate() << "\n";
            cout << "Lives In: ";
            string a1 = toLowerCase(obj->getAddress().get_city());
            string a2 = toLowerCase(obj->getAddress().get_country());
            string a3 = toLowerCase(obj->getAddress().get_society());
            cout << capitalizeFirstLetters(a1) << " , " << capitalizeFirstLetters(a2) << " , " << capitalizeFirstLetters(a3) << "\n";
            cout << "Friends:\n";
            int count = 1;
            for (auto i = obj->getFriendsList().begin(); i != obj->getFriendsList().end(); i++)
            {
                User* temp = *i;
                if (temp)
                {
                    string n = toLowerCase(temp->get_name());
                    cout << count << capitalizeFirstLetters(n) << "\n";
                    count++;
                }
            }
            cout << "Posts:\n";
            int c2 = 1;
            for (auto i = obj->getPosts().begin(); i != obj->getPosts().end(); i++)
            {
                Post* temp = *i;
                if (temp && temp->getIsVisible())
                {
                    cout << c2 << ": " << *temp << "\n";
                    c2++;
                }
            }
        }
    }

    void generateHomeFeed()
    {
        cout << "\t\t\tHome Feed\n";

        vector<Post*> allPosts;
        vector<size_t> seenUsers;

        for (auto i = friends.begin(); i != friends.end(); i++)
        {
            User* fr_user = *i;
            seenUsers.push_back(fr_user->getUserId());

            for (auto p = fr_user->getPosts().begin(); p != fr_user->getPosts().end(); p++)
            {
                Post* post = *p;
                if (post && post->getIsVisible())
                    allPosts.push_back(post);
            }
        }

        for (auto i = friends.begin(); i != friends.end(); i++)
        {
            User* fr_user = *i;

            for (auto j = fr_user->getFriendsList().begin(); j != fr_user->getFriendsList().end(); j++)
            {
                User* f2 = *j;

                if (f2 == this)
                    continue;

                bool alreadySeen = false;
                for (size_t k = 0; k < seenUsers.size(); k++)
                {
                    if (seenUsers[k] == f2->getUserId())
                    {
                        alreadySeen = true;
                        break;
                    }
                }

                if (!alreadySeen && f2->getIsPublic())
                {
                    seenUsers.push_back(f2->getUserId());

                    for (auto p = f2->getPosts().begin(); p != f2->getPosts().end(); p++)
                    {
                        Post* post = *p;
                        if (post && post->getIsVisible())
                            allPosts.push_back(post);
                    }
                }
            }
        }

        vector<Post*> heap = buildHeap(allPosts);

        int count = 1;
        while (!heap.empty())
        {
            Post* top = heap[0];

            User* by_user = nullptr;
            for (auto f = friends.begin(); f != friends.end(); f++)
            {
                if ((*f)->getUserId() == top->getUserId())
                {
                    by_user = *f;
                    break;
                }
            }

            if (!by_user)
            {
                for (auto i = friends.begin(); i != friends.end(); i++)
                {
                    User* fr = *i;
                    for (auto j = fr->getFriendsList().begin(); j != fr->getFriendsList().end(); j++)
                    {
                        if ((*j)->getUserId() == top->getUserId())
                        {
                            by_user = *j;
                            break;
                        }
                    }
                    if (by_user) break;
                }
            }

            string name_show;
            if (by_user != nullptr)
                name_show = capitalizeFirstLetters(toLowerCase(by_user->get_name()));
            else
                name_show = "Unknown User";

            cout << "\nPost " << count << " by: " << name_show << "\n";
            cout << *top << "\n";

            swap(heap[0], heap.back());
            heap.pop_back();
            if (!heap.empty())
                heapify_down(heap, 0);
            count++;
        }
    }

    User& operator=(const User& other)
    {
        if (this == &other)
            return *this;

        userId = other.userId;
        name = other.name;
        email = other.email;
        password = other.password;
        gender = other.gender;
        age = other.age;
        isPublic = other.isPublic;
        Address = other.Address;
        birthdate = other.birthdate;

        posts = other.posts;
        friends = other.friends;
        requests = other.requests;
        return *this;
    }
};