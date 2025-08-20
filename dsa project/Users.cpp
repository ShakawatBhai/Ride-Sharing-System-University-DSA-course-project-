#include "Users.h"
#include <bits/stdc++.h>
using namespace std;



Users::Users()
{
    //ctor
}

Users::~Users()
{
    //dtor
}

void Users::setter(){
    fstream fout;
    fout.open("USER.txt", ios::app); cout<<"aminai";
    cin>>id>>username>>password;
    fout<<id<<" "<<username<<" "<<password<<endl;
    fout.close();
}

