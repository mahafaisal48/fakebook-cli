#pragma once
#include <iostream>
#include <string>
using namespace std;

class address
{
    string city, society, country;

public:
    address() :city(""), society(""), country("") {}

    address(string temp_city, string temp_soc, string temp_country) : city(temp_city), society(temp_soc), country(temp_country)
    {
    }

    friend ostream& operator<<(ostream& out, const address& obj)
    {
        out << obj.society << ", " << obj.city << ", " << obj.country;
        return out;
    }

    string get_city()const
    {
        return city;
    }

    string get_society()const
    {
        return society;
    }

    string get_country()const
    {
        return country;
    }
    void set_city(const string& s)
    { 
        city = s;
    }
    void set_society(const string& s) 
    {
        society = s; 
    }
    void set_country(const string& s)
    { 
        country = s;
    }
};