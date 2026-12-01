#include <iostream>
#include <string>
#include <iomanip>
#include <conio.h>
#include <ctime>
#include <limits>
using namespace std;

class Registration
{
private:
    string username;
    string password;

    int day, month, year;
    int age;

    // Function to check leap year
    bool isLeapYear(int y)
    {
        return (y % 400 == 0 || (y % 4 == 0 && y % 100 != 0));
    }

    // Function to validate date
    bool validDate(int d, int m, int y)
    {
        if (y < 1900 || m < 1 || m > 12 || d < 1)
            return false;

        int days[] = {31, 28, 31, 30, 31, 30,
                      31, 31, 30, 31, 30, 31};

        if (isLeapYear(y))
            days[1] = 29;

        return d <= days[m - 1];
    }

    // Function to calculate age
    void calculateAge()
    {
        time_t now = time(0);
        tm *current = localtime(&now);

        int currentDay = current->tm_mday;
        int currentMonth = current->tm_mon + 1;
        int currentYear = current->tm_year + 1900;

        age = currentYear - year;

        if (currentMonth < month ||
            (currentMonth == month && currentDay < day))
        {
            age--;
        }
    }

    // Function for hidden password
    void enterPassword()
    {
        char ch;

        password = "";

        cout << "\nEnter Password: ";

        while ((ch = _getch()) != 13)
        {
            if (ch == 8)
            {
                if (!password.empty())
                {
                    password.pop_back();
                    cout << "\b \b";
                }
            }
            else if (ch >= 32 && ch <= 126 &&
                     password.length() < 32)
            {
                password += ch;
                cout << "*";
            }
        }

        cout << endl;
    }

public:

    // Function to display registration heading
    void displayHeading()
    {
        cout << "\n";
        cout << "========================================\n";
        cout << "          PERIOD TRACKER APP            \n";
        cout << "             REGISTRATION               \n";
        cout << "========================================\n";
    }

    // Function to accept user details
    void getDetails()
    {
        displayHeading();

        cout << "\nEnter Username: ";
        getline(cin, username);

        enterPassword();

        // Password length validation
        while (password.length() < 8)
        {
            cout << "Password must contain at least 8 characters.\n";
            enterPassword();
        }

        cout << "\nEnter Date of Birth\n";

        while (true)
        {
            cout << "Day   : ";
            cin >> day;

            cout << "Month : ";
            cin >> month;

            cout << "Year  : ";
            cin >> year;

            if (cin.fail())
            {
                cout << "\nInvalid input! Enter numeric values.\n";

                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            if (!validDate(day, month, year))
            {
                cout << "\nInvalid Date of Birth! Try again.\n\n";
                continue;
            }

            break;
        }
    }

    // Function to validate age
    bool validateAge()
    {
        calculateAge();

        cout << "\nYour Calculated Age: " << age << endl;

        if (age >= 10 && age <= 55)
        {
            cout << "\nAge Verification: VALID AGE\n";
            return true;
        }
        else
        {
            cout << "\n========================================\n";
            cout << "              INVALID AGE               \n";
            cout << "     Registration Cannot Proceed!       \n";
            cout << "========================================\n";

            return false;
        }
    }

    // Function to display successful registration
    void displayDetails()
    {
        cout << "\n";
        cout << "========================================\n";
        cout << "       REGISTRATION SUCCESSFUL!         \n";
        cout << "========================================\n";

        cout << left << setw(20) << "Username"
             << ": " << username << endl;

        cout << left << setw(20) << "Password"
             << ": " << "********" << endl;

        cout << left << setw(20) << "Date of Birth"
             << ": " << day << "/" << month << "/" << year << endl;

        cout << left << setw(20) << "Age"
             << ": " << age << " years" << endl;

        cout << "========================================\n";

        cout << "\nWelcome to Period Tracker!\n";
    }
};

// Main function
int main()
{
    Registration user1;

    user1.getDetails();

    if (user1.validateAge())
    {
        user1.displayDetails();
    }

    return 0;
}
