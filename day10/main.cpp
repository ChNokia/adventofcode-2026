#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <unordered_set>
#include <unordered_map>
#include <queue>
#include <numeric>
#include <algorithm>

using namespace std;

const char CH_ROBOT = '@';
const char CH_SHELTER = 'S';
const char CH_CRYSTAL = '#';
const char CH_PATH = '.';

struct Position {
    int row, column;

    bool operator==(const Position& other) const = default;
};

struct PositionHash {
    size_t operator()(const Position& p) const {
        return (static_cast<size_t>(p.row) << 32) | static_cast<size_t>(p.column);
    }
};

struct Labyrinthian {
    vector<Position> robots;
    vector<string> region;
};

void printRegion(const vector<string>& board) {
    for (const auto& row : board) {
        for (const char& ch : row) {
            cout << ch;
        }
        cout << endl;
    }
}

vector<Labyrinthian> readLabyrinthians(istream& input) {
    vector<Labyrinthian> labyrinthians;
    Labyrinthian current;
    string line;

    while (getline(input, line)) {
        if (line.empty() || line == "\r") {
            if (!current.region.empty()) {
                labyrinthians.push_back(std::move(current));
                current = {};
            }
            continue;
        }

        if (line.back() == '\r') {
            line.pop_back();
        }

        int currentRow = static_cast<int>(current.region.size());

        for (int col = 0; col < static_cast<int>(line.size()); ++col) {
            if (line[col] == CH_ROBOT) {
                current.robots.push_back({currentRow, col});
                line[col] = CH_PATH; 
            }
        }

        current.region.push_back(std::move(line));
    }

    if (!current.region.empty()) {
        labyrinthians.push_back(std::move(current));
    }


    return labyrinthians;
}

vector<long long> resultPart1(const Labyrinthian &labyrinthian) {
    vector<long long> results;

    for (size_t i = 0; i < labyrinthian.robots.size(); ++i) {
        queue<pair<Position, int>> positions;
        unordered_set<Position, PositionHash> visited;
        auto robot = labyrinthian.robots[i];

        positions.push({robot, 0});
        visited.insert(robot);

        while(!positions.empty()) {
            auto currentMove = positions.front().first;
            auto moves = positions.front().second;
            positions.pop();

            if (labyrinthian.region[currentMove.row][currentMove.column] == CH_SHELTER) {
                results.push_back(moves);
                break;
            }

            //up
            if (currentMove.row - 1 > -1 && labyrinthian.region[currentMove.row - 1][currentMove.column] != CH_CRYSTAL
                && labyrinthian.region[currentMove.row - 1][currentMove.column] != CH_ROBOT) {
                Position next{currentMove.row - 1, currentMove.column};
                if (!visited.count(next)) {
                    positions.push({next, moves + 1});
                    visited.insert(next);
                }
            }
            //right
            if (currentMove.column + 1 < labyrinthian.region[0].size() && labyrinthian.region[currentMove.row ][currentMove.column + 1] != CH_CRYSTAL
                && labyrinthian.region[currentMove.row][currentMove.column + 1] != CH_ROBOT) {
                Position next{currentMove.row, currentMove.column + 1};
                if (!visited.count(next)) {
                    positions.push({next, moves + 1});
                    visited.insert(next);
                }
            }
            //down
            if (currentMove.row + 1 < labyrinthian.region.size() && labyrinthian.region[currentMove.row + 1][currentMove.column] != CH_CRYSTAL
                && labyrinthian.region[currentMove.row + 1][currentMove.column] != CH_ROBOT) {
                Position next{currentMove.row + 1, currentMove.column};
                if (!visited.count(next)) {
                    positions.push({next, moves + 1});
                    visited.insert(next);
                }
            }
            //left
            if (currentMove.column - 1 > -1 && labyrinthian.region[currentMove.row][currentMove.column - 1] != CH_CRYSTAL
                && labyrinthian.region[currentMove.row][currentMove.column - 1] != CH_ROBOT) {
                Position next{currentMove.row, currentMove.column - 1};
                if (!visited.count(next)) {
                    positions.push({next, moves + 1});
                    visited.insert(next);
                }
            }

        }
    }
    

    return results;
}

struct RobotState {
    vector<Position> robots;
    long long steps;
    long long totalEstimatedSteps;

    bool operator>(const RobotState& other) const {
        return totalEstimatedSteps > other.totalEstimatedSteps;
    }
};

string getRobotStateKey(const vector<Position>& robots) {
    string key;
    key.reserve(robots.size() * 2);
    for (const auto& pos : robots) {
        key.push_back(static_cast<char>(pos.row));
        key.push_back(static_cast<char>(pos.column));
    }
    return key;
}

long long resultPart2(const Labyrinthian &labyrinthian) {
    //f = g + h
    //g - steps
    //h - minRemainingSteps - max(min distances)
    //f - totalEstimatedSteps

    vector<long long> results = resultPart1(labyrinthian);
    long long steps{};
    long long minRemainingSteps = ranges::max(results);
    long long totalEstimatedSteps = steps + minRemainingSteps;

    priority_queue<RobotState, vector<RobotState>, greater<RobotState>> positions;
    unordered_map<string, long long> visited;

    positions.push({labyrinthian.robots, steps, totalEstimatedSteps});
    visited[getRobotStateKey(labyrinthian.robots)] = steps;

    while(!positions.empty()) {
        auto currentPosition = positions.top();
        positions.pop();

        if (currentPosition.steps == currentPosition.totalEstimatedSteps) {
            return currentPosition.steps;
        }

        string currentKey = getRobotStateKey(currentPosition.robots);
        if (currentPosition.steps > visited[currentKey]) {
            continue;
        }

        // up
        {
            vector<Position> nextRobots = currentPosition.robots;
            bool moved = false;
            for (auto& robot : nextRobots) {
                if (robot.row - 1 > -1 && labyrinthian.region[robot.row - 1][robot.column] != CH_CRYSTAL) {
                    robot.row -= 1;
                    moved = true;
                }
            }
            if (moved) {
                long long nextSteps = currentPosition.steps + 1;
                long long nextMinRemaining = ranges::max(resultPart1({nextRobots, labyrinthian.region}));
                long long nextTotal = nextSteps + nextMinRemaining;
                string nextKey = getRobotStateKey(nextRobots);

                if (!visited.count(nextKey) || nextSteps < visited[nextKey]) {
                    visited[nextKey] = nextSteps;
                    positions.push({std::move(nextRobots), nextSteps, nextTotal});
                }
            }
        }

        // right
        {
            vector<Position> nextRobots = currentPosition.robots;
            bool moved = false;
            for (auto& robot : nextRobots) {
                if (robot.column + 1 < labyrinthian.region[0].size() && labyrinthian.region[robot.row][robot.column + 1] != CH_CRYSTAL) {
                    robot.column += 1;
                    moved = true;
                }
            }
            if (moved) {
                long long nextSteps = currentPosition.steps + 1;
                long long nextMinRemaining = ranges::max(resultPart1({nextRobots, labyrinthian.region}));
                long long nextTotal = nextSteps + nextMinRemaining;
                string nextKey = getRobotStateKey(nextRobots);

                if (!visited.count(nextKey) || nextSteps < visited[nextKey]) {
                    visited[nextKey] = nextSteps;
                    positions.push({std::move(nextRobots), nextSteps, nextTotal});
                }
            }
        }

        // down
        {
            vector<Position> nextRobots = currentPosition.robots;
            bool moved = false;
            for (auto& robot : nextRobots) {
                if (robot.row + 1 < labyrinthian.region.size() && labyrinthian.region[robot.row + 1][robot.column] != CH_CRYSTAL) {
                    robot.row += 1;
                    moved = true;
                }
            }
            if (moved) {
                long long nextSteps = currentPosition.steps + 1;
                long long nextMinRemaining = ranges::max(resultPart1({nextRobots, labyrinthian.region}));
                long long nextTotal = nextSteps + nextMinRemaining;
                string nextKey = getRobotStateKey(nextRobots);

                if (!visited.count(nextKey) || nextSteps < visited[nextKey]) {
                    visited[nextKey] = nextSteps;
                    positions.push({std::move(nextRobots), nextSteps, nextTotal});
                }
            }
        }

        // left
        {
            vector<Position> nextRobots = currentPosition.robots;
            bool moved = false;
            for (auto& robot : nextRobots) {
                if (robot.column - 1 > -1 && labyrinthian.region[robot.row][robot.column - 1] != CH_CRYSTAL) {
                    robot.column -= 1;
                    moved = true;
                }
            }
            if (moved) {
                long long nextSteps = currentPosition.steps + 1;
                long long nextMinRemaining = ranges::max(resultPart1({nextRobots, labyrinthian.region}));
                long long nextTotal = nextSteps + nextMinRemaining;
                string nextKey = getRobotStateKey(nextRobots);

                if (!visited.count(nextKey) || nextSteps < visited[nextKey]) {
                    visited[nextKey] = nextSteps;
                    positions.push({std::move(nextRobots), nextSteps, nextTotal});
                }
            }
        }

    }

    return steps;
}

int main() {
    string filename = "data.txt";
    ifstream fileRead(filename);

    if (!fileRead.is_open()) {
        cerr << "Error opening file " << filename<< "!" << std::endl;
        return 1;
    }

    auto inputLabyrinthians = readLabyrinthians(fileRead);
    fileRead.close();
    cout << "inputLabyrinthians " <<inputLabyrinthians.size() << '\n';

    string testInput = R"(###################
#@#...#@....#@....#
#.#.#.#.###.#.#####
#...#.#.#.#.#.#...#
#.#####.#.#.#.#.#.#
#....S#...#S#...#S#
###################

#########################
#@..#.#@....#@..#.#@....#
#.###.#.#####.#.#.#####.#
#.....#.#...#.#.#.#.#...#
#####.#.#.###.###.#.#.###
#....S#....S#....S#....S#
#########################

#########################
#@..#...#@....#.#@......#
#.#.#.#.#.#####.#.#.#####
#.#...#.#.#.....#.#.....#
#.#######.#.###.#.#####.#
#...#...#.#...#.#.#...#.#
#.#.#.###.###.#.#.###.#.#
#.#....S#.....#S#...#..S#
#########################)";

    istringstream testStream(testInput);
    auto testLabyrinthians = readLabyrinthians(testStream);

    for (const auto& labyrinthian : testLabyrinthians) {
        printRegion(labyrinthian.region);
        cout << endl;
    }
    

    cout << endl;
    long long testResult{1};
    long long testExpected{48384};
    
    for (const auto& labyrinthian : testLabyrinthians) {
        auto moves = resultPart1(labyrinthian);

        testResult = testResult * accumulate(moves.begin(), moves.end(), 0);
        cout << endl;
    }

    cout << endl << "*************************result part1************************" << endl;
    if (testResult == testExpected) {
        cout << "OK (" << testResult << ", " <<testExpected << ")" << endl;
    } else {
        cout << "FAIL (expected (" << testExpected << "), result (" << testResult << ")" << endl;
    }

    long long result{1};
    long long expected{49312972800};

    for (const auto& labyrinthian : inputLabyrinthians) {
        auto moves = resultPart1(labyrinthian);

        result = result * accumulate(moves.begin(), moves.end(), 0);
        cout << endl;
    }

    if (result == expected) {
        cout << "OK (" << result << ", " <<expected << ")" << endl;
    } else {
        cout << "FAIL (expected (" << expected << "), result (" << result << ")" << endl;
    }



    cout << endl << "*************************result part2************************" << endl;

    cout << endl;
    long long testResult2{1};
    long long testExpected2{11424};
    
    for (const auto& labyrinthian : testLabyrinthians) {
        auto moves = resultPart2(labyrinthian);

        testResult2 *= moves;
    }

    if (testResult2 == testExpected2) {
        cout << "OK (" << testResult2 << ", " <<testExpected2 << ")" << endl;
    } else {
        cout << "FAIL (expected (" << testExpected2 << "), result (" << testResult2 << ")" << endl;
    }


    long long result2{1};
    long long expected2{1345225728};

    for (const auto& labyrinthian : inputLabyrinthians) {
        auto moves = resultPart2(labyrinthian);

        result2 *= moves;
    }

    if (result2 == expected2) {
        cout << "OK (" << result2 << ", " <<expected2 << ")" << endl;
    } else {
        cout << "FAIL (expected (" << expected2 << "), result (" << result2 << ")" << endl;
    }

    return 0;
}
