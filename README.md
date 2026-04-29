# CampusConnect

Console-based mentor recommendation system for college students.

Features:
- User registration/login from file storage (`data/users.json`)
- Graph modeling of college network (adjacency list)
- Skill search: brute force + Rabin-Karp
- Shortest path: Dijkstra + Bellman-Ford
- Network optimization: Prim + Kruskal MST
- Mentor ranking by criteria:
  - Domain Match (50), Connection Strength (40), Same College (30), Same City (20), Availability (20), Achievements (15), Interests (15), Ratings (10), Time Compatibility (10)
- Optimization demos: Greedy, DP (knapsack), Branch-and-Bound

## Run

```bash
python main.py
```

## Data path

`data/users.json` will be auto-created and seeded with sample mentors on first run.
