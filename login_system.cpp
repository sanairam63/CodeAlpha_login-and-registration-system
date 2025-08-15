#include <iostream>
#include <fstream>
#include <string>
#include <filesystem>

namespace fs = std::filesystem;

// Directory to store user files
const std::string USER_DIR = "users/";

// Simple password hash simulation 
std::string simpleHash(const std::string& password) {
    std::string hashed;
    for (char c : password) {
        hashed += static_cast<char>(c + 3);
    }
    return hashed;
}

// Check if a user already exists
bool userExists(const std::string& username) {
    return fs::exists(USER_DIR + username + ".txt");
}


void registerUser() {
    std::string username, password;
    std::cout << "Enter username: ";
    std::getline(std::cin, username);
    std::cout << "Enter password: ";
    std::getline(std::cin, password);

    // Validation
    if (username.empty() || password.empty()) {
        std::cout << " Username and password cannot be empty.\n";
        return;
    }
    if (username.find(' ') != std::string::npos) {
        std::cout << " Username cannot contain spaces.\n";
        return;
    }
    if (userExists(username)) {
        std::cout << " Username already exists. Please choose another.\n";
        return;
    }

    // Create users folder if not exists
    fs::create_directory(USER_DIR);


    std::ofstream fout(USER_DIR + username + ".txt");
    fout << simpleHash(password);
    fout.close();

    std::cout << " Registration successful!\n";
}

// Login
void loginUser() {
    std::string username, password, storedPassword;
    std::cout << "Enter username: ";
    std::getline(std::cin, username);
    std::cout << "Enter password: ";
    std::getline(std::cin, password);

    if (!userExists(username)) {
        std::cout << " User does not exist.\n";
        return;
    }

    std::ifstream fin(USER_DIR + username + ".txt");
    std::getline(fin, storedPassword);
    fin.close();

    if (storedPassword == simpleHash(password)) {
        std::cout << " Login successful! Welcome, " << username << "!\n";
    } else {
        std::cout << " Incorrect password.\n";
    }
}

// Main menu
int main() {
    while (true) {
        std::cout << "\n--- MENU ---\n"
                  << "1. Register\n"
                  << "2. Login\n"
                  << "3. Exit\n"
                  << "Choose option: ";

        std::string choice;
        std::getline(std::cin, choice);

        if (choice == "1") {
            registerUser();
        } 
        else if (choice == "2") {
            loginUser();
        } 
        else if (choice == "3") {
            std::cout << " Exiting...\n";
            break;
        } 
        else {
            std::cout << " Invalid option.\n";
        }
    }
    return 0;
}
