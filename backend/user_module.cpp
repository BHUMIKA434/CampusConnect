#include "user_module.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <cctype>

using namespace std;

static string joinList(const vector<string>& items) {
    string result;
    for (int i = 0; i < (int)items.size(); i++) {
        result += items[i];
        if (i != (int)items.size() - 1) {
            result += ",";
        }
    }
    return result;
}

static vector<string> splitList(const string& text) {
    vector<string> items;
    stringstream ss(text);
    string item;

    while (getline(ss, item, ',')) {
        if (!item.empty()) {
            items.push_back(item);
        }
    }

    return items;
}

static vector<string> inputList(const string& fieldName) {
    vector<string> items;
    string line;

    cout << "Enter " << fieldName << " (comma separated, optional): ";
    getline(cin, line);

    stringstream ss(line);
    string item;

    while (getline(ss, item, ',')) {
        int start = 0;
        while (start < (int)item.size() && isspace((unsigned char)item[start])) {
            start++;
        }

        int end = (int)item.size() - 1;
        while (end >= start && isspace((unsigned char)item[end])) {
            end--;
        }

        if (start <= end) {
            items.push_back(item.substr(start, end - start + 1));
        }
    }

    return items;
}

User inputGuestUser() {
    User user;
    user.userId = -1;
    user.role = "guest";

    cout << "\n===== Guest Mode =====\n";

    cout << "Enter your name (optional): ";
    getline(cin, user.name);

    cout << "Enter college (optional): ";
    getline(cin, user.college);

    cout << "Enter city (optional): ";
    getline(cin, user.city);

    cout << "Enter state (optional): ";
    getline(cin, user.state);

    user.skills = inputList("skills");
    user.hobbies = inputList("hobbies");

    return user;
}

User inputMentorRegistration() {
    User user;
    user.userId = -1;
    user.role = "mentor";

    cout << "\n===== Mentor Registration =====\n";

    cout << "Enter mentor name: ";
    getline(cin, user.name);
    if (user.name.empty()) {
        user.name = "Unknown Mentor";
    }

    cout << "Enter college (optional): ";
    getline(cin, user.college);

    cout << "Enter city (optional): ";
    getline(cin, user.city);

    cout << "Enter state (optional): ";
    getline(cin, user.state);

    user.skills = inputList("skills");
    user.hobbies = inputList("hobbies");

    return user;
}

void showUserProfile(const User& user) {
    cout << "ID: " << user.userId << "\n";
    cout << "Name: " << user.name << "\n";
    cout << "Role: " << user.role << "\n";
    cout << "College: " << user.college << "\n";
    cout << "City: " << user.city << "\n";
    cout << "State: " << user.state << "\n";

    cout << "Skills: ";
    if (user.skills.empty()) {
        cout << "None";
    } else {
        for (int i = 0; i < (int)user.skills.size(); i++) {
            cout << user.skills[i];
            if (i != (int)user.skills.size() - 1) {
                cout << ", ";
            }
        }
    }
    cout << "\n";

    cout << "Hobbies: ";
    if (user.hobbies.empty()) {
        cout << "None";
    } else {
        for (int i = 0; i < (int)user.hobbies.size(); i++) {
            cout << user.hobbies[i];
            if (i != (int)user.hobbies.size() - 1) {
                cout << ", ";
            }
        }
    }
    cout << "\n";
}

void showAllMentors(const vector<User>& users) {
    bool found = false;

    cout << "\n===== All Mentors =====\n";
    for (const auto& user : users) {
        if (user.role == "mentor") {
            showUserProfile(user);
            cout << "--------------------------\n";
            found = true;
        }
    }

    if (!found) {
        cout << "No mentors found.\n";
    }
}

vector<User> loadUsers(const string& filename) {
    vector<User> users;
    ifstream file(filename);

    if (!file.is_open()) {
        return users;
    }

    string line;
    while (getline(file, line)) {
        if (line.empty()) {
            continue;
        }

        stringstream ss(line);
        User user;
        string idText, skillsText, hobbiesText;

        getline(ss, idText, '|');
        getline(ss, user.name, '|');
        getline(ss, user.role, '|');
        getline(ss, user.college, '|');
        getline(ss, user.city, '|');
        getline(ss, user.state, '|');
        getline(ss, skillsText, '|');
        getline(ss, hobbiesText);

        if (idText.empty()) {
            continue;
        }

        try {
            user.userId = stoi(idText);
        } catch (...) {
            continue;
        }

        user.skills = splitList(skillsText);
        user.hobbies = splitList(hobbiesText);

        users.push_back(user);
    }

    return users;
}

bool appendUserToFile(const User& user, const string& filename) {
    ofstream file(filename, ios::app);

    if (!file.is_open()) {
        return false;
    }

    file << user.userId << "|"
         << user.name << "|"
         << user.role << "|"
         << user.college << "|"
         << user.city << "|"
         << user.state << "|"
         << joinList(user.skills) << "|"
         << joinList(user.hobbies) << "\n";

    return true;
}

int getNextUserId(const vector<User>& users) {
    int maxId = 0;
    for (const auto& user : users) {
        if (user.userId > maxId) {
            maxId = user.userId;
        }
    }
    return maxId + 1;
}