#ifndef RECOMMENDATION_MODULE_H
#define RECOMMENDATION_MODULE_H

#include "user_module.h"
#include <vector>

using namespace std;

struct Recommendation {
    int mentorUserId;
    string mentorName;
    int skillPoints;
    int collegePoints;
    int cityPoints;
    int hobbyPoints;
    int statePoints;
    int relevanceScore;
    int dijkstraDistance;
    int bellmanFordDistance;
    int finalScore;
};

vector<Recommendation> recommendMentors(const User& guest, const vector<User>& storedUsers);
void showRecommendations(const vector<Recommendation>& recs);

#endif