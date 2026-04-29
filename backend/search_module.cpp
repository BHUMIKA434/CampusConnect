#include "search_module.h"
#include <cctype>

using namespace std;

string toLowerText(const string& text) {
    string result = text;
    for (char& ch : result) {
        ch = (char)tolower((unsigned char)ch);
    }
    return result;
}

bool rabinKarpSearch(const string& textInput, const string& patternInput) {
    string text = toLowerText(textInput);
    string pattern = toLowerText(patternInput);

    int n = text.size();
    int m = pattern.size();

    if (m == 0 || m > n) {
        return false;
    }

    const int d = 256;
    const int q = 101;

    int h = 1;
    int p = 0;
    int t = 0;

    for (int i = 0; i < m - 1; i++) {
        h = (h * d) % q;
    }

    for (int i = 0; i < m; i++) {
        p = (d * p + pattern[i]) % q;
        t = (d * t + text[i]) % q;
    }

    for (int i = 0; i <= n - m; i++) {
        if (p == t) {
            bool match = true;
            for (int j = 0; j < m; j++) {
                if (text[i + j] != pattern[j]) {
                    match = false;
                    break;
                }
            }
            if (match) {
                return true;
            }
        }

        if (i < n - m) {
            t = (d * (t - text[i] * h) + text[i + m]) % q;
            if (t < 0) {
                t += q;
            }
        }
    }

    return false;
}

int countCommonSkillsRK(const User& guest, const User& mentor) {
    int count = 0;
    string mentorSkills = ",";

    for (const auto& skill : mentor.skills) {
        mentorSkills += toLowerText(skill) + ",";
    }

    for (const auto& skill : guest.skills) {
        string pattern = "," + toLowerText(skill) + ",";
        if (rabinKarpSearch(mentorSkills, pattern)) {
            count++;
        }
    }

    return count;
}

int countCommonHobbies(const User& guest, const User& mentor) {
    int count = 0;

    for (const auto& h1 : guest.hobbies) {
        for (const auto& h2 : mentor.hobbies) {
            if (toLowerText(h1) == toLowerText(h2)) {
                count++;
            }
        }
    }

    return count;
}