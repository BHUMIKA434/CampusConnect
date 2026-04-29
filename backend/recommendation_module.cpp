#include "recommendation_module.h"
#include "search_module.h"
#include "graph_module.h"
#include <algorithm>
#include <climits>
#include <iostream>

using namespace std;

static int calculateRelevanceScore(const User& guest, const User& mentor,
                                   int& skillPoints, int& collegePoints,
                                   int& cityPoints, int& hobbyPoints, int& statePoints) {

    int commonSkills = countCommonSkillsRK(guest, mentor);
    int commonHobbies = countCommonHobbies(guest, mentor);

    
    skillPoints = commonSkills * 20;   // increased from 10 → 20
    if (skillPoints > 80) skillPoints = 80;

    collegePoints = 0;
    if (!guest.college.empty() && !mentor.college.empty() &&
        toLowerText(guest.college) == toLowerText(mentor.college)) {
        collegePoints = 30;
    }

    cityPoints = 0;
    if (!guest.city.empty() && !mentor.city.empty() &&
        toLowerText(guest.city) == toLowerText(mentor.city)) {
        cityPoints = 15;
    }

    
    statePoints = 0;
    if (!guest.state.empty() && !mentor.state.empty() &&
        toLowerText(guest.state) == toLowerText(mentor.state)) {
        statePoints = 10;
    }

    hobbyPoints = 0;
    if (commonHobbies > 0) {
        hobbyPoints = 5;
    }

    return skillPoints + collegePoints + cityPoints + hobbyPoints + statePoints;
}

vector<Recommendation> recommendMentors(const User& guest, const vector<User>& storedUsers) {
    vector<Recommendation> recs;
    vector<User> mentors;

    for (const auto& user : storedUsers) {
        if (user.role == "mentor") {
            mentors.push_back(user);
        }
    }

    Graph graph;
    graph.buildStudentMentorGraph(guest, storedUsers);

    vector<int> dijkstraDist = graph.dijkstra(0);
    vector<int> bellmanDist = graph.bellmanFord(0);

    for (int i = 0; i < (int)mentors.size(); i++) {
    const User& mentor = mentors[i];

    Recommendation r;
    r.mentorUserId = mentor.userId;
    r.mentorName = mentor.name;

    r.relevanceScore = calculateRelevanceScore(
        guest, mentor,
        r.skillPoints, r.collegePoints,
        r.cityPoints, r.hobbyPoints, r.statePoints
    );

    r.dijkstraDistance = dijkstraDist[i + 1];
    r.bellmanFordDistance = bellmanDist[i + 1];

   if (r.dijkstraDistance == INT_MAX) {
    continue;
}

if (r.relevanceScore == 0) {
    continue;
}

r.finalScore = (r.relevanceScore * 2) - r.dijkstraDistance;
if (r.finalScore < 0) {
    r.finalScore = 0;
}

recs.push_back(r);
}

    sort(recs.begin(), recs.end(), [](const Recommendation& a, const Recommendation& b) {
        if (a.finalScore != b.finalScore) {
            return a.finalScore > b.finalScore;
        }
        if (a.relevanceScore != b.relevanceScore) {
            return a.relevanceScore > b.relevanceScore;
        }
        return a.dijkstraDistance < b.dijkstraDistance;
    });

    return recs;
}

void showRecommendations(const vector<Recommendation>& recs) {
    cout << "\n===== Ranked Mentor Recommendations =====\n";

    if (recs.empty()) {
        cout << "No mentors found.\n";
        return;
    }

    for (int i = 0; i < (int)recs.size(); i++) {
        const auto& r = recs[i];

        cout << i + 1 << ". " << r.mentorName << " (ID: " << r.mentorUserId << ")\n";
        cout << "   Skill Points: " << r.skillPoints << "\n";
        cout << "   College Points: " << r.collegePoints << "\n";
        cout << "   City Points: " << r.cityPoints << "\n";
        cout << "   Hobby Points: " << r.hobbyPoints << "\n";
        cout << "   State Points: " << r.statePoints << "\n";
        cout << "   Relevance Score: " << r.relevanceScore << "\n";
        cout << "   Dijkstra Distance: " << r.dijkstraDistance << "\n";
        cout << "   Bellman-Ford Distance: " << r.bellmanFordDistance << "\n";
        cout << "   Final Score: " << r.finalScore << "\n";
        cout << "------------------------------\n";
    }
}