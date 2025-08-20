#ifndef USERS_H
#define USERS_H
#include <bits/stdc++.h>
using namespace std;


class Users
{
    public:
        int id;
        string username;
        string password;
        Users();
        virtual ~Users();

        void setter();
        void getter();

    protected:
    private:
};

#endif // USERS_H
