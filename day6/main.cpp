#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <unordered_set>
#include <unordered_map>
#include <queue>

using namespace std;

unordered_map<int, int> getAllDistanceForNode(const unordered_map<int, vector<int>> &inputGrid, const int node) {
    queue<int> q;
    unordered_map<int, int> distanceForNode;
    distanceForNode.reserve(inputGrid.size());

    q.push(node);
    distanceForNode[node] = 0;

    while (!q.empty()) {
        auto current = q.front();
        q.pop();

        for (int neighbor : inputGrid.at(current)) {
            if (distanceForNode.find(neighbor) == distanceForNode.end()) {
                distanceForNode[neighbor] = distanceForNode[current] + 1;
                q.push(neighbor);
            }
        }
    }

    return distanceForNode;
}

int resultPart1(const unordered_map<int, vector<int>> &inputGrid) {
    vector<int> corners;

    for (const auto& [light, neighbors] : inputGrid) {
        if (neighbors.size() == 2) {
            corners.push_back(light);
        }
    }

    if (corners.size() != 4) {
        return -1;
    }

    unordered_map<int, int> lTopDist = getAllDistanceForNode(inputGrid, corners[0]);
    unordered_map<int, int> rTopDist = getAllDistanceForNode(inputGrid, corners[1]);
    unordered_map<int, int> lBottomDist = getAllDistanceForNode(inputGrid, corners[2]);
    unordered_map<int, int> rBottomDist = getAllDistanceForNode(inputGrid, corners[3]);

    for (const auto& [light, neighbors] : inputGrid) {
        if (lTopDist[light] == rTopDist[light] && rTopDist[light] == lBottomDist[light] && lBottomDist[light] == rBottomDist[light]) {
            return light;
        }
    }

    return 0;
}


unordered_map<int, vector<int>> readLights(istream& input) {
    unordered_map<int, vector<int>> gridLights;
    
    string line;

    while (getline(input, line)) {
        for (char &ch : line) {
            if (ch == '-' || ch == ',') {
                ch = ' ';
            }
        }

        stringstream ss(line);
        int u{}, v{};
        
        if (ss >> u) {
            while (ss >> v) {
                gridLights[u].push_back(v);
                gridLights[v].push_back(u);
            }
        }
    }

    return gridLights;
}

int main() {
    string filename = "data.txt";
    ifstream fileRead(filename);

    if (!fileRead.is_open()) {
        cerr << "Error opening file " << filename<< "!" << std::endl;
        return 1;
    }

    unordered_map<int, vector<int>> inputGrids = readLights(fileRead);
    fileRead.close();    

    // cout << endl << "*************************result part1************************" << endl;
    string testInput = R"(7-8
6-9,8
1-4,6
5-7,6,2
9-2,4
3-1
8-3)";
    istringstream testStream(testInput);
    unordered_map<int, vector<int>> testGrids = readLights(testStream);
    long long testTotalResult = resultPart1(testGrids);
    long long testTotalExpected = 6;

    if (testTotalResult == testTotalExpected) {
        cout << "OK (" << testTotalResult << ")" << endl;
    } else {
        cout << "FAIL (expected " << testTotalExpected << ", result " << testTotalResult << ")" << endl;
    }

    long long totalResult = resultPart1(inputGrids);
    long long totalExpected = 1298;

    cout << "Puzzle answer part1" << endl;

    if (totalResult == totalExpected) {
        cout << "OK (" << totalResult << ")" << endl;
    } else {
        cout << "FAIL (expected " << totalExpected << ", result " << totalResult << ")" << endl;
    }


    // cout << endl << "*************************result part2************************" << endl;


    return 0;
}
