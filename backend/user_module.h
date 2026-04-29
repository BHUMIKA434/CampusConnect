#ifndef USER_MODULE_H
#define USER_MODULE_H

#include <string>
#include <vector>

using namespace std;

struct User {
    int userId;
    string name;
    string role;      // guest or mentor
    string college;
    string city;
    string state;
    vector<string> skills;
    vector<string> hobbies;
};

User inputGuestUser();
User inputMentorRegistration();

void showUserProfile(const User& user);
void showAllMentors(const vector<User>& users);

vector<User> loadUsers(const string& filename);
bool appendUserToFile(const User& user, const string& filename);
int getNextUserId(const vector<User>& users);

#endif