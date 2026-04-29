#include <iostream>
#include <string>
#include "lab3.h"
#include "ranking.h"
using std::cout;
using std::cin;
using std::cerr;
using std::endl;
using std::string;

int main(int argc, char* argv[]) {
   welcome(); // always show program intro first

   // quit if the user didn't pass valid arguments
   if (!checkUsage(argc, argv)) {
      cerr << "Program terminated early, unable to proceed\n";
      return 0;
   }

   string filename = argv[1]; 

   // load the rankings from the named file
   ItemList rankings;
   initList(rankings);
   if (!readRankings(filename, rankings)) {
      cerr << "Error: could not load file, ending program" << endl;
      deallocate(rankings);
      return 0;
   }


   int matches = getNumMatches();
   for (int m = 1; m <= matches; m++) {
      if (!runMatchup(rankings)) {
         cerr << "Error: match " << m << " unsuccessful, rankings not updated\n";
      }
   }


   msortRanks(rankings);

   // write the updated rankings back to the file
   if (!writeRankings(filename, rankings)) {
      cerr << "Unable to updated rankings file " << filename << endl;
   }

   deallocate(rankings);
   return 0;
}


bool checkUsage(int argc, char* argv[]) {
   if (argc != 2) {
      cerr << "Usage: " << argv[0] << " <rankings_file>" << endl;
      cerr << "  <rankings_file>  path to a file containing item rankings" << endl;
      return false;
   }
   return true;
}


void welcome() {

   cout << "Item Ranking" << endl;
   cout << "This program loads a list of ranked items," << endl;
   cout << "runs head-to-head matchups between them,"  << endl;
   cout << endl;
}


int getNumMatches() {
   int matches = 0;
   cout << "How many head-to-head matchups would you like to run? ";
   const int MAX_IGNORE = 1000;   
   const char NEWLINE    = '\n';  
   while (!(cin >> matches) || matches < 1) {
      cin.clear();
      cin.ignore(MAX_IGNORE, NEWLINE);
      cout << "Please enter a positive integer: ";
   }
   return matches;
}
