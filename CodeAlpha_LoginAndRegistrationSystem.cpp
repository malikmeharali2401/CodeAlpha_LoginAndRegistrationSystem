#include <iostream>
#include <fstream>
using namespace std;

class UserSystem {
private:
    string username;
    string password;

public:

    void registerUser() {
        string confirmPassword;
        string u, p;
        bool exists = false;

        cout << "Enter Username: ";
        cin >> username;

        cout << "Enter Password: ";
        cin >> password;

        cout << "Confirm Password: ";
        cin >> confirmPassword;

        if(password != confirmPassword) {
            cout << "Error: Passwords do not match!" << endl;
            return;
        }

        ifstream read("users.txt");

        while(read >> u >> p) {
            if(u == username && p == password) {
                exists = true;
                break;
            }
        }
        read.close();

        if(exists) {
            cout << "User with same username and password already exists!" << endl;
        }
        else {
            ofstream write("users.txt", ios::app);
            write << username << " " << password << endl;
            write.close();

            cout << "Registration Successful!" << endl;
        }
    }

    void loginUser() {
        string u, p;
        bool userExists = false;
        bool loginSuccess = false;

        cout << "Enter Username: ";
        cin >> username;

        ifstream read("users.txt");

        while(read >> u >> p) {
            if(u == username) {
                userExists = true;
                break;
            }
        }
        read.close();

        if(!userExists) {
            cout << "User not registered. Please register first." << endl;
            return;
        }

        cout << "Enter Password: ";
        cin >> password;

        ifstream read2("users.txt");

        while(read2 >> u >> p) {
            if(u == username && p == password) {
                loginSuccess = true;
                break;
            }
        }
        read2.close();

        if(loginSuccess) {
            cout << "Login Successful! Welcome " << username << endl;
        }
        else {
            cout << "Incorrect Password!" << endl;
        }
    }
};

int main() {

    UserSystem system;
    int choice;

    while(true) {

        cout << "===== MENU =====" << endl;
        cout << "1. Register" << endl;
        cout << "2. Login" << endl;
        cout << "3. Exit" << endl;
        cout << "Enter Choice: ";
        cin >> choice;

        if(choice == 1) {
            system.registerUser();
        }
        else if(choice == 2) {
            system.loginUser();
        }
        else if(choice == 3) {
            cout << "Program Ended." << endl;
            break;
        }
        else {
            cout << "Invalid Choice!" << endl;
        }
    }

    return 0;
}