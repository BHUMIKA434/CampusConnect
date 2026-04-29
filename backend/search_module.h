#ifndef SEARCH_MODULE_H
#define SEARCH_MODULE_H

#include "user_module.h"
#include <string>

using namespace std;

string toLowerText(const string& text);
bool rabinKarpSearch(const string& text, const string& pattern);
int countCommonSkillsRK(const User& guest, const User& mentor);
int countCommonHobbies(const User& guest, const User& mentor);

#endif