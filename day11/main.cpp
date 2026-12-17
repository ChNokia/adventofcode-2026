#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

using namespace std;

struct Condition
{
    long long leftHandSide{};
    long long rightHandSide{};
    string compareOpr;
    bool hasCondition = false;

    bool evaluate() {
        if (!hasCondition) {
            return true;
        }
        if (compareOpr == "<") {
            return leftHandSide < rightHandSide;
        }
        if (compareOpr == "<=") {
            return leftHandSide <= rightHandSide;
        }
        if (compareOpr == ">") {
            return leftHandSide > rightHandSide;
        }
        if (compareOpr == ">=") {
            return leftHandSide >= rightHandSide;
        }
        if (compareOpr == "==") {
            return leftHandSide == rightHandSide;
        }
        return false;
    }
};

long long getValue(const string& token, const long long currentACC) {
    if (token == "acc") {
        return currentACC;
    }
    return stoll(token);
}

long long resultPart1(istream& input) {
    static const long long piNumber = 2026;
    long long result{piNumber};
    string line;

    
    while (getline(input, line)) {
        if (line.empty()) {
            continue;
        }

        istringstream ss(line);
        string targetACC, eg, leftHandSideStr, mathOp, rightHandSideStr;

        if (!(ss >> targetACC >> eg >> leftHandSideStr >> mathOp >> rightHandSideStr)) {
            continue;
        }

        Condition cond{};
        string ifStr;

        if (ss >> ifStr && ifStr == "if") {
            string conLeftHandSideStr, conRightHandSideStr;
            if (ss >> conLeftHandSideStr >> cond.compareOpr >> conRightHandSideStr) {
                cond.leftHandSide = getValue(conLeftHandSideStr, result);
                cond.rightHandSide = getValue(conRightHandSideStr, result);
                cond.hasCondition = true;
            }
        }

        if (cond.evaluate()) {
            long long leftHandSide = getValue(leftHandSideStr, result);
            long long rightHandSide = getValue(rightHandSideStr, result);

            if (mathOp == "+") {
                result = leftHandSide + rightHandSide;
            } else if (mathOp == "-") {
                result = leftHandSide - rightHandSide;
            }
        }
    }
    

    return result;
}

int main() {
    string filename = "data.txt";
    ifstream fileRead(filename);

    if (!fileRead.is_open()) {
        cerr << "Error opening file " << filename<< "!" << std::endl;
        return 1;
    }

    long long result = resultPart1(fileRead);
    fileRead.close();

    string testInput = R"(acc = acc + 48 if acc < 460
acc = 1538 - acc
acc = 2109 - acc if acc > 1055
acc = acc + 513
acc = acc + -8 if acc > 1554
acc = 3937 - acc
acc = 4773 - acc if acc > 2385
acc = acc + 1 if acc > 2380
acc = 4765 - acc if acc < 2382
acc = acc + -1 if acc < 2384
acc = 4769 - acc if acc < 2385
acc = acc + -359)";

    istringstream testStream(testInput);

    cout << endl;
    long long testResult = resultPart1(testStream);
    long long testExpected{3545};

    cout << endl << "*************************result part1************************" << endl;
    if (testResult == testExpected) {
        cout << "OK (" << testResult << ", " <<testExpected << ")" << endl;
    } else {
        cout << "FAIL (expected (" << testExpected << "), result (" << testResult << ")" << endl;
    }

    // long long result = resultPart1(testStream);
    long long expected{8705065};

    if (result == expected) {
        cout << "OK (" << result << ", " <<expected << ")" << endl;
    } else {
        cout << "FAIL (expected (" << expected << "), result (" << result << ")" << endl;
    }

    return 0;
}
