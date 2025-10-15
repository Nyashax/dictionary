// : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <algorithm>
#include <random>

using namespace std;

// Holds data about a word
struct Word
{
    string name, type, definition;
};

/*************************************************/
// Helper functions (ie. to support the assignment tasks)
/*************************************************/

// Module: void printWord(Word W)
// Functionality: Prints a word to the assignment specification
// Input:
//   Word W : The word to print
// Output: none
// 22/04/2025 - Martin Masek, Edith Cowan University
void printWord(Word W)
{
    string delimiter = ";  "; // this is what separates each definition in a multi-definition word
    int index = 0;

    cout << "----\n";
    cout << W.name << " " << W.type << "\n";
    cout << "----\n";

    // find and split multiple definitions
    // modified from: https://stackoverflow.com/questions/14265581/parse-split-a-string-in-c-using-string-delimiter-standard-c
    string def = W.definition; // make a copy of the definition to cut up
    while ((index = def.find(delimiter)) != string::npos)
    {
        cout << "-- " << def.substr(0, index) << ".\n\n";
        def.erase(0, index + delimiter.length());
    }
    cout << "-- " << def.substr(0, index) << "\n\n";
    cout << "----\n\n";
}

// Module: string extractType(string S)
// Functionality: converts type abbreviation to that specified in assignment
// Input:
//   string S - the raw type line read from the dictionary file
// Output: string - type abbreviation to assignment specifications
// 22/04/2025 - Martin Masek, Edith Cowan University
string extractType(string S)
{
    if (S == "v;")
    {
        return "(v.)";
    }
    if (S == "n;")
    {
        return "(n.)";
    }
    if (S == "adv;")
    {
        return "(adv.)";
    }
    if (S == "adj;")
    {
        return "(adj.)";
    }
    if (S == "prep;")
    {
        return "(prep)";
    }
    if (S == "pn;")
    {
        return "(pn.)";
    }
    if (S == "n_and_v;")
    {
        return "(n.v.)";
    }
    if (S == "misc;")
    {
        return "(misc.)";
    }
    return "(unknown.)";
}


/*************************************************/
// End of helper functions
/*************************************************/


/*************************************************/
// Start of functions for each dictionary task
/*************************************************/

// Module: void loadDictionary(string fileName, vector<Word>& D)
// Functionality: Loads and parses a text file of dictionary words, see 2025S1 CSP2104 Assignment 1 for file structure
// Input:
//   string fileName : name of the dictionary file to use.
//   vector<Word>& D : reference to vector of Words that the dicionary will be read into
// Output: none
// 22/04/2025 - Martin Masek, Edith Cowan University
void loadDictionary(string fileName, vector<Word>& D)
{
    // Based on material in CSP2104 - Workshop 03, 2025S1 (ie. file handling)
    // Note: if you have a Mac or other Unix-like OS the file endings could include an explicit '\n' and 
    // this code may need to be modified to suit
    string name, type, definition;
    Word tempWord;
    
    ifstream dictionaryFile(fileName);
    if (dictionaryFile.is_open())
    {
        D.clear(); // clear the vector from any existing dictionaries.
        string lineBuffer; //hold the current line
        // the file has two lines as a header, use getline to move the file pointer past those
        getline(dictionaryFile, lineBuffer);
        getline(dictionaryFile, lineBuffer);
        while (!dictionaryFile.eof())
        {
            getline(dictionaryFile, lineBuffer); // this should be the name
            if (lineBuffer.size()==0)
            {
                // not a name - break out of the loop
                break;
            }

            name = lineBuffer.substr(0, lineBuffer.size() - 1); // strip trailing semicolon from name
            getline(dictionaryFile, lineBuffer); // this should be the type
            type = extractType(lineBuffer);
            getline(dictionaryFile, lineBuffer); // this should be the definition
            definition = lineBuffer.substr(0, lineBuffer.size() - 1); // strip trailing semicolon from definition

            getline(dictionaryFile, lineBuffer); // this should be the blank line separating words (ignore)

            tempWord.name = name;
            tempWord.type = type;
            tempWord.definition = definition;

            D.push_back(tempWord);
        }
        dictionaryFile.close();
    }
    else
    {
        cout << "-- Could not open file! --\n";
    }
}

// Module: void searchDictionary(vector<Word>& D)
// Functionality: Allows the user to enter a word. If the word is in the dictionary prints its name, type, and definition
// Input:
//   vector<Word>& D : reference to vector of Words to search for the word
// Output: none
// 22/04/2025 - Martin Masek, Edith Cowan University
void searchDictionary(vector<Word>& D)
{
    if (D.size() > 0)
    {
        string query;
        cout << "Enter word name to search for: >";
        cin >> query;
        // convert query to all lower case
        transform(query.begin(), query.end(), query.begin(), ::tolower);

        // search the dictionary
        bool found = 0;
        for (Word W : D)
        {
            if (W.name == query)
            {
                cout << "\n\n---- Word found!\n\n";
                printWord(W);
                found = 1;
            }
        }
        if (!found)
        {
            cout << "word not found.\n";
        }

    }
    else
    {
        cout << "Error - dictionary empty.\n";
    }

}

// Module: void printRandomDictionaryWord(mt19937 random, vector<Word>& D)
// Functionality: Chooses a word from the dictionary at random and prints its name, type and definition
// Input:
//   mt19937 &random : reference to a pre-seeded random number generator
//   vector<Word>& D : reference to vector of Words to choose the word from
// Output: none
// 22/04/2025 - Martin Masek, Edith Cowan University
void printRandomDictionaryWord(mt19937 &random, vector<Word>& D)
{
    if (D.size() > 0)
    {
        int randomIndex = random()% (D.size()-1);
        cout << "\n\n---- Random word\n\n";
        printWord(D.at(randomIndex));
    }
    else
    {
        cout << "Error - dictionary empty.\n";
    }    
    
    // Uncomment if you are curious
    /*
    if (D.size() > RAND_MAX)
    {
        cout << "Thats right, the simple rand() % D.size() wont work as Dictionary dize is much larger than RAND_MAX\n";
    }
    */    

}

/*************************************************/
// End of functions for each dictionary task
/*************************************************/



// Module: int main()
// Functionality: Provides a menu to drive the Dictionary program
// Input: None
// Output: int, 0 on successfull execution, 1 on failure
// 22/04/2025 - Martin Masek, Edith Cowan University
int main()
{
    // vector to store the words from the dictionary file
    vector<Word> Dictionary;
    string dictionaryFile = "dictionary_2025S1.txt";

    // random number generator
    mt19937 random(time(nullptr));

    // the main loop of the application - presents a menu and calls the functions for each task when selected
    string choice;
    while (true)
    {
        cout << "Dictionary of exactly " << Dictionary.size() << " words.\n";
        cout << "------\n";
        cout << "- 1] Load Dictionary ~\n";
        cout << "- 2] Word Search ~\n";
        cout << "- 3] Random Word ~\n";
        cout << "------\n";
        cout << "Choose task (1-3): >";
        cin >> choice;
        if (choice == "1")
        {
            loadDictionary(dictionaryFile, Dictionary);
        }
        else if (choice == "2")
        {
            searchDictionary(Dictionary);
        }
        else if (choice == "3")
        {
            printRandomDictionaryWord(random, Dictionary);
        }
    }


    return 0;
}


