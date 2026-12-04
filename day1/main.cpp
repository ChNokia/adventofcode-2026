#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <ranges>

using namespace std;


long long resultPart1(vector<pair<int, int>> sortedResult) {
	ranges::partial_sort(sortedResult, sortedResult.begin() + 3, [](const auto& a, const auto& b) { return a.second > b.second;});

	return 1LL * sortedResult[0].first * sortedResult[1].first * sortedResult[2].first;
}

long long resultPart2(vector<pair<int, int>> sortedResult) {
	ranges::partial_sort(sortedResult, sortedResult.begin() + 3, [](const auto& a, const auto& b) { return a.second < b.second;});

	return 1LL * sortedResult[0].first * sortedResult[1].first * sortedResult[2].first;
}

int main() {
	string filename = "data.txt";

	ifstream fileRead(filename);

	if (!fileRead.is_open()) {
		cerr << "Error opening file " << filename<< "!" << std::endl;
        return 1;
	}

	string line;
	int num{};
	unordered_map<int, int> result{};

	while(fileRead >> num) {
		result[num] += 1;
	}

	vector<pair<int, int>> sortedResult(result.begin(), result.end());

    cout << "result part1: " << resultPart1(sortedResult) << " right answer: "<< 261880080 << "\n";
    cout << "result part2: " << resultPart2(sortedResult) << " right answer: "<< 80366627 << "\n";

	return 0;
}
