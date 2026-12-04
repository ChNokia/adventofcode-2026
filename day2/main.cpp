#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <ranges>

using namespace std;

static const unordered_map<char, int> COLORS{{'r', 0}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5}};

size_t resultPart1(string_view input) {
	char prev = 'r';
	size_t distance{};

	for (char ch : input) {
		if (!COLORS.contains(ch)) continue; 

		long long step = COLORS.at(ch) - COLORS.at(prev);
		if (step <= 0) {
			step += 6;
		}

		distance += step;
		prev = ch;
	}

	return distance;
}

size_t resultPart2(string_view input) {
	string_view order{"rvbgyo"};
	char prev = 'r';
	unordered_map<char, int> counts{};
	size_t distance{};

	for (char ch : input) {
		if (!COLORS.contains(ch)) continue; 
		
		counts[ch]++;
	}

	for (char ch : order) {

		if (counts[ch] > 0) {
			long long step = COLORS.at(ch) - COLORS.at(prev);
			if (step <= 0) {
				step += 6;
			}
			
			distance += (counts[ch] - 1) * 6 + step;
			prev = ch;
	    }
	    
	}

	return distance;
}

int main() {
	string filename = "data.txt";

	ifstream fileRead(filename);

	if (!fileRead.is_open()) {
		cerr << "Error opening file " << filename<< "!" << std::endl;
        return 1;
	}

	string input_field;

	getline(fileRead, input_field);

    cout << input_field << endl;

    cout << endl << "*************************result part1************************" << endl;
    cout << "result part1: " << resultPart1(input_field) << " right answer: "<< 3963 << "\n";
    cout << endl << "*************************result part2************************" << endl;
    cout << "result part1: " << resultPart2(input_field) << " right answer: "<< 6427 << "\n";

	return 0;
}
