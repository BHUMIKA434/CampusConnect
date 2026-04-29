#include "graph_module.h"
#include "search_module.h"

#include <queue>
#include <climits>
#include <algorithm>

using namespace std;

// Calculates weight between guest and mentor
// Lower weight = stronger connection
int calculateGuestMentorWeight(const User& guest, const User& mentor) {
    int weight = 20;

   int commonSkills = 0;

for (const auto& gSkill : guest.skills) {
    for (const auto& mSkill : mentor.skills) {
        string g = toLowerText(gSkill);
        string m = toLowerText(mSkill);

        if (m.find(g) != string::npos || g.find(m) != string::npos) {
            commonSkills++;
        }
    }
}
    int commonHobbies = countCommonHobbies(guest, mentor);

    weight -= commonSkills * 3;
    weight -= commonHobbies * 2;

    if (!guest.college.empty() && !mentor.college.empty() &&
        toLowerText(guest.college) == toLowerText(mentor.college)) {
        weight -= 4;
    }

    if (!guest.city.empty() && !mentor.city.empty() &&
        toLowerText(guest.city) == toLowerText(mentor.city)) {
        weight -= 2;
    }

    if (!guest.state.empty() && !mentor.state.empty() &&
        toLowerText(guest.state) == toLowerText(mentor.state)) {
        weight -= 1;
    }

    // Minimum weight must be 1
    // This prevents zero or negative edge weight
    if (weight < 1) {
        weight = 1;
    }

    return weight;
}

// Builds graph where:
// node 0 = guest
// node 1 onwards = mentors
void Graph::buildStudentMentorGraph(const User& guest, const vector<User>& users) {
    vector<User> mentors;

    for (const auto& user : users) {
        if (user.role == "mentor") {
            mentors.push_back(user);
        }
    }

    int n = mentors.size() + 1;

    adj.clear();
    adj.resize(n);

    for (int i = 0; i < mentors.size(); i++) {
        int weight = calculateGuestMentorWeight(guest, mentors[i]);

        // Guest to mentor
        adj[0].push_back({i + 1, weight});

        // Mentor to guest
        adj[i + 1].push_back({0, weight});
    }
}

// Dijkstra Algorithm
// Used to find shortest connection distance from guest to mentors
vector<int> Graph::dijkstra(int start) const {
    int n = adj.size();

    vector<int> dist(n, INT_MAX);

    priority_queue<
        pair<int, int>,
        vector<pair<int, int>>,
        greater<pair<int, int>>
    > pq;

    dist[start] = 0;
    pq.push({0, start});

    while (!pq.empty()) {
        int currentDist = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        if (currentDist > dist[u]) {
            continue;
        }

        for (const auto& edge : adj[u]) {
            int v = edge.first;
            int weight = edge.second;

            if (dist[u] != INT_MAX && dist[u] + weight < dist[v]) {
                dist[v] = dist[u] + weight;
                pq.push({dist[v], v});
            }
        }
    }

    return dist;
}

// Bellman-Ford Algorithm
// Kept as an alternative shortest path algorithm
vector<int> Graph::bellmanFord(int start) const {
    int n = adj.size();

    vector<int> dist(n, INT_MAX);
    dist[start] = 0;

    for (int i = 0; i < n - 1; i++) {
        for (int u = 0; u < n; u++) {
            if (dist[u] == INT_MAX) {
                continue;
            }

            for (const auto& edge : adj[u]) {
                int v = edge.first;
                int weight = edge.second;

                if (dist[u] + weight < dist[v]) {
                    dist[v] = dist[u] + weight;
                }
            }
        }
    }

    return dist;
}

int Graph::size() const {
    return adj.size();
}