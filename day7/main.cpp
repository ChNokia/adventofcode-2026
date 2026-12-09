#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <unordered_set>
#include <unordered_map>
#include <stack>

using namespace std;

enum class MoveType {AT, FROM, BETWEEN};

struct Point {
    long long x{}, y{};
    bool operator==(const Point& other) const {
        return x == other.x && y == other.y;
    }
    void print() const {
        cout << "(" << x << ", " << y << ")";
    }
};

struct PointHash {
    size_t operator()(const Point& point) const {
        return hash<long long>()(point.x)^(hash<long long>()(point.y) << 1);
    }
};

struct Path {
    MoveType moveType;
    Point endPoint;
    string parent1, parent2;
};

unordered_map<string, Path> readPoints(istream& input) {
    unordered_map<string, Path> path;
    
    string line;

    while (getline(input, line)) {
        stringstream ss(line);
        string name, isToken, token;

        if (!(ss >> name >> isToken >> token)) {
            continue;
        }
        
        Path pointPath;

        if (token == "at") {
            string coord;
            if (ss >> coord) {
                if (auto pos = coord.find(','); pos != string::npos) {
                    pointPath.moveType = MoveType::AT;
                    pointPath.endPoint = {stoll(coord.substr(0, pos)), stoll(coord.substr(pos + 1))};
                }
            }
        } else if (token == "between") {
            string parent1, andToken, parent2;
            if (ss >> parent1 && ss >> andToken && ss >> parent2) {
                pointPath.moveType = MoveType::BETWEEN;
                pointPath.parent1 = parent1;
                pointPath.parent2 = parent2;
            }
        } else {
            if (auto pos = token.find(','); pos != string::npos) {
                string parent1, fromToken;
                if (ss >> fromToken && ss >> parent1) {
                    pointPath.moveType = MoveType::FROM;
                    pointPath.endPoint = {stoll(token.substr(0, pos)), stoll(token.substr(pos + 1))};
                    pointPath.parent1 = parent1;
                }
            }
        }

        path[name] = pointPath;
    }

    return path;
}

void printPoints(const unordered_map<string, Path>& path) {
    for (const auto& [name, info] : path) {
        cout << name << " -> ";

        if (info.moveType == MoveType::AT) {
            cout << "AT (" << info.endPoint.x << ", " << info.endPoint.y << ")";
        } else if (info.moveType == MoveType::FROM) {
            cout << "FROM " << info.parent1 
                 << " offset (" << info.endPoint.x << ", " << info.endPoint.y << ")";
        } else if (info.moveType == MoveType::BETWEEN) {
            cout << "BETWEEN " << info.parent1 << " and " << info.parent2;
        }

        cout << '\n';
    }
}

Point resultPoints(const unordered_map<string, Path> &inputPath, const string &shovel, unordered_map<string, Point>& visitedNames) {
    stack<string> nameStack;

    nameStack.push(shovel);

    while (!nameStack.empty()) {
        auto currentName = nameStack.top();

        if (visitedNames.count(currentName)) {
            nameStack.pop();
            continue;
        }

        const Path& currentPath = inputPath.at(currentName);

// enum class MoveType {AT, FROM, BETWEEN};
        switch(currentPath.moveType) {
        case MoveType::AT:
            visitedNames[currentName] = currentPath.endPoint;
            nameStack.pop();
            break;
        case MoveType::FROM:
            if (visitedNames.count(currentPath.parent1)) {
                Point p = visitedNames[currentPath.parent1];

                visitedNames[currentName] = {p.x + currentPath.endPoint.x, p.y + currentPath.endPoint.y};
                nameStack.pop();
            } else {
                nameStack.push(currentPath.parent1);
            }
            break;
        case MoveType::BETWEEN:
            if (visitedNames.count(currentPath.parent1) && visitedNames.count(currentPath.parent2)) {
                Point p1 = visitedNames[currentPath.parent1];
                Point p2 = visitedNames[currentPath.parent2];

                visitedNames[currentName] = {(p1.x + p2.x)/2, (p1.y + p2.y)/2};
                nameStack.pop();
            } else {
                if (!visitedNames.count(currentPath.parent1)) {
                    nameStack.push(currentPath.parent1);
                }
                if (!visitedNames.count(currentPath.parent2)) {
                    nameStack.push(currentPath.parent2);
                }
            }

            break;
        }

    }

    return visitedNames[shovel];
}

Point resultPart1(const unordered_map<string, Path> &inputPath, const string shovel = "SHOVEL") {
    unordered_map<string, Point> visitedNames;
    return resultPoints(inputPath, shovel, visitedNames);
}


int main() {
    string filename = "data.txt";
    ifstream fileRead(filename);

    if (!fileRead.is_open()) {
        cerr << "Error opening file " << filename<< "!" << std::endl;
        return 1;
    }

    unordered_map<string, Path> inputPath = readPoints(fileRead);
    fileRead.close();    

    // cout << endl << "*************************result part1************************" << endl;
    string testInput = R"(A is at 10606,13707
B is +17,-161 from A
C is -91,+60 from D
E is at 10379,13888
G is +0,-0 from H
SHOVEL is between F and C
F is at 9960,13817
D is between E and B)";

    istringstream testStream(testInput);
    unordered_map<string, Path> testPath = readPoints(testStream);

    Point shovel = resultPart1(testPath);
    cout << shovel.x << ", " << shovel.y << endl;

    Point testResult = resultPart1(testPath);
    Point testExpected{10185, 13797};

    cout << endl << "*************************result part1************************" << endl;
    if (testResult.x == testExpected.x && testExpected.y == testResult.y) {
        cout << "OK (" << testResult.x << ", " <<testResult.y << ")" << endl;
    } else {
        cout << "FAIL (expected (" << testExpected.y << ", " << testExpected.x << "), result (" << testResult.x << ", " <<testResult.y << ")" << ")" << endl;
    }

    Point result = resultPart1(inputPath);
    Point expected{14174, 16656};

    if (result.x == expected.x && expected.y == result.y) {
        cout << "OK (" << result.x << ", " <<result.y << ")" << endl;
    } else {
        cout << "FAIL (expected (" << expected.y << ", " << expected.x << "), result (" << result.x << ", " <<result.y << ")" << ")" << endl;
    }


    return 0;
}
