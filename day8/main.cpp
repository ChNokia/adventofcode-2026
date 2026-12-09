#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <cmath>

using namespace std;

struct Parameters
{
    string seed;
    size_t start{};
    size_t length{};
    
};

Parameters readParameters(istream& input) {
    Parameters result;
    string seedToken{"Seed:"};
    string passwordStart{"Password start:"};
    string passwordLength{"Password length:"};

    if (string seed; getline(input, seed)) {
        result.seed = seed.substr(seedToken.size() + 1);

        if (string start; getline(input, start)) {
            result.start = stoll(start.substr(passwordStart.size() + 1));

            if (string length; getline(input, length)) {
                result.length = stoll(length.substr(passwordLength.size() + 1));
            }
        }
    }

    cout << result.seed << " " << result.start << " " << result.length << endl;
    return result;
}

string resultPart1(const Parameters &input) {
    string result;
    
    vector<char> v;
    size_t minSize  = input.start + input.length;

    v.reserve(2 * minSize);
    v.insert(v.end(), input.seed.begin(), input.seed.end());

    for (int i = 1; v.size() < minSize; ++i) {
         auto first = v.begin() + (i - 1);
         auto last = first + i;
         v.insert(v.end(), std::make_reverse_iterator(last), std::make_reverse_iterator(first));
    }

    result = string(v.begin() + input.start - 1, v.begin() + minSize - 1);

    return result;
}

// diff= index -L0(startLength) - Number of generated symbols to our position
// N = (sqrtl(8.0 * diff + 1) + 1) / 2 - The step number at which this symbol appeared
// offset = index - (L0 + (N * (N - 1)) / 2) - Symbol offset within a step block (N)
// idx_new = 2 *(N - 1)- offset Mirror jump back (idx_new)
char calculateCh(const string& seed, long long targetIndex) {
    long long startLength = seed.size();
    
    while (targetIndex >= startLength) {
        long long diff = targetIndex - startLength;
        
        long long root = static_cast<long long>(sqrtl(8.0L * diff + 1.0L));
        long long N = (root + 1) / 2;
        
        long long prevLen = startLength + (N * (N - 1)) / 2;
        long long offset = targetIndex - prevLen;
        
        targetIndex = 2 *(N - 1) - offset;
    }
    
    return seed[targetIndex];
}

string resultPart2(const Parameters& input, const long long offset = 100000000000000) {
    long long newStart = input.start + offset;
    string result;
    result.reserve(input.length);

    for (size_t i = 0; i < input.length; ++i) {
        long long targetIndex = newStart - 1 + i;
        result.push_back(calculateCh(input.seed, targetIndex));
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

    Parameters input = readParameters(fileRead);
    fileRead.close();    

    // cout << endl << "*************************result part1************************" << endl;
    string testInput = R"(Seed: abcde
Password start: 60
Password length: 8)";

    istringstream testStream(testInput);
    Parameters testPath = readParameters(testStream);

    string testResult = resultPart1(testPath);
    string testExpected{"dceacbed"};

    cout << endl << "*************************result part1************************" << endl;
    if (testResult == testExpected) {
        cout << "OK (" << testResult << ", " <<testExpected << ")" << endl;
    } else {
        cout << "FAIL (expected (" << testExpected << "), result (" << testResult << ")" << endl;
    }

    string result = resultPart1(input);
    string expected{"vgqwghpqwmbhpqvq"};

    if (result == expected) {
        cout << "OK (" << result << ", " <<expected << ")" << endl;
    } else {
        cout << "FAIL (expected (" << expected << "), result (" << result << ")" << endl;
    }



    cout << endl << "*************************result part2************************" << endl;

    string testResult2 = resultPart2(testPath, 0);
    string testExpected2{"dceacbed"};

        if (testResult2 == testExpected2) {
        cout << "OK (" << testResult2 << ", " <<testExpected2 << ")" << endl;
    } else {
        cout << "FAIL (expected (" << testExpected2 << "), result (" << testResult2 << ")" << endl;
    }
    string result2 = resultPart2(input);
    string expected2{"mbqpqvgmbhpwqvgm"};

    if (result2 == expected2) {
        cout << "OK (" << result2 << ", " <<expected2 << ")" << endl;
    } else {
        cout << "FAIL (expected (" << expected2 << "), result (" << result2 << ")" << endl;
    }

    return 0;
}
