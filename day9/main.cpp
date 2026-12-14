#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <unordered_map>

using namespace std;

struct Coord
{
    size_t row{}, column{};
    
};

void printBoard(vector<vector<char>>& board) {
    for (const auto& row : board) {
        for (const char& ch : row) {
            cout << ch;
        }
        cout << endl;
    }
}

vector<vector<char>> readMainboard(istream& input) {
    vector<vector<char>> mainboard;
    string line;
    

    while (getline(input, line)) {
        mainboard.emplace_back(line.begin(), line.end());
    }


    return mainboard;
}

long long resultPart1(vector<vector<char>> &input) {
    string result;
    size_t rowSize = input.size();
    size_t columnSize{rowSize > 0 ? input[0].size() : 0};

    if (!rowSize || !columnSize) {
        return {};
    }
    
    if (input[0][0] == '.') {
        input[0][0] = 'F';
    }
    if (input[0][columnSize - 1] == '.') {
        input[0][columnSize - 1] = '7';
    }
    if (input[rowSize - 1][0] == '.') {
        input[rowSize - 1][0] = 'L';
    }
    if (input[rowSize - 1][columnSize - 1] == '.') {
        input[rowSize - 1][columnSize - 1] = 'J';
    }

    bool changed = true;
    while (changed) {
        changed = false;
        for (int i = 0; i < rowSize; ++i) {
            for (int j = 0; j < columnSize; ++j) {
                if (input[i][j] == '.') {
                    //left-up-right-down
                    char direction{};
                    int matches = 0;

                    //|
                    if ((j - 1 < 0 || (input[i][j - 1] != '-' && input[i][j - 1] != 'F' && input[i][j - 1] != 'L'))
                     && (i - 1 >= 0 && (input[i - 1][j] == 'F' || input[i - 1][j] == '7' || input[i - 1][j] == '|' || input[i - 1][j] == '.'))
                     && (j + 1 >= columnSize || (input[i][j + 1] != '-' && input[i][j + 1] != '7' && input[i][j + 1] != 'J'))
                     && (i + 1 < rowSize && (input[i + 1][j] == 'J' || input[i + 1][j] == 'L' || input[i + 1][j] == '|' || input[i + 1][j] == '.'))) {
                        direction = '|';
                        matches++;
                    }

                    //-
                    if ((j - 1 >= 0 && (input[i][j - 1] == 'F' || input[i][j - 1] == 'L' || input[i][j - 1] == '-' || input[i][j - 1] == '.'))
                     && (i - 1 < 0 || (input[i - 1][j] != '|' && input[i - 1][j] != 'F' && input[i - 1][j] != '7'))
                     && (j + 1 < columnSize && (input[i][j + 1] == 'J' || input[i][j + 1] == '7' || input[i][j + 1] == '-' || input[i][j + 1] == '.'))
                     && (i + 1 >= rowSize || (input[i + 1][j] != '|' && input[i + 1][j] != 'L' && input[i + 1][j] != 'J'))) {
                        direction = '-';
                        matches++;
                    }

                    //F
                    if ((j - 1 < 0 || (input[i][j - 1] != '-' && input[i][j - 1] != 'F' && input[i][j - 1] != 'L'))
                     && (i - 1 < 0 || (input[i - 1][j] != '|' && input[i - 1][j] != 'F' && input[i - 1][j] != '7'))
                     && (j + 1 < columnSize && (input[i][j + 1] == '.' || input[i][j + 1] == 'J' || input[i][j + 1] == '7' || input[i][j + 1] == '-'))
                     && (i + 1 < rowSize && (input[i + 1][j] == '.' || input[i + 1][j] == 'J' || input[i + 1][j] == 'L' || input[i + 1][j] == '|'))) {
                        direction = 'F';
                        matches++;
                    }

                    //7
                    if ((j - 1 >= 0 && (input[i][j - 1] == 'F' || input[i][j - 1] == 'L' || input[i][j - 1] == '-' || input[i][j - 1] == '.'))
                     && (i - 1 < 0 || (input[i - 1][j] != '|' && input[i - 1][j] != 'F' && input[i - 1][j] != '7'))
                     && (j + 1 >= columnSize || (input[i][j + 1] != '-' && input[i][j + 1] != '7' && input[i][j + 1] != 'J'))
                     && (i + 1 < rowSize && (input[i + 1][j] == '.' || input[i + 1][j] == 'J' || input[i + 1][j] == 'L' || input[i + 1][j] == '|'))) {
                        direction = '7';
                        matches++;
                    }

                    //L
                    if ((j - 1 < 0 || (input[i][j - 1] != '-' && input[i][j - 1] != 'F' && input[i][j - 1] != 'L'))
                     && (i - 1 >= 0 && (input[i - 1][j] == 'F' || input[i - 1][j] == '7' || input[i - 1][j] == '|' || input[i - 1][j] == '.'))
                     && (j + 1 < columnSize && (input[i][j + 1] == '.' || input[i][j + 1] == 'J' || input[i][j + 1] == '7' || input[i][j + 1] == '-'))
                     && (i + 1 >= rowSize || (input[i + 1][j] != '|' && input[i + 1][j] != 'L' && input[i + 1][j] != 'J'))) {
                        direction = 'L';
                        matches++;
                    }

                    //J
                    if ((j - 1 >= 0 && (input[i][j - 1] == 'F' || input[i][j - 1] == 'L' || input[i][j - 1] == '-' || input[i][j - 1] == '.'))
                     && (i - 1 >= 0 && (input[i - 1][j] == 'F' || input[i - 1][j] == '7' || input[i - 1][j] == '|' || input[i - 1][j] == '.'))
                     && (j + 1 >= columnSize || (input[i][j + 1] != '-' && input[i][j + 1] != '7' && input[i][j + 1] != 'J'))
                     && (i + 1 >= rowSize || (input[i + 1][j] != '|' && input[i + 1][j] != 'L' && input[i + 1][j] != 'J'))) {
                        direction = 'J';
                        matches++;
                    }

                    if (matches == 1) {
                        input[i][j] = direction;
                        changed = true;
                    }
                }
            }
        }
    }
    printBoard(input);

    unordered_map<char, int> microseconds{
        {'|', 2},
        {'-', 3},
        {'F', 5},
        {'7', 7},
        {'L', 11},
        {'J', 13},
    };
    long long count{};

    for (int i = 0; i < rowSize; ++i) {
        for (int j = 0; j < columnSize; ++j) {
            if (microseconds.count(input[i][j])) {
                count += (microseconds[input[i][j]] * (1 + i + j * 1000LL));
            }
        }
    }
    

    return count;
}

int main() {
    string filename = "data.txt";
    ifstream fileRead(filename);

    if (!fileRead.is_open()) {
        cerr << "Error opening file " << filename<< "!" << std::endl;
        return 1;
    }

    auto inputBoard = readMainboard(fileRead);
    fileRead.close();    

    string testInput = R"(..........
.|.F..|...
..|....-..
...L.F-..J
L...#...-.
.....-...|
..7#L..|..
|.........
..||..-.-.
..........)";

    istringstream testStream(testInput);
    auto testBoard = readMainboard(testStream);


    printBoard(testBoard);

    cout << endl;
    auto testResult = resultPart1(testBoard);
    long long testExpected{8151236441};

    cout << endl << "*************************result part1************************" << endl;
    if (testResult == testExpected) {
        cout << "OK (" << testResult << ", " <<testExpected << ")" << endl;
    } else {
        cout << "FAIL (expected (" << testExpected << "), result (" << testResult << ")" << endl;
    }

    auto result = resultPart1(inputBoard);
    long long expected{323332};

    if (result == expected) {
        cout << "OK (" << result << ", " <<expected << ")" << endl;
    } else {
        cout << "FAIL (expected (" << expected << "), result (" << result << ")" << endl;
    }


    return 0;
}
