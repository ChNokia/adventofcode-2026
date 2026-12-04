#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <ranges>

using namespace std;

long long resultPart1(const vector<vector<char>> &input) {
	char tree = '#';
	long long count = 0;
    size_t rows = input.size();
	
	for (size_t i = 0; i < rows; ++i) {
		int firstTree = -1;
		size_t columns = input[i].size();

		for (size_t j = 0; j < columns; ++j) {
			if (input[i][j] == tree) {

				for (size_t k = j + 1; k < columns; ++k) {
					if (input[i][k] == tree) {
						size_t distance = k - j;
						size_t bottom = i + distance;

						if (bottom < rows) {
							if (input[bottom][j] == tree && input[bottom][k] == tree) {
							    count++;
						    }
						} 
					}
				}
			}
		}
	}

	return count;
}

long long resultPart2(const vector<vector<char>> &input) {
	char tree = '#';
	long long count = 0;
    int rows = input.size();
    int columns = rows ? input[0].size() : 0;
	
	vector<pair<int, int>> trees;
	for (size_t i = 0; i < rows; ++i) {
		for (size_t j = 0; j < columns; ++j) {
			if (input[i][j] == tree) {
				trees.emplace_back(i, j);
			}
		}
	}

	for (size_t a = 0; a < trees.size(); ++a) {
		for (size_t b = 0; b < trees.size(); ++b) {
			if (a == b) {
				continue;
			}
			//dx = x2 -x1, dy = y2 - y1 => (dx, dy) => move line to 90 deg => (dy, -dx)
			pair<int, int> rotateStep {trees[b].second - trees[a].second, (trees[b].first - trees[a].first)};

			pair<int, int> c {trees[a].first + rotateStep.first, trees[a].second - rotateStep.second};
			pair<int, int> d {trees[b].first + rotateStep.first, trees[b].second - rotateStep.second};


            if (c.first >= 0 && c.first < rows && c.second >= 0 && c.second < columns
             && d.first >= 0 && d.first < rows && d.second >= 0 && d.second < columns) {
				if (input[c.first][c.second] == tree && input[d.first][d.second] == tree) {
					count++;
				}
            }
		}
	}

	return count/4;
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

    vector<pair<vector<vector<char>>, int>> testCasesPart1 = {
        {
            {
                {'#', '.', '.', '.', '#'},
                {'.', '.', '.', '.', '.'},
                {'.', '.', '.', '.', '.'},
                {'.', '.', '.', '.', '.'},
                {'#', '.', '.', '.', '#'}
            },
            1
        },
        {
            {
                {'.', '#', '.', '.', '#'},
                {'.', '.', '.', '.', '.'},
                {'.', '.', '.', '.', '.'},
                {'.', '#', '.', '.', '#'},
                {'.', '.', '.', '.', '.'}
            },
            1
        },
        {
            {
                {'.', '.', '.', '.', '.'},
                {'.', '#', '#', '.', '.'},
                {'.', '#', '#', '.', '.'},
                {'.', '.', '.', '.', '.'}
            },
            1
        },
        {
            {
                {'#', '.', '#', '#', '#'},
                {'.', '#', '#', '.', '#'},
                {'#', '#', '.', '#', '#'},
                {'.', '#', '.', '#', '.'},
                {'.', '#', '#', '.', '#'}
            },
            1
        },

        {
            {
                {'#', '.', '.', '#'},
                {'.', '#', '#', '.'},
                {'.', '#', '#', '.'},
                {'#', '.', '.', '#'}
            },
            2
        },
        {
            {
                {'#', '.', '.', '.', '#'},
                {'.', '.', '.', '.', '.'},
                {'.', '.', '#', '.', '#'},
                {'.', '.', '.', '.', '.'},
                {'#', '.', '#', '.', '#'}
            },
            2
        },
        {
            {
                {'#', '.', '.', '.', '#', '.', '.'},
                {'.', '.', '.', '.', '.', '.', '.'},
                {'.', '.', '#', '.', '.', '.', '#'},
                {'.', '.', '.', '.', '.', '.', '.'},
                {'#', '.', '.', '.', '#', '.', '.'},
                {'.', '.', '.', '.', '.', '.', '.'},
                {'.', '.', '#', '.', '.', '.', '#'}
            },
            2
        },
        {
            {
                {'.', '#', '#', '.', '.'},
                {'.', '#', '#', '.', '#'},
                {'.', '.', '.', '.', '.'},
                {'#', '.', '#', '#', '.'},
                {'.', '.', '#', '#', '.'}
            },
            2
        },

        {
            {
                {'#', '.', '#', '.', '#'},
                {'.', '.', '.', '.', '.'},
                {'#', '.', '#', '.', '#'},
                {'.', '.', '.', '.', '.'},
                {'#', '.', '#', '.', '#'}
            },
            5
        },

        {
            {
                {'#', '#', '#', '#', '#'},
                {'#', '#', '#', '#', '#'},
                {'#', '#', '#', '#', '#'},
                {'#', '#', '#', '#', '#'},
                {'#', '#', '#', '#', '#'}
            },
            30
        }
    };

    std::vector<std::pair<std::vector<std::vector<char>>, int>> testCasesPart2 = {
	    {
	        {
	            {'#', '.', '.', '.', '#'},
	            {'.', '.', '.', '.', '.'},
	            {'.', '.', '.', '.', '.'},
	            {'.', '.', '.', '.', '.'},
	            {'#', '.', '.', '.', '#'}
	        },
	        1
	    },
	    {
	        {
	            {'.', '#', '.', '.', '.'},
	            {'.', '.', '.', '.', '#'},
	            {'.', '.', '.', '.', '.'},
	            {'#', '.', '.', '.', '.'},
	            {'.', '.', '.', '#', '.'}
	        },
	        1
	    },
	    {
	        {
	            {'.', '.', '#', '.', '.'},
	            {'.', '.', '.', '.', '.'},
	            {'#', '.', '.', '.', '#'},
	            {'.', '.', '.', '.', '.'},
	            {'.', '.', '#', '.', '.'}
	        },
	        1
	    },
	    {
	        {
	            {'.', '.', '.', '.', '#', '.', '.'},
	            {'.', '.', '.', '.', '.', '.', '.'},
	            {'#', '.', '.', '.', '.', '.', '.'},
	            {'.', '.', '.', '.', '.', '.', '.'},
	            {'.', '.', '.', '.', '.', '.', '#'},
	            {'.', '.', '.', '.', '.', '.', '.'},
	            {'.', '.', '#', '.', '.', '.', '.'}
	        },
	        1
	    },

	    {
	        {
	            {'#', '.', '.', '#', '.', '.', '#'},
	            {'.', '.', '.', '.', '.', '.', '.'},
	            {'.', '.', '.', '.', '.', '.', '.'},
	            {'#', '.', '.', '#', '.', '.', '#'},
	            {'.', '.', '.', '.', '.', '.', '.'},
	            {'.', '.', '.', '.', '.', '.', '.'},
	            {'#', '.', '.', '#', '.', '.', '#'}
	        },
	        6
	    },
	    {
	        {
	            {'.', '.', '#', '.', '.', '.', '.'},
	            {'.', '.', '.', '.', '#', '.', '.'},
	            {'.', '#', '.', '.', '.', '.', '#'},
	            {'.', '.', '.', '#', '.', '.', '.'},
	            {'#', '.', '.', '.', '.', '#', '.'},
	            {'.', '.', '#', '.', '.', '.', '.'},
	            {'.', '.', '.', '.', '#', '.', '.'}
	        },
	        6
	    },

	    {
	        {
	            {'#', '.', '#', '#', '#'},
	            {'.', '#', '#', '.', '#'},
	            {'#', '#', '.', '#', '#'},
	            {'.', '#', '.', '#', '.'},
	            {'.', '#', '#', '.', '#'}
	        },
	        5
	    },

	    {
	        {
	            {'#', '#', '#', '#', '#', '#', '#'},
	            {'#', '#', '#', '#', '#', '#', '#'},
	            {'#', '#', '#', '#', '#', '#', '#'},
	            {'#', '#', '#', '#', '#', '#', '#'},
	            {'#', '#', '#', '#', '#', '#', '#'},
	            {'#', '#', '#', '#', '#', '#', '#'},
	            {'#', '#', '#', '#', '#', '#', '#'}
	        },
	        196
	    }
	};

    cout << endl << "*************************result part1************************" << endl;
    for (size_t i = 0; i < testCasesPart1.size(); ++i) {
        int result = resultPart1(testCasesPart1[i].first);
        int expected = testCasesPart1[i].second;

        cout << "Test #" << i + 1 << ": ";
        if (result == expected) {
            cout << "OK (" << result << ")" << endl;
        } else {
            cout << "FAIL (expected " << expected << ", result " << result << ")" << endl;
        }
    }
    cout << "result part1: " << resultPart1(input_field) << " right answer: "<< 355 << "\n";

    cout << endl << "*************************result part2************************" << endl;
    for (size_t i = 0; i < testCasesPart2.size(); ++i) {
        int result = resultPart2(testCasesPart2[i].first);
        int expected = testCasesPart2[i].second;

        cout << "Test #" << i + 1 << ": ";
        if (result == expected) {
            cout << "OK (" << result << ")" << endl;
        } else {
            cout << "FAIL (expected " << expected << ", result " << result << ")" << endl;
        }
    }
    cout << "result part2: " << resultPart2(input_field) << " right answer: "<< 1573 << "\n";

	return 0;
}
