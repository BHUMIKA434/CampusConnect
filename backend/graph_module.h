#ifndef GRAPH_MODULE_H
#define GRAPH_MODULE_H

#include "user_module.h"
#include <vector>

using namespace std;

class Graph {
private:
    vector<vector<pair<int, int>>> adj;

public:
    void buildStudentMentorGraph(const User& guest, const vector<User>& users);
    vector<int> dijkstra(int start) const;
    vector<int> bellmanFord(int start) const;
    int size() const;
};

int calculateGuestMentorWeight(const User& guest, const User& mentor);

#endif