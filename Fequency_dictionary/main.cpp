#include <iostream>
#include <fstream>
#include <map>
#include <string>

using namespace std;

bool isSymbol(char symbol)
{
    return symbol == '.' || symbol == ',' || symbol == '!' || symbol == '?' ||
        symbol == ';' || symbol == ':' || symbol == '"' || symbol == '(' ||
        symbol == ')' || symbol == '[' || symbol == ']' || symbol == '{' ||
        symbol == '}' || symbol == '<' || symbol == '>';
}

string clearWord(string word)
{
    while (!word.empty() && isSymbol(word[0])) {
        word.erase(0, 1);
    }

    while (!word.empty() && isSymbol(word[word.length() - 1])) {
        word.erase(word.length() - 1, 1);
    }

    for (int i = 0; i < word.length(); i++) {
        if (word[i] >= 'A' && word[i] <= 'Z') {
            word[i] = word[i] + 32;
        }
    }

    return word;
}

int main()
{
    map<string, int> dictionary;
    string inputFileName;
    string outputFileName;
    string word;

    cout << "Enter input file name: ";
    cin >> inputFileName;

    cout << "Enter output file name: ";
    cin >> outputFileName;

    ifstream inputFile(inputFileName);

    if (!inputFile.is_open()) {
        cout << "Cannot open input file." << endl;
        return 1;
    }

    while (inputFile >> word) {
        word = clearWord(word);

        if (!word.empty()) {
            dictionary[word]++;
        }
    }

    inputFile.close();

    string mostFrequentWord;
    int maxCount = 0;

    for (auto item : dictionary) {
        if (item.second > maxCount) {
            mostFrequentWord = item.first;
            maxCount = item.second;
        }
    }

    cout << endl << "All words:" << endl;
    for (auto item : dictionary) {
        cout << item.first << " - " << item.second << endl;
    }

    cout << endl << "Most frequent word:" << endl;
    if (maxCount > 0) {
        cout << mostFrequentWord << " - " << maxCount << endl;
    } else {
        cout << "No words found." << endl;
    }

    ofstream outputFile(outputFileName);

    if (!outputFile.is_open()) {
        cout << "Cannot open output file." << endl;
        return 1;
    }

    outputFile << "All words:" << endl;
    for (auto item : dictionary) {
        outputFile << item.first << " - " << item.second << endl;
    }

    outputFile << endl << "Most frequent word:" << endl;
    if (maxCount > 0) {
        outputFile << mostFrequentWord << " - " << maxCount << endl;
    } else {
        outputFile << "No words found." << endl;
    }

    outputFile.close();

    cout << endl << "Result was written to file." << endl;

    return 0;
}
