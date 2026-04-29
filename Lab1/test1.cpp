#include <iostream>
#include <string>
#include "test1.h"

using std::cout;
using std::cin;
using std::endl;
using std::string;
using std::getline;


int main() {
    int choice;

    cout << "=== Function Tester ===" << endl;
    cout << "1. Test validDescription()" << endl;
    cout << "2. Test calcNewRank()" << endl;
    cout << "3. Test readRankings()" << endl;
    cout << "4. Run all automated tests" << endl;
    cout << "Enter your choice: ";
    cin >> choice;
    cin.ignore();

    if (choice == 1) {
        string description;
        cout << "Enter a description to validate: ";
        getline(cin, description);

        bool result = validDescription(description);
        cout << "Result: " << (result ? "VALID" : "INVALID") << endl;
    }
    else if (choice == 2) {
        int rankX, rankY;
        float score;

        cout << "Enter RankX (positive integer): ";
        cin >> rankX;
        cout << "Enter RankY (positive integer): ";
        cin >> rankY;
        cout << "Enter score (1.0=X wins, 0.5=draw, 0.0=Y wins): ";
        cin >> score;

        int newRank = calcNewRank(rankX, rankY, score);
        cout << "New rank for X: " << newRank << endl;
    }
    else if (choice == 3) {
        string filename;
        cout << "Enter filename to read rankings from: ";
        getline(cin, filename);

        ItemRank rankings[10];
        int count = readRankings(filename, rankings, 10);

        cout << "Number of items read: " << count << endl;
        for (int i = 0; i < count; i++) {
            cout << "  " << rankings[i].description << " - Rank: " << rankings[i].rank << endl;
        }
    }
    else if (choice == 4) {
        runValidDescriptionTests();
        runCalcNewRankTests();
        runReadRankingsTests();
        cout << "All tests completed!" << endl;
    }
    else {
        cout << "Invalid choice." << endl;
    }

    return 0;
}

void runValidDescriptionTests() {
    cout << "=== Testing validDescription() ===" << endl;
    int passed = 0;
    int total = 0;


    total++;
    if (validDescription("Pizza") == true) {
        cout << "PASS: Normal string 'Pizza'" << endl;
        passed++;
    } else {
        cout << "FAIL: Normal string 'Pizza' should be valid" << endl;
    }


    total++;
    if (validDescription("") == false) {
        cout << "PASS: Empty string" << endl;
        passed++;
    } else {
        cout << "FAIL: Empty string should be invalid" << endl;
    }


    total++;
    if (validDescription(" ") == false) {
        cout << "PASS: Whitespace-only string" << endl;
        passed++;
    } else {
        cout << "FAIL: Whitespace-only string should be invalid" << endl;
    }


    total++;
    if (validDescription(" Tacos ") == true) {
        cout << "PASS: String with surrounding whitespace" << endl;
        passed++;
    } else {
        cout << "FAIL: 'Tacos ' should be valid" << endl;
    }


    total++;
    if (validDescription("\t\t") == false) {
        cout << "PASS: Tab-only string" << endl;
        passed++;
    } else {
        cout << "FAIL: Tab-only string should be invalid" << endl;
    }


    total++;
    if (validDescription("A") == true) {
        cout << "PASS: Single character" << endl;
        passed++;
    } else {
        cout << "FAIL: Single character should be valid" << endl;
    }

    cout << "validDescription: " << passed << "/" << total << " tests passed\n" << endl;
}


void runCalcNewRankTests() {
    cout << "=== Testing calcNewRank() ===" << endl;
    int passed = 0;
    int total = 0;


    total++;
    int result = calcNewRank(1500, 1500, 1.0);
    if (result > 1500) {
        cout << "PASS: Equal ranks, X wins  rank increased to " << result << endl;
        passed++;
    } else {
        cout << "FAIL: Equal ranks, X wins  expected increase, got " << result << endl;
    }


    total++;
    result = calcNewRank(1500, 1500, 0.0);
    if (result < 1500) {
        cout << "PASS: Equal ranks, X loses rank decreased to " << result << endl;
        passed++;
    } else {
        cout << "FAIL: Equal ranks, X loses expected decrease, got " << result << endl;
    }


    total++;
    result = calcNewRank(1500, 1500, 0.5);
    if (result == 1500) {
        cout << "PASS: Equal ranks, draw  rank unchanged at " << result << endl;
        passed++;
    } else {
        cout << "FAIL: Equal ranks, draw  expected 1500, got " << result << endl;
    }


    total++;
    result = calcNewRank(-100, 1500, 1.0);
    if (result == -100) {
        cout << "PASS: Invalid negative RankX returns unchanged" << endl;
        passed++;
    } else {
        cout << "FAIL: Invalid negative RankX should return -100, got " << result << endl;
    }


    total++;
    result = calcNewRank(1500, -100, 1.0);
    if (result == 1500) {
        cout << "PASS: Invalid negative RankY returns unchanged RankX" << endl;
        passed++;
    } else {
        cout << "FAIL: Invalid negative RankY should return 1500, got " << result << endl;
    }


    total++;
    result = calcNewRank(1500, 1500, -0.5);
    if (result == 1500) {
        cout << "PASS: Invalid negative score returns unchanged" << endl;
        passed++;
    } else {
        cout << "FAIL: Invalid negative score should return 1500, got " << result << endl;
    }


    total++;
    result = calcNewRank(1500, 1500, 1.5);
    if (result == 1500) {
        cout << "PASS: Invalid score > 1 returns unchanged" << endl;
        passed++;
    } else {
        cout << "FAIL: Invalid score > 1 should return 1500, got " << result << endl;
    }


    total++;
    int highBeatsLow = calcNewRank(1800, 1200, 1.0);
    int equalWin = calcNewRank(1500, 1500, 1.0);
    if (highBeatsLow - 1800 < equalWin - 1500) {
        cout << "PASS: Favorite winning gains less than equal matchup" << endl;
        passed++;
    } else {
        cout << "FAIL: Expected smaller gain for favorite winning" << endl;
    }


    total++;
    result = calcNewRank(1, 2000, 0.0);
    if (result >= 1) {
        cout << "PASS: Rank stays at minimum 1, got " << result << endl;
        passed++;
    } else {
        cout << "FAIL: Rank should not go below 1, got " << result << endl;
    }

    cout << "calcNewRank: " << passed << "/" << total << " tests passed\n" << endl;
}


void runReadRankingsTests() {
    cout << "=== Testing readRankings() ===" << endl;
    cout << "Note: Create test files to run these tests" << endl;

    ItemRank rankings[10];
    int count;

    count = readRankings("nonexistent_file.txt", rankings, 10);
    if (count == 0) {
        cout << "PASS: Non-existent file returns 0" << endl;
    } else {
        cout << "FAIL: Non-existent file should return 0" << endl;
    }

    cout << "readRankings: manual verification needed with test files\n" << endl;
}
