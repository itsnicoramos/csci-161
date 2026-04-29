#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <cstdio>
#include "test2.h"

using std::cout;
using std::cin;
using std::cerr;
using std::endl;
using std::string;
using std::getline;
using std::ofstream;
using std::stringstream;

int readMenuChoice();

int main()
{
   int choice = readMenuChoice();

   if (choice == 1) {
      runValidDescriptionTests();
   }
   else if (choice == 2) {
      runCalcNewRankTests();
   }
   else if (choice == 3) {
      runSortRankingsTests();
   }
   else if (choice == 4) {
      runReadRankingsResizeTests();
   }
   else {
      runValidDescriptionTests();
      runCalcNewRankTests();
      runSortRankingsTests();
      runReadRankingsResizeTests();
      cout << "All tests completed!" << endl;
   }

   return 0;
}

int readMenuChoice()
{
   while (true) {
      cout << "=== Function Tester ===" << endl;
      cout << "1. Test validDescription()" << endl;
      cout << "2. Test calcNewRank()" << endl;
      cout << "3. Test sortRankings()/quicksort" << endl;
      cout << "4. Test readRankings() dynamic resize" << endl;
      cout << "5. Run all automated tests" << endl;
      cout << "Enter your choice: ";

      string line;
      if (!getline(cin, line)) {
         if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
         }
         cerr << "Error: unable to read input, try again" << endl;
         continue;
      }

      int choice;
      char extra;
      stringstream ss(line);
      if ((ss >> choice) && !(ss >> extra) && choice >= 1 && choice <= 5) {
         return choice;
      }

      cerr << "Invalid choice. Enter 1 to 5." << endl;
   }
}

void runValidDescriptionTests()
{
   cout << "=== Testing validDescription() ===" << endl;
   int passed = 0;
   int total = 0;

   total++;
   if (validDescription("Pizza") == true) {
      cout << "PASS: Normal string 'Pizza'" << endl;
      passed++;
   }
   else {
      cout << "FAIL: Normal string 'Pizza' should be valid" << endl;
   }

   total++;
   if (validDescription("") == false) {
      cout << "PASS: Empty string" << endl;
      passed++;
   }
   else {
      cout << "FAIL: Empty string should be invalid" << endl;
   }

   total++;
   if (validDescription("   ") == false) {
      cout << "PASS: Whitespace-only string" << endl;
      passed++;
   }
   else {
      cout << "FAIL: Whitespace-only string should be invalid" << endl;
   }

   total++;
   if (validDescription(" Tacos ") == true) {
      cout << "PASS: String with surrounding whitespace" << endl;
      passed++;
   }
   else {
      cout << "FAIL: ' Tacos ' should be valid" << endl;
   }

   cout << "validDescription: " << passed << "/" << total << " tests passed\n" << endl;
}

void runCalcNewRankTests()
{
   cout << "=== Testing calcNewRank() ===" << endl;
   int passed = 0;
   int total = 0;

   total++;
   int result = calcNewRank(1500, 1500, 1.0);
   if (result > 1500) {
      cout << "PASS: Equal ranks, X wins increases rank" << endl;
      passed++;
   }
   else {
      cout << "FAIL: Equal ranks, X wins expected increase" << endl;
   }

   total++;
   result = calcNewRank(1500, 1500, 0.0);
   if (result < 1500) {
      cout << "PASS: Equal ranks, X loses decreases rank" << endl;
      passed++;
   }
   else {
      cout << "FAIL: Equal ranks, X loses expected decrease" << endl;
   }

   total++;
   result = calcNewRank(1500, 1500, 0.5);
   if (result == 1500) {
      cout << "PASS: Equal ranks, draw leaves rank unchanged" << endl;
      passed++;
   }
   else {
      cout << "FAIL: Equal ranks, draw expected unchanged" << endl;
   }

   total++;
   result = calcNewRank(-100, 1500, 1.0);
   if (result == -100) {
      cout << "PASS: Invalid RankX returns unchanged" << endl;
      passed++;
   }
   else {
      cout << "FAIL: Invalid RankX should return unchanged" << endl;
   }

   total++;
   result = calcNewRank(1500, -100, 1.0);
   if (result == 1500) {
      cout << "PASS: Invalid RankY returns unchanged RankX" << endl;
      passed++;
   }
   else {
      cout << "FAIL: Invalid RankY should return unchanged RankX" << endl;
   }

   cout << "calcNewRank: " << passed << "/" << total << " tests passed\n" << endl;
}

void runSortRankingsTests()
{
   cout << "=== Testing sortRankings()/quicksort ===" << endl;
   int passed = 0;
   int total = 0;

   ItemRank rankings[6];
   rankings[0] = {1500, " A"};
   rankings[1] = {1200, " B"};
   rankings[2] = {1800, " C"};
   rankings[3] = {1200, " D"};
   rankings[4] = {900, " E"};
   rankings[5] = {2100, " F"};

   sortRankings(rankings, 6);

   total++;
   bool ascending = true;
   for (int i = 1; i < 6; i++) {
      if (rankings[i - 1].rank > rankings[i].rank) {
         ascending = false;
      }
   }
   if (ascending) {
      cout << "PASS: Rankings sorted ascending by rank" << endl;
      passed++;
   }
   else {
      cout << "FAIL: Rankings not sorted ascending" << endl;
   }

   total++;
   if (rankings[0].rank == 900 && rankings[5].rank == 2100) {
      cout << "PASS: Lowest/highest ranks placed correctly" << endl;
      passed++;
   }
   else {
      cout << "FAIL: Lowest/highest ranks placed incorrectly" << endl;
   }

   cout << "sortRankings: " << passed << "/" << total << " tests passed\n" << endl;
}

void runReadRankingsResizeTests()
{
   cout << "=== Testing readRankings() dynamic resize ===" << endl;
   int passed = 0;
   int total = 0;

   string filename = "lab2_test_rankings_tmp.txt";
   ofstream wfile(filename);
   for (int i = 1; i <= 25; i++) {
      wfile << (1000 + i) << " Item" << i << endl;
   }
   wfile.close();

   int capacity = 10;
   ItemRank *rankings = new ItemRank[capacity];
   int count = readRankings(filename, rankings, capacity);

   total++;
   if (count == 25) {
      cout << "PASS: Read all 25 items" << endl;
      passed++;
   }
   else {
      cout << "FAIL: Expected 25 items, got " << count << endl;
   }

   total++;
   if (capacity == 40) {
      cout << "PASS: Capacity doubled as expected (10 -> 20 -> 40)" << endl;
      passed++;
   }
   else {
      cout << "FAIL: Expected capacity 40, got " << capacity << endl;
   }

   total++;
   if (count > 0 && rankings[0].rank == 1001 && rankings[24].rank == 1025) {
      cout << "PASS: Parsed rank values are correct" << endl;
      passed++;
   }
   else {
      cout << "FAIL: Parsed rank values incorrect" << endl;
   }

   delete [] rankings;
   std::remove(filename.c_str());

   cout << "readRankings resize: " << passed << "/" << total << " tests passed\n" << endl;
}
