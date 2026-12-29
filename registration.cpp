#include <iostream>
#include <fstream>
#include <string>
using namespace std;

// Turns the password into a number, so it is not saved as plain text
unsigned long hashPass(string pass) {
    unsigned long h = 5381;
    for (char c : pass)
        h = h * 33 + c;
    return h;
}

void registerUser() {
    string user, pass;
    cout << "Username: "; 
    cin >> user;
    cout << "Password: "; 
    cin >> pass;

    if (user.length() < 3 || pass.length() < 6) {
        cout << "Username needs 3+ and password 6+ characters\n";
        return;
    }
    if (ifstream(user + ".txt")) {          // file exists = name taken
        cout << "Username already exists\n";
        return;
    }
    ofstream file(user + ".txt");
    file << hashPass(pass);
    if (file) 
      cout << "Registered successfully\n";
    else 
      cout << "Could not save\n";
}

void loginUser() {
    string user, pass;
    unsigned long saved;
    cout << "Username: ";
    cin >> user;
    cout << "Password: ";
    cin >> pass;

    ifstream file(user + ".txt");
    if (file >> saved && saved == hashPass(pass))
        cout << "Login successful\n";
    else
        cout << "Wrong username or password\n";
}

int main() {
    int choice;
    while (cout << "\n1.Register 2.Login 3.Exit: " && cin >> choice && choice != 3) {
        if (choice == 1) 
            registerUser();
        else if (choice == 2) 
            loginUser();
        else 
            cout << "Invalid choice\n";
    }
}
