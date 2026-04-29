#include "crow/app.h"
#include "crow/middlewares/cors.h"
#include <vector>
#include <string>
#include <iostream>
#include <algorithm>

#include "search_module.h"
#include "database_module.h"
#include "graph_module.h"

using namespace std;

string normalizeText(string s) {
    transform(s.begin(), s.end(), s.begin(), ::tolower);

    while (!s.empty() && s.front() == ' ') s.erase(0, 1);
    while (!s.empty() && s.back() == ' ') s.pop_back();

    return s;
}

void splitCSVToVector(const char* input, vector<string>& output) {
    if (!input) return;

    string text = input;
    string temp = "";

    for (char c : text) {
        if (c == ',') {
            temp = normalizeText(temp);
            if (!temp.empty()) output.push_back(temp);
            temp = "";
        } else {
            temp += c;
        }
    }

    temp = normalizeText(temp);
    if (!temp.empty()) output.push_back(temp);
}

int main() {
    crow::App<crow::CORSHandler> app;

    auto& cors = app.get_middleware<crow::CORSHandler>();
   cors.global()
    .origin("*")
    .methods("GET"_method, "POST"_method)
    .headers("Content-Type");
    CROW_ROUTE(app, "/")([]() {
        return "CampusConnect Server Running!";
    });

    CROW_ROUTE(app, "/mentors")([]() {
        vector<User> users = loadUsersFromDatabase();

        crow::json::wvalue result;
        int index = 0;

        for (const auto& user : users) {
            result[index]["id"] = user.userId;
            result[index]["name"] = user.name;
            result[index]["role"] = user.role;
            result[index]["college"] = user.college;
            result[index]["city"] = user.city;
            result[index]["state"] = user.state;
            index++;
        }

        return result;
    });
    CROW_ROUTE(app, "/register").methods("POST"_method)
([](const crow::request& req) {
    auto data = crow::json::load(req.body);

    if (!data) {
        return crow::response(400, "Invalid JSON");
    }

    User u;

    u.name = string(data["name"].s());
    u.college = normalizeText(string(data["college"].s()));
    u.city = normalizeText(string(data["city"].s()));
    u.state = normalizeText(string(data["state"].s()));
    u.role = "mentor";

    // skills
    string skillsStr = string(data["skills"].s());
    string temp = "";

    for (char c : skillsStr) {
        if (c == ',') {
            temp = normalizeText(temp);
            if (!temp.empty()) u.skills.push_back(temp);
            temp = "";
        } else {
            temp += c;
        }
    }
    temp = normalizeText(temp);
    if (!temp.empty()) u.skills.push_back(temp);

    // hobbies
    string hobbiesStr = string(data["hobbies"].s());
    temp = "";

    for (char c : hobbiesStr) {
        if (c == ',') {
            temp = normalizeText(temp);
            if (!temp.empty()) u.hobbies.push_back(temp);
            temp = "";
        } else {
            temp += c;
        }
    }
    temp = normalizeText(temp);
    if (!temp.empty()) u.hobbies.push_back(temp);

    saveUserToDatabase(u);

    return crow::response("Mentor registered successfully!");
});

    CROW_ROUTE(app, "/recommend")([](const crow::request& req) {
        User guest;

        const char* college = req.url_params.get("college");
        const char* city = req.url_params.get("city");
        const char* state = req.url_params.get("state");
        const char* skillsParam = req.url_params.get("skills");
        const char* hobbiesParam = req.url_params.get("hobbies");

        guest.college = college ? normalizeText(college) : "";
        guest.city = city ? normalizeText(city) : "";
        guest.state = state ? normalizeText(state) : "";

        splitCSVToVector(skillsParam, guest.skills);
        splitCSVToVector(hobbiesParam, guest.hobbies);

        vector<User> users = loadUsersFromDatabase();

        vector<User> mentors;
        for (auto user : users) {
            if (normalizeText(user.role) == "mentor") {
                user.college = normalizeText(user.college);
                user.city = normalizeText(user.city);
                user.state = normalizeText(user.state);

                for (auto& skill : user.skills) skill = normalizeText(skill);
                for (auto& hobby : user.hobbies) hobby = normalizeText(hobby);

                mentors.push_back(user);
            }
        }

        Graph g;
        g.buildStudentMentorGraph(guest, mentors);

        vector<int> dist = g.dijkstra(0);

        vector<pair<int, User>> ranked;
        for (int i = 0; i < mentors.size(); i++) {
            ranked.push_back({dist[i + 1], mentors[i]});
        }

        sort(ranked.begin(), ranked.end(), [](const auto& a, const auto& b) {
            return a.first < b.first;
        });

        crow::json::wvalue result;
        int index = 0;

        for (int i = 0; i < ranked.size() && i < 5; i++) {
            int distance = ranked[i].first;
            User mentor = ranked[i].second;

            int score = 100 - distance;

            string strength;
            if (distance <= 15) {
                strength = "Strong";
            } else if (distance <= 18) {
                strength = "Medium";
            } else {
                strength = "Weak";
            }

            string reason = "";
            vector<string> matchedSkills;

            for (const auto& gSkill : guest.skills) {
                for (const auto& mSkill : mentor.skills) {
                    string gText = toLowerText(gSkill);
                    string mText = toLowerText(mSkill);

                    if (mText.find(gText) != string::npos || gText.find(mText) != string::npos) {
                        matchedSkills.push_back(gSkill);
                    }
                }
            }

            if (!matchedSkills.empty()) {
                reason += "Matching skills: ";

                for (int j = 0; j < matchedSkills.size(); j++) {
                    reason += matchedSkills[j];
                    if (j != matchedSkills.size() - 1) reason += ", ";
                }

                reason += ". ";
            }

            if (guest.city == mentor.city) reason += "Same city. ";
            if (guest.state == mentor.state) reason += "Same state. ";
            if (guest.college == mentor.college) reason += "Same college. ";

            if (reason.empty()) {
                reason = "Based on overall compatibility.";
            }

            result[index]["name"] = mentor.name;
            result[index]["college"] = mentor.college;
            result[index]["city"] = mentor.city;
            result[index]["state"] = mentor.state;
            result[index]["score"] = score;
            result[index]["connectionStrength"] = strength;
            result[index]["reason"] = reason;

            index++;
        }

        return result;
    });

    app.port(18080).multithreaded().run();

    return 0;
}