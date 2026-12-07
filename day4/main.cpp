#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <ranges>

using namespace std;

const char ANY_COLOR = '?';

size_t resultPart1(const vector<char> &input) {
	for (size_t i = 1; i <= input.size(); ++i) {
		vector<char> base(i, ANY_COLOR);
		size_t j = 0;

		for (; j < input.size(); ++j) {
			if (input[j] == ANY_COLOR) {
				continue;
			}
			auto col = j % i;
			if (base[col] != ANY_COLOR && base[col] != input[j]) {
				break;
			}
			base[col] = input[j];
		}

		if (j == input.size()) {
			return i;
		}
	}

	return 0;
}

size_t resultPart2(const string &filename = "data.txt") {
	ifstream fileRead(filename);

	if (!fileRead.is_open()) {
		cerr << "Error opening file " << filename<< "!" << std::endl;
        return 1;
	}

	vector<char> input_field;
	string line;

	while (getline(fileRead, line)) {
		if (line.empty()) {
			continue;
		}
		input_field.insert(input_field.end(), line.begin(), line.end());
	}

	fileRead.close();

	return resultPart1(input_field);
}

int main() {
	string filename = "data.txt";

	ifstream fileRead(filename);

	if (!fileRead.is_open()) {
		cerr << "Error opening file " << filename<< "!" << std::endl;
        return 1;
	}

	vector<vector<char>> input_field;
	string line;

	while (getline(fileRead, line)) {
		if (line.empty()) {
			continue;
		}
		input_field.emplace_back(line.begin(), line.end());
	}

	fileRead.close();

    vector<pair<vector<char>, int>> testCasesPart1 = {
        {
            {'r','g','b','r','g','b','r','g','b','r'},
            3
        },
        {
            {'?','r','v'},
            2
        },
        {
            {'o','?','?','v','?','?','?','y'},
            5
        },
        {
            {'?','?','b','g','?','v','?','?'},
            4
        },

        {
            {'?','?','b','?','?','?','?','?'},
            1
        },
        {
            {'?','?','?'},
            1
        }
    };

    

    cout << endl << "*************************result part1************************" << endl;
    long long testTotalResult = 0;
    long long testTotalExpected = 0;
    for (size_t i = 0; i < testCasesPart1.size(); ++i) {
        int result = resultPart1(testCasesPart1[i].first);
        int expected = testCasesPart1[i].second;

        cout << "Test #" << i + 1 << ": ";
        if (result == expected) {
            cout << "OK (" << result << ")" << endl;
        } else {
            cout << "FAIL (expected " << expected << ", result " << result << ")" << endl;
        }

        testTotalResult += result;
        testTotalExpected += expected;

    }
    if (testTotalResult == testTotalExpected) {
        cout << "OK (" << testTotalResult << ")" << endl;
    } else {
        cout << "FAIL (expected " << testTotalExpected << ", result " << testTotalResult << ")" << endl;
    }

    long long totalResult = 0;
    long long totalExpected = 7947;
    cout << "result part1: ";
    for (size_t i = 0; i < input_field.size(); ++i) {
    	totalResult += resultPart1(input_field[i]);
    }

    cout << "Puzzle answer part1" << endl;

    if (totalResult == totalExpected) {
        cout << "OK (" << totalResult << ")" << endl;
    } else {
        cout << "FAIL (expected " << totalExpected << ", result " << totalResult << ")" << endl;
    }


    cout << endl << "*************************result part2************************" << endl;
    int testResult = resultPart1({'r', 'r', 'o', '?', '?', '?', 'g', '?', 'g', '?', '?', '?', '?', '?', 'r', '?', '?', '?', '?', '?', '?', '?', 'g', '?', '?', '?', 'y', 'y', '?', 'v', '?', 'o', '?', '?', '?', 'v', 'b', '?', 'g', '?', '?', '?', 'y', '?', '?', 'v', '?', 'o', 'r', '?', '?', '?', '?', 'r', '?', 'o', '?', '?', '?', '?', '?', '?', '?', '?', 'r', '?', '?', 'v', '?', 'r'});
    int testExpected = 16;

    cout << "Test #";
    if (testResult == testExpected) {
        cout << "OK (" << testResult << ")" << endl;
    } else {
        cout << "FAIL (expected " << testExpected << ", result " << testResult << ")" << endl;
    }

    cout << "Puzzle answer part2" << endl;
    size_t result2 = resultPart2(filename);
    size_t expectedPart2 = 1759;

    if (result2 == expectedPart2) {
        cout << "OK (" << result2 << ")" << endl;
    } else {
        cout << "FAIL (expected " << expectedPart2 << ", result " << result2 << ")" << endl;
    }

	return 0;
}
