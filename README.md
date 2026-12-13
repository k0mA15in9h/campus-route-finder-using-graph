# campus-route-finder-using-graph

**Overview**

A console-based campus navigation project using an undirected, unweighted graph. It demonstrates an adjacency list, an optional adjacency matrix, Breadth-First Search (BFS), Depth-First Search (DFS), path reconstruction, reachability, and disconnected locations.

**Campus vertices**

Main Gate
Library
Block 1
Block 2
Cafeteria
Auditorium
Parking
Lab
Lab is intentionally isolated so that unreachable-location handling can be demonstrated.
**
Compile and run
Using g++:**


g++ -std=c++17 -Wall -Wextra -o campus_route_finder main.cpp
./campus_route_finder
**On Windows:**


g++ -std=c++17 -Wall -Wextra main.cpp -o campus_route_finder.exe
campus_route_finder.exe
**Menu**

Show all campus locations
Display the adjacency list
Find a minimum-edge route using BFS
Display reachable locations using DFS
Identify locations unreachable from a selected source
Display the adjacency matrix
Enter location names exactly as displayed.

**Design**

The graph is undirected: every path added between two locations is stored in both vertices' adjacency lists. The graph is unweighted, so BFS returns a route with the minimum number of edges (not necessarily the shortest physical distance).

Test cases
See TEST_CASES.md for sample inputs and expected outputs.
