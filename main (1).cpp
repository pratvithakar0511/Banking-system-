/******************************************************************************

Welcome to GDB Online.
  GDB online is an online compiler and debugger tool for C, C++, Python, PHP, Ruby, 
  C#, OCaml, VB, Perl, Swift, Prolog, Javascript, Pascal, COBOL, HTML, CSS, JS
  Code, Compile, Run and Debug online from anywhere in world.

*******************************************************************************/
#include <iostream>
#include <fstream>
#include <string>

using namespace std;

// Registration Function
void registerUser()
{
    string username, password;

    cout << "\n----- Registration -----\n";

    cout << "Enter Username: ";
    cin >> username;

    cout << "Enter Password: ";
    cin >> password;

    // Basic Validation
    if(username.empty() || password.empty())
    {
        cout << "Username and Password cannot be empty!\n";
        return;
    }

    // Check if username already exists
    ifstream checkFile(username + ".txt");

    if(checkFile)
    {
        cout << "Username already exists. Try another username.\n";
        checkFile.close();
        return;
    }

    checkFile.close();

    // Create file and save password
    ofstream newUser(username + ".txt");

    newUser << password;

    newUser.close();

    cout << "Registration Successful!\n";
}

// Login Function
void loginUser()
{
    string username, password;
    string storedPassword;

    cout << "\n----- Login -----\n";

    cout << "Enter Username: ";
    cin >> username;

    cout << "Enter Password: ";
    cin >> password;

    ifstream userFile(username + ".txt");

    if(!userFile)
    {
        cout << "User not found. Please register first.\n";
        return;
    }

    userFile >> storedPassword;

    userFile.close();

    if(password == storedPassword)
    {
        cout << "Login Successful!\n";
        cout << "Welcome " << username << "!\n";
    }
    else
    {
        cout << "Incorrect Password!\n";
    }
}

int main()
{
    int choice;

    do
    {
        cout << "\n====================================\n";
        cout << " LOGIN AND REGISTRATION SYSTEM\n";
        cout << "====================================\n";
        cout << "1. Register\n";
        cout << "2. Login\n";
        cout << "3. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch(choice)
        {
            case 1:
                registerUser();
                break;

            case 2:
                loginUser();
                break;

            case 3:
                cout << "Exiting Program...\n";
                break;

            default:
                cout << "Invalid Choice! Please try again.\n";
        }

    } while(choice != 3);

    return 0;
}