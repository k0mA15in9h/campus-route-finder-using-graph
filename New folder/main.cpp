#include <algorithm>
#include <iostream>
#include <map>
#include <queue>
#include <set>
#include <sstream>
#include <string>
#include <vector>

class CampusMap {
public:
    bool addLocation(const std::string& name) {
        if (name.empty()) {
            return false;
        }
        return connections_.emplace(name, std::set<std::string>{}).second;
    }

    bool addWalkway(const std::string& first, const std::string& second) {
        if (first == second || connections_.count(first) == 0 || connections_.count(second) == 0) {
            return false;
        }

        const bool inserted = connections_.at(first).insert(second).second;
        connections_.at(second).insert(first);
        return inserted;
    }

    bool hasLocation(const std::string& name) const {
        return connections_.count(name) != 0;
    }

    std::vector<std::string> locations() const {
        std::vector<std::string> result;
        for (const auto& entry : connections_) {
            result.push_back(entry.first);
        }
        return result;
    }

    std::vector<std::string> shortestRoute(const std::string& start, const std::string& destination) const {
        if (!hasLocation(start) || !hasLocation(destination)) {
            return {};
        }

        std::queue<std::string> pending;
        std::map<std::string, std::string> parent;
        std::set<std::string> visited{start};
        pending.push(start);

        while (!pending.empty()) {
            const std::string current = pending.front();
            pending.pop();

            if (current == destination) {
                break;
            }

            for (const std::string& neighbor : connections_.at(current)) {
                if (visited.insert(neighbor).second) {
                    parent[neighbor] = current;
                    pending.push(neighbor);
                }
            }
        }

        if (visited.count(destination) == 0) {
            return {};
        }

        std::vector<std::string> route;
        for (std::string place = destination; place != start; place = parent.at(place)) {
            route.push_back(place);
        }
        route.push_back(start);
        std::reverse(route.begin(), route.end());
        return route;
    }

    std::vector<std::string> exploreFrom(const std::string& start) const {
        std::vector<std::string> order;
        if (!hasLocation(start)) {
            return order;
        }

        std::vector<std::string> pending{start};
        std::set<std::string> visited{start};

        while (!pending.empty()) {
            const std::string current = pending.back();
            pending.pop_back();
            order.push_back(current);

            for (auto neighbor = connections_.at(current).rbegin(); neighbor != connections_.at(current).rend(); ++neighbor) {
                if (visited.insert(*neighbor).second) {
                    pending.push_back(*neighbor);
                }
            }
        }
        return order;
    }

    std::vector<std::string> unreachableFrom(const std::string& start) const {
        const std::vector<std::string> reachable = exploreFrom(start);
        const std::set<std::string> reachableSet(reachable.begin(), reachable.end());
        std::vector<std::string> unreachable;

        for (const auto& entry : connections_) {
            if (reachableSet.count(entry.first) == 0) {
                unreachable.push_back(entry.first);
            }
        }
        return unreachable;
    }

private:
    std::map<std::string, std::set<std::string>> connections_;
};

std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string value;
    std::getline(std::cin, value);
    return value;
}

void printLocations(const CampusMap& campus) {
    std::cout << "\nCampus locations:\n";
    for (const std::string& location : campus.locations()) {
        std::cout << "  - " << location << '\n';
    }
}

void printMenu() {
    std::cout << "\n=== Campus Route Finder ===\n"
              << "1. List locations\n"
              << "2. Find shortest route (BFS)\n"
              << "3. Explore connected locations (DFS)\n"
              << "4. Find unreachable locations\n"
              << "5. Add a location\n"
              << "6. Add a walkway\n"
              << "0. Exit\n";
}

int main() {
    CampusMap campus;
    for (const std::string& location : {
             "Main Gate", "Library", "Student Center", "Science Block",
             "Cafeteria", "Sports Complex", "Dormitory", "Medical Center"}) {
        campus.addLocation(location);
    }

    campus.addWalkway("Main Gate", "Library");
    campus.addWalkway("Main Gate", "Student Center");
    campus.addWalkway("Library", "Science Block");
    campus.addWalkway("Library", "Cafeteria");
    campus.addWalkway("Student Center", "Cafeteria");
    campus.addWalkway("Student Center", "Sports Complex");
    campus.addWalkway("Sports Complex", "Dormitory");

    std::cout << "Welcome! Enter location names exactly as listed.\n";
    bool running = true;
    while (running) {
        printMenu();
        const std::string input = readLine("Choose an option: ");
        std::istringstream parser(input);
        int choice = -1;
        char extra = '\0';
        if (!(parser >> choice) || (parser >> extra)) {
            std::cout << "Please enter a menu number.\n";
            continue;
        }

        switch (choice) {
        case 1:
            printLocations(campus);
            break;
        case 2: {
            const std::string start = readLine("Start location: ");
            const std::string destination = readLine("Destination: ");
            if (!campus.hasLocation(start) || !campus.hasLocation(destination)) {
                std::cout << "Unknown location. Choose a name from the list.\n";
                break;
            }
            const std::vector<std::string> route = campus.shortestRoute(start, destination);
            if (route.empty()) {
                std::cout << "No route connects those locations.\n";
                break;
            }
            std::cout << "Shortest route (" << route.size() - 1 << " walkway(s)): ";
            for (std::size_t index = 0; index < route.size(); ++index) {
                if (index > 0) {
                    std::cout << " -> ";
                }
                std::cout << route[index];
            }
            std::cout << '\n';
            break;
        }
        case 3: {
            const std::string start = readLine("Start location: ");
            if (!campus.hasLocation(start)) {
                std::cout << "Unknown location. Choose a name from the list.\n";
                break;
            }
            const std::vector<std::string> reachable = campus.exploreFrom(start);
            std::cout << "DFS exploration: ";
            for (std::size_t index = 0; index < reachable.size(); ++index) {
                if (index > 0) {
                    std::cout << " -> ";
                }
                std::cout << reachable[index];
            }
            std::cout << '\n';
            break;
        }
        case 4: {
            const std::string start = readLine("Start location: ");
            if (!campus.hasLocation(start)) {
                std::cout << "Unknown location. Choose a name from the list.\n";
                break;
            }
            const std::vector<std::string> unreachable = campus.unreachableFrom(start);
            if (unreachable.empty()) {
                std::cout << "Every campus location is reachable from " << start << ".\n";
            } else {
                std::cout << "Unreachable from " << start << ":\n";
                for (const std::string& location : unreachable) {
                    std::cout << "  - " << location << '\n';
                }
            }
            break;
        }
        case 5: {
            const std::string name = readLine("New location name: ");
            if (campus.addLocation(name)) {
                std::cout << "Location added. Add a walkway to connect it to campus.\n";
            } else {
                std::cout << "Name cannot be empty, and locations must be unique.\n";
            }
            break;
        }
        case 6: {
            const std::string first = readLine("First location: ");
            const std::string second = readLine("Second location: ");
            if (!campus.hasLocation(first) || !campus.hasLocation(second)) {
                std::cout << "Both locations must exist. Add missing locations first.\n";
            } else if (first == second) {
                std::cout << "A walkway must connect two different locations.\n";
            } else if (campus.addWalkway(first, second)) {
                std::cout << "Walkway added in both directions.\n";
            } else {
                std::cout << "That walkway already exists.\n";
            }
            break;
        }
        case 0:
            running = false;
            std::cout << "Goodbye!\n";
            break;
        default:
            std::cout << "Choose an option from 0 to 6.\n";
            break;
        }
    }

    return 0;
}