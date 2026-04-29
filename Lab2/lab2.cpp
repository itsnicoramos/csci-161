#include<iostream>
#include<string>
#include "lab2.h"
using std::cout;
using std::endl;
using std::cin;
using std::string;
using std::cerr;
using std::getline;

int main(int argc, char *argv[])
{
   welcome(); // program intro for user

   // Check command line usage and get filename from argv
   if (!checkUsage(argc, argv)) {
      cerr << "Program terminated early, unable to proceed\n";
      return 0;
   }
   string filename = argv[1];

   // load the rankings from the named file
   int capacity = StartItems;
   ItemRank *rankings = new ItemRank[capacity];
   int numItems = readRankings(filename, rankings, capacity);
  
   if (numItems == 0) {
      cerr << "No rankings loaded. Program terminated.\n";
      delete [] rankings;
      return 0;
   }

   cout << "Loaded " << numItems << " items from " << filename << endl;

   // run a head-to-head matchup, quit if the matchup is unsuccessful
   if (!runMatchup(rankings, numItems)) {
      cerr << "Program terminated early, rankings file " << filename << " unchanged\n";
      delete [] rankings;
      return 0;
   } 

   // write the updated rankings back to the file
   if (!writeRankings(filename, rankings, numItems)) {
      cerr << "Unable to updated rankings file " << filename << endl;
   }

   delete [] rankings;
   return 0;
}


void welcome()
{
   cout << "Welcome to the Ranking " << endl;
   cout << "Choose your preference and the rankings will be updated." << endl;
   cout << endl;
}

// check a filename is non-empty and contains only valid characters
// return true iff good
bool okfilename(string fname)
{

   //  check for invalid characters 

   if (fname.empty()) {
      cerr << "Error: filename cannot be empty" << endl;
      return false;
   }


   return true;
}

// check the user passed one argument, to be used as a filename

bool checkUsage(int numArgs, char *arguments[])
{
   if (numArgs < 2) {
      cerr << "Error: No filename provided" << endl;
      cerr << "Usage: " << arguments[0] << " <filename>" << endl;
      return false;
   }

   string filename = arguments[1];
   if (!okfilename(filename)) {
      return false;
   }

   return true;
}
