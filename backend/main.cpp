#include <iostream>
#include <vector>
#include "user_module.h"
#include "graph_module.h"
#include "recommendation_module.h"
#include "database_module.h"
using namespace std;

int main() {
    const string usersFile = "data_users.txt";
    int choice;

    do {
        cout << "\n========== Campus Mentor Discovery System ==========\n";
        cout << "1. Guest Mode (Find Mentors)\n";
        cout << "2. Register as Mentor\n";
        cout << "3. Show All Mentors\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore();

        if (choice == 1) {
            vector<User> users = loadUsersFromDatabase();
            User guest = inputGuestUser();
            vector<Recommendation> recs = recommendMentors(guest, users);
            showRecommendations(recs);
        }
       else if (choice == 2) {
    vector<User> users = loadUsersFromDatabase();

    User mentor = inputMentorRegistration();
    mentor.userId = getNextUserId(users);

    saveUserToDatabase(mentor);
    cout << "Mentor registered successfully.\n";
}
        else if (choice == 3) {
           vector<User> users = loadUsersFromDatabase();
            showAllMentors(users);
        }
        else if (choice == 5) {
            cout << "Exiting program.\n";
        }
        else {
            cout << "Invalid choice.\n";
        }

    } while (choice != 5);

    return 0;
}