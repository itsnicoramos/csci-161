#include<iostream>
#include<string>
#include "lab1.h"
using std::cout;
using std::endl;
using std::cin;
using std::string;
using std::cerr;
using std::getline;

int main()
{
   welcome(); // program intro for user

   // Get filename from user input
   string filename;
   cout << "Enter the rankings filename: ";
   getline(cin, filename);

   // Check if filename is valid
   if (!okfilename(filename)) {
      cerr << "Program terminated early, unable to proceed\n";
      return 0;
   }

   // load the rankings from the named file
   ItemRank rankings[MaxItems];
   int numItems = readRankings(filename, rankings, MaxItems);

   if (numItems == 0) {
      cerr << "No rankings loaded. Program terminated.\n";
      return 0;
   }

   cout << "Loaded " << numItems << " items from " << filename << endl;

   // run a head-to-head matchup, quit if the matchup is unsuccessful
   if (!runMatchup(rankings, numItems)) {
      cerr << "Program terminated early, rankings file " << filename << " unchanged\n";
      return 0;
   }

   // write the updated rankings back to the file
   if (!writeRankings(filename, rankings, numItems)) {
      cerr << "Unable to updated rankings file " << filename << endl;
   }

   return 0;
}

// give the user a description of the program behaviour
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
