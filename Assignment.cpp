//  This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <algorithm>
#include <random>

using namespace std;

// Holds data about a word
struct Word {
    string name, type, definition;
};

/*************************************************/
// Helper functions (ie. to support the assignment tasks)
/*************************************************/

// Module: string extractType(string S)
// Functionality: Converts type abbreviation to assignment format
// Input: string S - the raw type line read from the dictionary file
// Output: string - formatted type
string extractType(string S) {
    if (S == "v;" || S == "v") return "(v.)";
    if (S == "n;" || S == "n") return "(n.)";
    if (S == "adv;" || S == "adv") return "(adv.)";
    if (S == "adj;" || S == "adj") return "(adj.)";
    if (S == "prep;" || S == "prep") return "(prep.)";
    if (S == "pn;" || S == "pn") return "(pn.)";
    if (S == "n_and_v;" || S == "n_and_v") return "(n.v.)";
    if (S == "misc;" || S == "misc") return "(misc.)";
    return "(unknown.)";
}

// Module: void printWord(Word W)
// Functionality: Prints a word in the required format
// Input: Word W - the word to print
// Output: none
void printWord(Word W) {
    string delimiter = ";  ";
    int index = 0;

    cout << "----\n";
    cout << W.name << " " << W.type << "\n";
    cout << "----\n";

    string def = W.definition;
    while ((index = def.find(delimiter)) != string::npos) {
        cout << "-- " << def.substr(0, index) << ".\n\n";
        def.erase(0, index + delimiter.length());
    }
    cout << "-- " << def << "\n\n";
    cout << "----\n\n";
}

/*************************************************/
// Start of functions for each dictionary task
/*************************************************/

// Module: void loadDictionary(string fileName, vector<Word>& D)
// Functionality: Loads and parses a text file of dictionary words
// Input: fileName - name of dictionary file; D - reference to dictionary vector
// Output: none
void loadDictionary(string fileName, vector<Word>& D) {
    string name, type, definition;
    Word tempWord;

    ifstream dictionaryFile(fileName);
    if (dictionaryFile.is_open()) {
        D.clear(); // Clear existing dictionary entries
        string lineBuffer;

        // Skip the two header lines
        getline(dictionaryFile, lineBuffer);
        getline(dictionaryFile, lineBuffer);

        while (getline(dictionaryFile, lineBuffer)) {
            if (lineBuffer.empty()) break;

            name = lineBuffer;
            if (!name.empty() && name.back() == ';') name.pop_back();

            getline(dictionaryFile, type);
            type = extractType(type);

            getline(dictionaryFile, definition);
            if (!definition.empty() && definition.back() == ';') definition.pop_back();

            getline(dictionaryFile, lineBuffer); // Skip blank line

            tempWord.name = name;
            tempWord.type = type;
            tempWord.definition = definition;

            D.push_back(tempWord);
        }

        dictionaryFile.close();
    }
    else {
        cout << "-- Could not open file! --\n";
    }
}

// Module: void searchDictionary(vector<Word>& D)
// Functionality: Prompts user to search for a word in the dictionary
// Input: vector of Words (D)
// Output: none
void searchDictionary(vector<Word>& D) {
    if (D.empty()) {
        cout << "Error - dictionary empty.\n";
        return;
    }

    string input;
    cout << "Enter word name to search for: >";
    cin >> input;

    transform(input.begin(), input.end(), input.begin(), ::tolower);
    bool found = false;

    for (Word W : D) {
        string wordName = W.name;
        transform(wordName.begin(), wordName.end(), wordName.begin(), ::tolower);

        if (wordName == input) {
            cout << "\n\n Word found!\n\n";
            printWord(W);
            found = true;
            break;
        }
    }

    if (!found) {
        cout << "word not found.\n";
    }
}

// Module: void printRandomDictionaryWord(mt19937& random, vector<Word>& D)
// Functionality: Prints a random word from the dictionary
// Input: random generator and dictionary vector
// Output: none
void printRandomDictionaryWord(mt19937& random, vector<Word>& D) {
    if (D.empty()) {
        cout << "Error - dictionary empty.\n";
        return;
    }

    uniform_int_distribution<int> dist(0, D.size() - 1);
    int randomIndex = dist(random);

    cout << "\n\n Random word\n\n";
    printWord(D[randomIndex]);
}

/*************************************************/
// Main function
/*************************************************/
// Module: int main()
// Functionality: Provides menu interface for the dictionary program
// Input: none
// Output: int - return status
int main() {
    vector<Word> Dictionary;
    string dictionaryFile = "dictionary_2025S1.txt";
    mt19937 random(time(nullptr));
    string choice;

    while (true) {
        cout << "Dictionary has loaded " << Dictionary.size() << " words.\n";
        cout << " 1. Load Dictionary \n";
        cout << " 2. Word Search \n";
        cout << " 3. Random Word \n";
        cout << "Choose task (1-4): ";
        cin >> choice;

        if (choice == "1") {
            loadDictionary(dictionaryFile, Dictionary);
        }
        else if (choice == "2") {
            searchDictionary(Dictionary);
        }
        else if (choice == "3") {
            printRandomDictionaryWord(random, Dictionary);
        }
        else if(choice == "4"){
            break;
        }
        else {
            cout << "Invalid choice.\n";
        }
    }

    return 0;
}
