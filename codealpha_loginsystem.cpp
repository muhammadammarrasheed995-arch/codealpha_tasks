#include <iostream>
#include <fstream>
#include <string>

using namespace std;

// Function Prototypes
void registerUser();
bool loginUser();
bool isUsernameTaken(string username);

int main() {
    int choice;

    while (true) {
        cout << "\n--- Welcome to the System ---" << endl;
        cout << "1. Register" << endl;
        cout << "2. Login" << endl;
        cout << "3. Exit" << endl;
        cout << "Select an option: ";
        cin >> choice;

        switch (choice) {
            case 1:
                registerUser();
                break;
            case 2:
                if (loginUser()) {
                    cout << "\n[SUCCESS] Welcome back! You are now logged in." << endl;
                } else {
                    cout << "\n[ERROR] Invalid username or password." << endl;
                }
                break;
            case 3:
                cout << "Exiting program. Goodbye!" << endl;
                return 0;
            default:
                cout << "Invalid choice. Try again." << endl;
        }
    }
}

// Check if username already exists in database.txt
bool isUsernameTaken(string username) {
    ifstream file("database.txt");
    string u, p;
    while (file >> u >> p) {
        if (u == username) return true;
    }
    return false;
}

// Handles user registration
void registerUser() {
    string username, password;

    cout << "\n--- Registration ---" << endl;
    cout << "Enter new username: ";
    cin >> username;

    if (isUsernameTaken(username)) {
        cout << "[ERROR] Username already exists! Try a different one." << endl;
        return;
    }

    cout << "Enter new password: ";
    cin >> password;

    // Open file in append mode
    ofstream file("database.txt", ios::app);
    if (file.is_open()) {
        file << username << " " << password << endl;
        file.close();
        cout << "[SUCCESS] Registration complete!" << endl;
    } else {
        cout << "[ERROR] Could not open database file." << endl;
    }
}

// Handles user login
bool loginUser() {
    string username, password, u, p;

    cout << "\n--- Login ---" << endl;
    cout << "Username: ";
    cin >> username;
    cout << "Password: ";
    cin >> password;

    ifstream file("database.txt");
    if (file.is_open()) {
        while (file >> u >> p) {
            if (u == username && p == password) {
                file.close();
                return true;
            }
        }
        file.close();
    }
    return false;
}