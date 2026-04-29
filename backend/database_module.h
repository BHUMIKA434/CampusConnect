#ifndef DATABASE_MODULE_H
#define DATABASE_MODULE_H

#include "user_module.h"
#include <vector>

void saveUserToDatabase(const User& user);
std::vector<User> loadUsersFromDatabase();

#endif