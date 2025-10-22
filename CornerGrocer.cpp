#include <iostream>   // For input and output on the console
#include <fstream>    // For reaading from and writing to files
#include <map>        // For std::map which stores item -> count pairs
#include <string>     // For std::string
#include <cctype>     // For tolowerr
#include <limits>     // For numeric limits i used in input cleanup

using namespace std;


// this is a helper func to lowercase so we dont worry about caps chars edge case
string toLowercase(string s) {
    for (size_t i = 0; i < s.size(); ++i) {
        // static_cast to avoid signed/unsigned char issues with tolower
        s[i] = static_cast<char>(tolower(static_cast<unsigned char>(s[i])));
    }
    return s;
}


// this is to read the input file line by line to build the freq map
map<string, int> loadData(const string& fileName) {
    map<string, int> freq;            // we will store item -> count
    ifstream inFile(fileName);        // we to open the file for reeading

    if (!inFile.is_open()) {          // edge case hanfling so if the file failed to open
        cout << "Error: Could not open input file: " << fileName << endl;
        return freq;                  
    }

    string line;                      //we'll read one line at a time
    while (getline(inFile, line)) {   // toread until the end of the file
        if (line.size() == 0) {
            continue;                 // Skip empty lines
        }
        string item = toLowercase(line); // lowercase to count it consistently
        freq[item] = freq[item] + 1;     // Increase the count for this item
    }

    inFile.close();                   // always close files when done
    return freq;                    
}


// this will create the frequency.data to store the item count
void writeBackup(const map<string, int>& freq) {
    ofstream outFile("frequency.dat");   //create or overrwrite frequency.dat

    if (!outFile.is_open()) {            // edge case for if file couldn't be created
        cout << "Error: Could not create frequency.dat" << endl;
        return;                     
    }

    //write each item and its count one per line
    for (auto it = freq.begin(); it != freq.end(); ++it) {
        outFile << it->first << " " << it->second << "\n";
    }

    outFile.close();                     // Close the file when done
}


// This is for us to print all freqs
void printAllFrequencies(const map<string, int>& freq) {
    if (freq.empty()) {
        cout << "No data to display.\n";
        return;
    }

    cout << "\nItem                 Count\n";
    cout << "--------------------------\n";

    // loop thru all items in the map and print them
    for (auto it = freq.begin(); it != freq.end(); ++it) {
        // we willl keep formatting simple for beginners:
        // print item, then somed spaces, then the count.
        string item = it->first;
        int count = it->second;

        //make a simple padded print
        // if item name is short we add spaces so counts line up better.
        cout << item;
        // add spaces up to a basic width so the Count column looks nicer
        if (item.size() < 20) {
            for (size_t s = 0; s < 20 - item.size(); ++s) {
                cout << " ";
            }
        }
        cout << count << endl;
    }
}


// This func is to prnt the histogarm
void printHistogram(const map<string, int>& freq) {
    if (freq.empty()) {
        cout << "No data to display.\n";
        return;
    }

    cout << "\nHistogram (each * = 1):\n";
    // for each item, we'll print the item name then that many asterrisks
    for (auto it = freq.begin(); it != freq.end(); ++it) {
        string item = it->first;
        int count = it->second;

        // print the item name
        cout << item;

        // Add a space gap so stars don't touch the name
        cout << " ";

        // print "count" number of asterisks
        for (int i = 0; i < count; ++i) {
            cout << "*";
        }
        cout << endl;
    }
}


// this will return the freq of specific item typed by user
int getItemCount(const map<string, int>& freq, const string& userItem) {
    string key = toLowercase(userItem);     // match the key style used in the map
    auto found = freq.find(key);            // we'll find the item in the map

    if (found == freq.end()) {
        return 0;                           // not found means 0 times
    }
    else {
        return found->second;               // return the stored count
    }
}


// This func will display the menu to the user and gets a number
int showMenuAndGetChoice() {
    cout << "\n========== Corner Grocer ==========\n";
    cout << "1. Search item freqquency\n";
    cout << "2. Print all item frequencies\n";
    cout << "3. Print histogram\n";
    cout << "4. Exit\n";
    cout << "Select an option (1-4): ";

    int choice;
    if (!(cin >> choice)) {
        // if user typed something that is NaN, we clear the error and flush the bad input
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return -1; //we use -1 to mean "invalid"
    }

    // after reading the number, remove any extra characters on the same line
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return choice;
}


// This is our main file to start our program
int main() {
    const string INPUT_FILE = "CS210_Project_Three_Input_File.txt";

    // Read data from the input file and build the freq map
    map<string, int> frequencies = loadData(INPUT_FILE);

    // edge case iff loading failed (file missing or empty)
    if (frequencies.empty()) {
        cout << "No items were loaded. Make sure the input file exists and has items.\n";
        return 1; 
    }

    // then create the backup file immediately
    writeBackup(frequencies);

    // keep showing the menu until the user chooses 4 (which is to Exit).
    while (true) {
        int choice = showMenuAndGetChoice();

        if (choice == -1) {
            // if thhe user typed something that wasn't a number
            cout << "Invalid input. Please enter a number from 1 to 4\n";
            continue;
        }

        if (choice == 1) { //option 1
            // ask the user for an item name and show its count
            cout << "Enter item name to search: ";
            string userItem;
            getline(cin, userItem);

            if (userItem.size() == 0) {
                cout << "Item name cannot be empty\n";
                continue;
            }

            int count = getItemCount(frequencies, userItem);
            cout << userItem << " " << count << endl;
        }
        else if (choice == 2) { //option 2
            printAllFrequencies(frequencies);
        }
        else if (choice == 3) { //option 3
            printHistogram(frequencies);
        }
        else if (choice == 4) { //option 4
            cout << "Goodbye.\n";
            return 0; // Exit 
        }
        else {
            // If the user typed a number that is not 1,2,3, or 4
            cout << "Please select 1, 2, 3, or 4.\n";
        }
    }
}
