# Campus Route Finder

A small C++17 console project that models campus locations as an undirected, unweighted graph.

## Features

- Find a route with the fewest walkways using breadth-first search (BFS).
- Explore all locations connected to a starting point using depth-first search (DFS).
- List locations that cannot be reached from a chosen starting point.
- Add locations and walkways while the program is running.
- Includes a sample campus map with one intentionally disconnected location to demonstrate reachability checks.

## Build and run

With MinGW g++:

```powershell
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o campus_route_finder.exe
.\campus_route_finder.exe
```

Enter location names exactly as shown in the location list. Walkways are two-way, and each counts as one step.