#include <iostream>
#include <fstream>
#include <map>
#include <string>
#include <limits>

using namespace std;

// Class used to read, store, search, and display grocery item frequencies
class GroceryTracker {
private:
    map<string, int> itemFrequencies;

public:
    // Reads the input file and counts how many times each item appears
    void LoadData(const string& fileName) {
        ifstream inputFile(fileName);
        string item;

        if (!inputFile.is_open()) {
            cout << "Error: Could not open " << fileName << endl;
            return;
        }

        while (inputFile >> item) {
            itemFrequencies[item]++;
        }

        inputFile.close();
    }

    // Creates frequency.dat automatically as a backup file
    void CreateBackupFile(const string& fileName) {
        ofstream outputFile(fileName);

        if (!outputFile.is_open()) {
            cout << "Error: Could not create " << fileName << endl;
            return;
        }

        for (const auto& pair : itemFrequencies) {
            outputFile << pair.first << " " << pair.second << endl;
        }

        outputFile.close();
    }

    // Menu option one: returns frequency of a specific item
    int GetItemFrequency(const string& item) const {
        auto it = itemFrequencies.find(item);

        if (it != itemFrequencies.end()) {
            return it->second;
        }

        return 0;
    }

    // Menu option two: displays all items with numeric frequencies
    void DisplayAllFrequencies() const {
        cout << endl;
        cout << "Item Purchase Frequencies" << endl;
        cout << "-------------------------" << endl;

        for (const auto& pair : itemFrequencies) {
            cout << pair.first << " " << pair.second << endl;
        }

        cout << endl;
    }

    // Menu option three: displays histogram using asterisks
    void DisplayHistogram() const {
        cout << endl;
        cout << "Item Purchase Histogram" << endl;
        cout << "-----------------------" << endl;

        for (const auto& pair : itemFrequencies) {
            cout << pair.first << " ";

            for (int i = 0; i < pair.second; ++i) {
                cout << "*";
            }

            cout << endl;
        }

        cout << endl;
    }
};

// Displays the program menu
void DisplayMenu() {
    cout << "==================================" << endl;
    cout << "      CORNER GROCER TRACKER       " << endl;
    cout << "==================================" << endl;
    cout << "1. Search for an item" << endl;
    cout << "2. Display all item frequencies" << endl;
    cout << "3. Display item histogram" << endl;
    cout << "4. Exit program" << endl;
    cout << "==================================" << endl;
    cout << "Enter your choice: ";
}

int main() {
    GroceryTracker tracker;
    int menuChoice = 0;
    string searchItem;

    // Loads grocery records when the program begins
    tracker.LoadData("CS210_Project_Three_Input_File.txt");

    // Creates the required backup file without user intervention
    tracker.CreateBackupFile("frequency.dat");

    while (menuChoice != 4) {
        DisplayMenu();

        // Input validation prevents non-numeric menu entries
        if (!(cin >> menuChoice)) {
            cout << endl;
            cout << "Invalid input. Please enter a number from 1 to 4." << endl;
            cout << endl;

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            continue;
        }

        switch (menuChoice) {
        case 1:
            cout << endl;
            cout << "Enter the item you would like to search for: ";
            cin >> searchItem;

            cout << searchItem << " was purchased "
                << tracker.GetItemFrequency(searchItem)
                << " time(s)." << endl;

            cout << endl;
            break;

        case 2:
            tracker.DisplayAllFrequencies();
            break;

        case 3:
            tracker.DisplayHistogram();
            break;

        case 4:
            cout << endl;
            cout << "Thank you for using the Corner Grocer Tracker." << endl;
            break;

        default:
            cout << endl;
            cout << "Invalid selection. Please choose an option from 1 to 4."
                << endl;
            cout << endl;
            break;
        }
    }

    return 0;
}