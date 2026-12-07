#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <unordered_set>
#include <numeric>
#include <optional>
#include <queue>

using namespace std;


enum class ButtonType {ADD, MUL, DIV, REPLACE, OCT, BKSP};

struct Button {
    ButtonType type;
    long long value;
    string from, to;//only for REPLACE
};

long long toOctNumber(long long value) {
    long long result = 0;
    long long multiplier = 1;

    while (value > 0) {
        long long next = value % 8;
        result += next * multiplier;
        
        value /= 8;
        multiplier *= 10;
    }

    return result;
}

long long generateNumber(const Button &button, const long long number) {
    switch(button.type) {
        case ButtonType::ADD:
            return (number == 0) ? button.value : stoll(to_string(number) + to_string(button.value));
        case ButtonType::MUL:
            return number * button.value;
        case ButtonType::DIV:
            return number / button.value;
        case ButtonType::REPLACE: {
            string strNumber = to_string(number);

            size_t pos = 0;
            while ((pos = strNumber.find(button.from, pos)) != string::npos) {
                strNumber.replace(pos, button.from.length(), button.to);
                pos += button.to.length(); 
            }

            return stoll(strNumber);
        }
        case ButtonType::OCT:
            return toOctNumber(number);
        case ButtonType::BKSP:
            return number / 10;
        default:
            cout << "Incorrect button type" << endl;
            return number;
    }
    return number;
}

long long resultPart1(const vector<Button> &buttons) {
    unordered_set<long long> allNumbers{0};
    unordered_set<long long> curentStep{0};

	for (int i = 0; i < 3; ++i) {
        unordered_set<long long> nextStep;

        for (const auto& number : curentStep) {
    		for (const auto& button : buttons) {
                allNumbers.insert(generateNumber(button, number));
                nextStep.insert(generateNumber(button, number));
    		}
        }
        curentStep = std::move(nextStep);
	}

	return accumulate(allNumbers.begin(), allNumbers.end(), 0LL);
}

long long resultPart2(const vector<Button> &buttons) {
    static const int LIMIT_NUMBER = 10000;
    unordered_set<int> visitedNumbers;
    queue<int> combinations;

    combinations.push(0);
    visitedNumbers.insert(0);

    while(!combinations.empty()) {
        auto number = combinations.front();
        combinations.pop();

        for (const auto& button : buttons) {
                int newNumber = generateNumber(button, number);

                if (newNumber < LIMIT_NUMBER && !visitedNumbers.count(newNumber)) {
                    visitedNumbers.insert(static_cast<int>(newNumber));
                    combinations.push(static_cast<int>(newNumber));
                }
            }

    }

	return accumulate(visitedNumbers.begin(), visitedNumbers.end(), 0LL);
}

optional<Button> getButton(const string& buttonName) {
    if (buttonName.size() > 2 && buttonName.starts_with('[') && buttonName.ends_with(']')) {
        string action = buttonName.substr(1, buttonName.size() - 2);

        if (action == "bksp") {
            return Button{ButtonType::BKSP};
        } else if (action == "oct") {
            return Button{ButtonType::OCT};
        } else if (action.starts_with('/')) {
            return Button{ButtonType::DIV, stoll(action.substr(1))};
        } else if (action.starts_with('*')) {
            return Button{ButtonType::MUL, stoll(action.substr(1))};
        } else if(size_t arrowInd = action.find("->"); arrowInd != string::npos) {
            string from = action.substr(0, arrowInd);
            string to = action.substr(arrowInd + 2);
            return Button{ButtonType::REPLACE, 0, from, to};
        } else {
            return Button{ButtonType::ADD, stoll(action)};
        }

    }
    return nullopt;
}
vector<Button> readButtons(istream& input) {
    vector<Button> buttons;
    
    string buttonName;

    while (input >> buttonName) {
        if (auto button = getButton(buttonName)) {
            buttons.push_back(*button);
        }
    }

    return buttons;
}

int main() {
	string filename = "data.txt";
    ifstream fileRead(filename);

    if (!fileRead.is_open()) {
        cerr << "Error opening file " << filename<< "!" << std::endl;
        return 1;
    }

    vector<Button> buttons = readButtons(fileRead);
	fileRead.close();    

    cout << endl << "*************************result part1************************" << endl;
    string testInput = "[9] [*9] [/2] [1->9] [oct] [bksp]";
    istringstream testStream(testInput);
    vector<Button> testPart1 = readButtons(testStream);
    long long testTotalResult = resultPart1(testPart1);
    long long testTotalExpected = 4268;

    if (testTotalResult == testTotalExpected) {
        cout << "OK (" << testTotalResult << ")" << endl;
    } else {
        cout << "FAIL (expected " << testTotalExpected << ", result " << testTotalResult << ")" << endl;
    }

    long long totalResult = resultPart1(buttons);
    long long totalExpected = 24710;

    cout << "Puzzle answer part1" << endl;

    if (totalResult == totalExpected) {
        cout << "OK (" << totalResult << ")" << endl;
    } else {
        cout << "FAIL (expected " << totalExpected << ", result " << totalResult << ")" << endl;
    }


    cout << endl << "*************************result part2************************" << endl;
    long long testResult = resultPart2(testPart1);
    int testExpected = 35332647;

    cout << "Test #";
    if (testResult == testExpected) {
        cout << "OK (" << testResult << ")" << endl;
    } else {
        cout << "FAIL (expected " << testExpected << ", result " << testResult << ")" << endl;
    }

    cout << "Puzzle answer part2" << endl;
    size_t result2 = resultPart2(buttons);
    size_t expectedPart2 = 41211994;

    if (result2 == expectedPart2) {
        cout << "OK (" << result2 << ")" << endl;
    } else {
        cout << "FAIL (expected " << expectedPart2 << ", result " << result2 << ")" << endl;
    }

	return 0;
}
