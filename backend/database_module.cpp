#include "database_module.h"
#include "sqlite3.h"
#include <iostream>
#include <sstream>

using namespace std;

string vectorToString(const vector<string>& vec) {
    string result = "";

    for (int i = 0; i < vec.size(); i++) {
        result += vec[i];
        if (i != vec.size() - 1) {
            result += ",";
        }
    }

    return result;
}

void saveUserToDatabase(const User& user) {
    sqlite3* db;

    if (sqlite3_open("campusconnect.db", &db)) {
        cout << "Error opening database\n";
        return;
    }

    string skillsStr = vectorToString(user.skills);
    string hobbiesStr = vectorToString(user.hobbies);

    string sql = "INSERT INTO users (username, role, college, city, state, skills, hobbies) VALUES ('" +
                 user.name + "','" +
                 user.role + "','" +
                 user.college + "','" +
                 user.city + "','" +
                 user.state + "','" +
                 skillsStr + "','" +
                 hobbiesStr + "');";

    char* errMsg = 0;

    if (sqlite3_exec(db, sql.c_str(), 0, 0, &errMsg) != SQLITE_OK) {
        cout << "SQL Error: " << errMsg << endl;
        sqlite3_free(errMsg);
    }

    sqlite3_close(db);
}

vector<User> loadUsersFromDatabase() {
    vector<User> users;
    sqlite3* db;

    if (sqlite3_open("campusconnect.db", &db)) {
        cout << "Error opening database\n";
        return users;
    }

    string sql = "SELECT id, username, role, college, city, state, skills, hobbies FROM users;";
    sqlite3_stmt* stmt;

    if (sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, NULL) != SQLITE_OK) {
        cout << "Failed to load users from database\n";
        sqlite3_close(db);
        return users;
    }

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        User user;

        user.userId = sqlite3_column_int(stmt, 0);
        user.name = (const char*)sqlite3_column_text(stmt, 1);
        user.role = (const char*)sqlite3_column_text(stmt, 2);
        user.college = (const char*)sqlite3_column_text(stmt, 3);
        user.city = (const char*)sqlite3_column_text(stmt, 4);
        user.state = (const char*)sqlite3_column_text(stmt, 5);

        string skillsText = (const char*)sqlite3_column_text(stmt, 6);
        string hobbiesText = (const char*)sqlite3_column_text(stmt, 7);

        user.skills.push_back(skillsText);
        user.hobbies.push_back(hobbiesText);

        users.push_back(user);
    }

    sqlite3_finalize(stmt);
    sqlite3_close(db);

    return users;
}