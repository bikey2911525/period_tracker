//AGE VALIDATION CODE
#include <iostream>
using namespace std;

void is_age_valid( int age ) 
{

    cout << "===== PERIOD TRACKER REGISTRATION =====" << endl;

    cout << "Enter your age: ";
    cin >> age;

    if (cin.fail()) {
        cout << "Invalid Age! Please enter a valid number." << endl;
    }
    else if (age >= 10 && age <= 55) {
        cout << "Valid Age!" << endl;
        cout << "Registration Successful!" << endl;
    }
    else {
        cout << "Invalid Age!" << endl;
        cout << "Registration Denied." << endl;
    }

}

int main()
{
    is_age_valid(5); 

    return 0; 
}