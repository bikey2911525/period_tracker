//1)MAXIMUM 3 ATTEMPTS IS GIVEN FOR USER TO ENTER THE LOGIN DETAILS CORRECTLY
//2)USERNAME, PASSWORD LIKE CRITERIAS CAN'T BE FILLED EMPTY DURING LOGIN PROCESS 
//3)AND WHILE REGISTERING DETAILS FOR A USER THE WHOLE DETAILS OF A FILE SHOULD BE WRITTEN AT
//ONCE AT LAST ONLY IF REGISTRATION PROCESS BECOMES SUCCESSFUL
#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <vector>
#include <ctime>
#include <cctype>
#include <iomanip>
#include <limits>
#include <cstdlib>
#include <conio.h>

using namespace std;

const int KEY = 7;

// --------------------------------------------------
// REMOVE EXTRA SPACES
// --------------------------------------------------
string trim(string str)
{
    size_t start = str.find_first_not_of(" \t");

    if (start == string::npos)
        return "";

    size_t end = str.find_last_not_of(" \t");

    return str.substr(start, end - start + 1);
}

// --------------------------------------------------
// CONVERT STRING TO LOWERCASE
// --------------------------------------------------
string toLowerCase(string str)
{
    for (int i = 0; i < str.length(); i++)
        str[i] = tolower((unsigned char)str[i]);

    return str;
}

// --------------------------------------------------
// SPLIT RECORD USING |
// --------------------------------------------------
vector<string> splitRecord(string data)
{
    vector<string> fields;
    string field;
    stringstream ss(data);

    while (getline(ss, field, '|'))
        fields.push_back(field);

    return fields;
}

// --------------------------------------------------
// ENCRYPT DATA
// C = (P + K) % 256
// --------------------------------------------------
string encryptData(string data)
{
    string result = "";

    for (int i = 0; i < data.length(); i++)
    {
        unsigned char ch = data[i];
        result += (char)((ch + KEY) % 256);
    }

    return result;
}

// --------------------------------------------------
// DECRYPT DATA
// P = (C - K + 256) % 256
// --------------------------------------------------
string decryptData(string data)
{
    string result = "";

    for (int i = 0; i < data.length(); i++)
    {
        unsigned char ch = data[i];
        result += (char)((ch - KEY + 256) % 256);
    }

    return result;
}

// --------------------------------------------------
// CONVERT ENCRYPTED DATA INTO HEXADECIMAL
// --------------------------------------------------
string toHex(string data)
{
    stringstream ss;

    for (int i = 0; i < data.length(); i++)
    {
        ss << hex << setw(2) << setfill('0')
           << (int)(unsigned char)data[i];
    }

    return ss.str();
}

// --------------------------------------------------
// CONVERT HEXADECIMAL BACK INTO DATA
// --------------------------------------------------
string fromHex(string hexData)
{
    string result = "";

    if (hexData.length() % 2 != 0)
        return "";

    for (int i = 0; i < hexData.length(); i += 2)
    {
        string byteString = hexData.substr(i, 2);

        for (int j = 0; j < 2; j++)
        {
            if (!isxdigit((unsigned char)byteString[j]))
                return "";
        }

        int value;
        stringstream ss;

        ss << hex << byteString;
        ss >> value;

        result += (char)value;
    }

    return result;
}

// --------------------------------------------------
// READ ALL USER RECORDS
// --------------------------------------------------
vector<string> getUserRecords()
{
    vector<string> records;
    string line;

    ifstream file("users.txt");

    while (getline(file, line))
    {
        string encrypted = fromHex(line);

        if (encrypted.empty())
            continue;

        records.push_back(decryptData(encrypted));
    }

    file.close();

    return records;
}

// --------------------------------------------------
// VALIDATE FULL NAME
// --------------------------------------------------
bool validName(string name)
{
    int letters = 0;

    for (int i = 0; i < name.length(); i++)
    {
        if (isalpha((unsigned char)name[i]))
            letters++;
        else if (name[i] != ' ')
            return false;
    }

    return letters >= 3;
}

// --------------------------------------------------
// VALIDATE USERNAME
// --------------------------------------------------
bool validUsername(string username)
{
    if (username.length() < 3)
        return false;

    for (int i = 0; i < username.length(); i++)
    {
        if (!isalnum((unsigned char)username[i]) &&
            username[i] != '_')
            return false;
    }

    return true;
}

// --------------------------------------------------
// CHECK DUPLICATE FULL NAME
// --------------------------------------------------
bool nameExists(string name)
{
    vector<string> records = getUserRecords();

    for (int i = 0; i < records.size(); i++)
    {
        vector<string> fields = splitRecord(records[i]);

        if (fields.size() == 7 &&
            toLowerCase(fields[1]) == toLowerCase(name))
            return true;
    }

    return false;
}

// --------------------------------------------------
// CHECK DUPLICATE USERNAME
// --------------------------------------------------
bool usernameExists(string username)
{
    vector<string> records = getUserRecords();

    for (int i = 0; i < records.size(); i++)
    {
        vector<string> fields = splitRecord(records[i]);

        if (fields.size() == 7 &&
            toLowerCase(fields[2]) == toLowerCase(username))
            return true;
    }

    return false;
}

// --------------------------------------------------
// VALIDATE DATE OF BIRTH
// FORMAT: YYYY/MM/DD
// --------------------------------------------------
bool validDOB(string dob)
{
    if (dob.length() != 10 ||
        dob[4] != '/' || dob[7] != '/')
        return false;

    for (int i = 0; i < dob.length(); i++)
    {
        if (i != 4 && i != 7 &&
            !isdigit((unsigned char)dob[i]))
            return false;
    }

    int year = stoi(dob.substr(0, 4));
    int month = stoi(dob.substr(5, 2));
    int day = stoi(dob.substr(8, 2));

    if (year < 1900 || month < 1 || month > 12)
        return false;

    int daysInMonth[] =
    {
        31, 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };

    // Check leap year
    if ((year % 400 == 0) ||
        (year % 4 == 0 && year % 100 != 0))
        daysInMonth[1] = 29;

    if (day < 1 || day > daysInMonth[month - 1])
        return false;

    // Get current date
    time_t now = time(0);
    tm *today = localtime(&now);

    int currentYear = today->tm_year + 1900;
    int currentMonth = today->tm_mon + 1;
    int currentDay = today->tm_mday;

    // Reject future dates
    if (year > currentYear)
        return false;

    if (year == currentYear && month > currentMonth)
        return false;

    if (year == currentYear &&
        month == currentMonth &&
        day > currentDay)
        return false;

    return true;
}

// --------------------------------------------------
// VALIDATE EMAIL
// --------------------------------------------------
bool validEmail(string email)
{
    if (email.empty() ||
        email.find(' ') != string::npos ||
        email.find('|') != string::npos ||
        email.find("..") != string::npos)
        return false;

    size_t at = email.find('@');

    if (at == string::npos ||
        at == 0 ||
        at != email.rfind('@'))
        return false;

    size_t dot = email.find('.', at + 1);

    if (dot == string::npos ||
        dot == at + 1 ||
        dot == email.length() - 1)
        return false;

    return true;
}

// --------------------------------------------------
// GENERATE UNIQUE USER ID
// --------------------------------------------------
string generateUserID()
{
    vector<string> records = getUserRecords();

    int maxID = 1000;

    for (int i = 0; i < records.size(); i++)
    {
        vector<string> fields = splitRecord(records[i]);

        if (fields.size() == 7 &&
            fields[0].substr(0, 2) == "FC")
        {
            try
            {
                int id = stoi(fields[0].substr(2));

                if (id > maxID)
                    maxID = id;
            }
            catch (...)
            {
                // Ignore invalid ID
            }
        }
    }

    return "FC" + to_string(maxID + 1);
}

// --------------------------------------------------
// HIDDEN PASSWORD INPUT
// --------------------------------------------------
string getHiddenPassword()
{
    string password;
    char ch;

    while (true)
    {
        ch = _getch();

        // Press Enter
        if (ch == 13)
            break;

        // Backspace
        else if (ch == 8)
        {
            if (!password.empty())
            {
                password.pop_back();
                cout << "\b \b";
            }
        }

        // Ignore special keys
        else if (ch == 0 || ch == 224)
        {
            _getch();
        }

        // Accept normal characters
        else
        {
            password += ch;
            cout << "*";
        }
    }

    cout << endl;

    return password;
}

// --------------------------------------------------
// REGISTRATION
// --------------------------------------------------
void registerUser()
{
    string name, username, password, confirmPassword;
    string dob, email, maritalStatus;

    system("cls");

    cout << "\n";
    cout << "============================================================\n";
    cout << "|                    FLOWCARE REGISTRATION                 |\n";
    cout << "============================================================\n\n";

    // 1. FULL NAME
    while (true)
    {
        cout << "Enter Full Name: ";
        getline(cin, name);
        name = trim(name);

        if (name.empty())
            cout << "Name cannot be empty!\n";
        else if (!validName(name))
            cout << "Use letters only and at least 3 letters.\n";
        else if (nameExists(name))
            cout << "This name is already registered!\n";
        else
            break;
    }

    // 2. USERNAME
    while (true)
    {
        cout << "\nCreate Username: ";
        getline(cin, username);
        username = trim(username);

        if (username.empty())
            cout << "Username cannot be empty!\n";
        else if (!validUsername(username))
            cout << "Minimum 3 characters. Use letters, numbers or _.\n";
        else if (usernameExists(username))
            cout << "Username already exists! Try another.\n";
        else
            break;
    }

    // 3. PASSWORD
    while (true)
    {
        cout << "\nCreate Password: ";
        getline(cin, password);

        if (password.empty())
            cout << "Password cannot be empty!\n";
        else if (password.length() < 8)
            cout << "Password must contain at least 8 characters!\n";
        else if (password.find('|') != string::npos)
            cout << "The | character is not allowed!\n";
        else
            break;
    }

    // 4. CONFIRM PASSWORD
    while (true)
    {
        cout << "Confirm Password: ";
        getline(cin, confirmPassword);

        if (confirmPassword.empty())
            cout << "Please confirm your password!\n";
        else if (password != confirmPassword)
            cout << "Passwords do not match! Try again.\n";
        else
        {
            cout << "Password confirmed successfully!\n";
            break;
        }
    }

    // 5. DATE OF BIRTH
    while (true)
    {
        cout << "\nEnter DOB (YYYY/MM/DD): ";
        getline(cin, dob);

        if (dob.empty())
            cout << "Date of birth cannot be empty!\n";
        else if (!validDOB(dob))
            cout << "Invalid date! Enter a valid past date.\n";
        else
            break;
    }

    // 6. EMAIL
    while (true)
    {
        cout << "\nEnter Email Address: ";
        getline(cin, email);
        email = trim(email);

        if (email.empty())
            cout << "Email cannot be empty!\n";
        else if (!validEmail(email))
            cout << "Invalid email format! Try again.\n";
        else
            break;
    }

    // 7. MARITAL STATUS
    int statusChoice = 0;

    cout << "\nSelect Marital Status:\n";
    cout << "1. Single\n";
    cout << "2. Married\n";
    cout << "3. Divorced\n";
    cout << "4. Widowed\n";
    cout << "5. Prefer not to say\n";

    while (true)
    {
        cout << "\nEnter your choice: ";

        if (!(cin >> statusChoice))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Please enter a number from 1 to 5!\n";
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (statusChoice < 1 || statusChoice > 5)
            cout << "Invalid choice! Select from 1 to 5.\n";
        else
            break;
    }

    if (statusChoice == 1)
        maritalStatus = "Single";
    else if (statusChoice == 2)
        maritalStatus = "Married";
    else if (statusChoice == 3)
        maritalStatus = "Divorced";
    else if (statusChoice == 4)
        maritalStatus = "Widowed";
    else
        maritalStatus = "Prefer not to say";

    // 8. GENERATE USER ID
    string userID = generateUserID();

    // 9. COMBINE TEMPORARY DATA
    string userData = userID + "|" + name + "|" +
                      username + "|" + password + "|" +
                      dob + "|" + email + "|" +
                      maritalStatus;

    // 10. ENCRYPT AND SAVE AFTER COMPLETION
    string encryptedData = encryptData(userData);

    // Save only after every registration field has been collected
    // and validated. No partial registration data is written earlier.
    ofstream file("users.txt", ios::app);

    if (file.is_open())
    {
        file << toHex(encryptedData) << endl;
        bool writeSuccessful = file.good();
        file.close();

        if (writeSuccessful && !file.fail())
        {
            cout << "\n============================================================\n";
            cout << "|               REGISTRATION SUCCESSFUL!                  |\n";
            cout << "============================================================\n";

            cout << "\nYour User ID: " << userID << endl;
            cout << "Your Username: " << username << endl;
            cout << "\nYour account has been saved successfully!\n";
        }
        else
        {
            cout << "\nError! Unable to save complete user information.\n";
        }
    }
    else
    {
        cout << "\nError! Unable to open users.txt. User information was not saved.\n";
    }

    system("pause");
}

// --------------------------------------------------
// LOGIN
// --------------------------------------------------
void loginUser()
{
    string username, password;

    system("cls");

    cout << "\n";
    cout << "============================================================\n";
    cout << "|                       FLOWCARE LOGIN                     |\n";
    cout << "============================================================\n\n";

    int attempts = 0;
    const int MAX_ATTEMPTS = 3;
    bool loginSuccess = false;

    // Empty fields do not count as failed login attempts.
    while (attempts < MAX_ATTEMPTS && !loginSuccess)
    {
        // Ask again until a non-empty username is entered.
        do
        {
            cout << "Enter Username: ";
            getline(cin, username);
            username = trim(username);

            if (username.empty())
                cout << "Username cannot be empty! Please enter your username again.\n";

        } while (username.empty());

        // Ask again until a non-empty password is entered.
        do
        {
            cout << "Enter Password: ";
            password = getHiddenPassword();

            if (password.empty())
                cout << "Password cannot be empty! Please enter your password again.\n";

        } while (password.empty());

        // Read saved user records and check the credentials.
        vector<string> records = getUserRecords();

        for (int i = 0; i < records.size(); i++)
        {
            vector<string> fields = splitRecord(records[i]);

            if (fields.size() == 7)
            {
                bool usernameMatch =
                    toLowerCase(fields[2]) == toLowerCase(username);

                bool passwordMatch = fields[3] == password;

                if (usernameMatch && passwordMatch)
                {
                    loginSuccess = true;

                    cout << "\n============================================================\n";
                    cout << "|                    LOGIN SUCCESSFUL!                     |\n";
                    cout << "============================================================\n";

                    cout << "\nWelcome, " << fields[1] << "!\n";
                    cout << "User ID: " << fields[0] << endl;
                    break;
                }
            }
        }

        if (!loginSuccess)
        {
            attempts++;

            cout << "\nInvalid username or password!\n";

            if (attempts < MAX_ATTEMPTS)
            {
                cout << "You have " << MAX_ATTEMPTS - attempts
                     << " attempt(s) remaining.\n\n";
            }
            else
            {
                cout << "\nYou have already used all your attempts!\n";
                cout << "You are not allowed to try again.\n";
                cout << "Please return to the main menu.\n";
            }
        }
    }

    system("pause");
}

// --------------------------------------------------
// MAIN FUNCTION
// --------------------------------------------------
int main()
{
    int choice;

    do
    {
        system("cls");

        // Get current system date
        time_t now = time(0);
        tm *date = localtime(&now);

        // Display title
        cout << "\n";
        cout << "============================================================\n";
        cout << "|                                                          |\n";
        cout << "|                  FLOWCARE PERIOD TRACKER                 |\n";
        cout << "|                                                          |\n";
        cout << "============================================================\n";

        // Display date in YYYY/MM/DD format
        cout << "|                                                          |\n";
        cout << "|                 Date: "
             << date->tm_year + 1900 << "/"
             << setw(2) << setfill('0') << date->tm_mon + 1 << "/"
             << setw(2) << setfill('0') << date->tm_mday
             << "                          |\n";

        cout << "|                                                          |\n";
        cout << "============================================================\n";

        // Display main menu
        cout << "|                                                          |\n";
        cout << "|                    1. Login                              |\n";
        cout << "|                    2. Register                           |\n";
        cout << "|                    3. Exit                               |\n";
        cout << "|                                                          |\n";
        cout << "============================================================\n";

        // Get user choice
        cout << "\nEnter your choice: ";

        if (!(cin >> choice))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "\nInvalid input! Enter a number.\n";
            system("pause");
            continue;
        }

        // Clear input buffer
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        // Menu operations
        if (choice == 1)
        {
            loginUser();
        }
        else if (choice == 2)
        {
            registerUser();
        }
        else if (choice == 3)
        {
            cout << "\nThank you for using FlowCare Period Tracker!\n";
        }
        else
        {
            cout << "\nInvalid choice! Please try again.\n";
            system("pause");
        }

    } while (choice != 3);

    return 0;
}
