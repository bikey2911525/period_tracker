#include<iostream>
#include<conio.h>
#include <string>
using namespace std;

void make_password_hiddenly() {
    string password;
    char ch;

    cout << "Enter Password: ";

    while ((ch = _getch()) != 13) {
        password += ch;
        cout << "*";
    }

    cout << "\nPassword entered successfully!";

}

int main()
{
    make_password_hiddenly(); 

    return 0; 
}