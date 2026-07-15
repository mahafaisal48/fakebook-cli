#pragma once
#include <string>
#include <ctime>

using namespace std;

class Post
{
private:
    size_t postId;
    size_t userID;
    string content;
    string timestamp;
    bool isVisible;

public:
    Post(size_t t_postID, size_t t_userID, const string& t_content, const string& t_stamp, bool t_visible) : postId(t_postID), userID(t_userID), content(t_content), timestamp(t_stamp), isVisible(t_visible)
    {
    }

    size_t getPostId() const
    {
        return postId;
    }

    size_t getUserId() const
    {
        return userID;
    }

    const string& getContent() const
    {
        return content;
    }

    void setContent(const string& newText)
    {
        content = newText;
    }

    const string& getTimestamp() const
    {
        return timestamp;
    }

    bool getIsVisible() const
    {
        return isVisible;
    }

    void setVisibility(bool t_obj)
    {
        isVisible = t_obj;
    }

    friend ostream& operator<<(ostream& out, const Post& other)
    {
        out << other.timestamp << "\n" << other.content << "\n";
        return out;
    }
};