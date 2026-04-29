#include "ranking.h"
#include <fstream>
#include <cmath>
#include <cstdlib>
#include <ctime>

using std::ifstream;
using std::ofstream;
using std::getline;


bool validDescription(string descript)
{

   for (int i = 0; i < descript.length(); i++) {
      if (!isspace(descript[i])) {
         return true;
      }
   }
   return false;
}


int readRankings(string filename, ItemRank rankings[], int maxItems)
{
   int numItems = 0;


   ifstream rfile;
   rfile.open(filename);


   if (!rfile.is_open()) {
      cerr << "Error: unable to open file " << filename << " for reading" << endl;
      return 0;
   }


   string line;
   while (getline(rfile, line) && numItems < maxItems) {

      // Find the first space to separate rank from description
      int spacePos = -1;
      for (int i = 0; i < line.length(); i++) {
         if (isspace(line[i])) {
            spacePos = i;
            break;
         }
      }

      string rankStr;
      string description;

      if (spacePos == -1) {
         rankStr = line;
         description = "";
      } else {
         rankStr = line.substr(0, spacePos);
         description = line.substr(spacePos);
      }


      bool validRank = true;
      int rankValue = 0;

      if (rankStr.empty()) {
         validRank = false;
      } else {
         // Check all characters are digits
         for (int i = 0; i < rankStr.length(); i++) {
            if (!isdigit(rankStr[i])) {
               validRank = false;
               break;
            }
         }
         if (validRank) {
            rankValue = atoi(rankStr.c_str());
            if (rankValue <= 0) {
               validRank = false;
            }
         }
      }

      if (!validRank) {
         cerr << "Error: invalid rank, discarding line" << endl;
         cerr << "   " << line << endl;
         continue;
      }


      if (!validDescription(description)) {
         cerr << "Error: invalid description, discarding line" << endl;
         cerr << "   " << line << endl;
         continue;
      }


      rankings[numItems].rank = rankValue;
      rankings[numItems].description = description;
      numItems++;
   }

   rfile.close();
   return numItems;
}


int calcNewRank(int RankX, int RankY, float score)
{     

   if (RankX <= 0 || RankY <= 0 || score < 0 || score > 1) {
      return RankX;
   }


   float expectedScore = 1.0 / (1.0 + pow(10.0, (RankY - RankX) / 400.0));


   float adjustment = 16.0 * (score - expectedScore);


   int newRank = RankX + (int)adjustment;

   if (newRank < 1) {
      newRank = 1;
   }

   return newRank;
}

// present the user with a choice between items X and Y
// return 1 if they choose X
// 0 if they choose Y
// 0.5 if it's a draw
float getChoice(ItemRank X, ItemRank Y)
{

   while (true) {

      cout << "\nGiven the choice between the following two items:" << endl;
      cout << "   First:  " << X.description << endl;
      cout << "   Second: " << Y.description << endl;
      cout << "please enter F for first, S for second, or D for draw " << endl;


      string response;
      cin >> response;


      if (response == "f" || response == "F") {
         return 1.0;
      } else if (response == "s" || response == "S") {
         return 0.0;
      } else if (response == "d" || response == "D") {
         return 0.5;
      } else {
         cerr << "Error: invalid response, please try again" << endl;
      }
   }
}

bool runMatchup(ItemRank rankings[], int items)
{

   if (items < 2) {
      cerr << "Error: unable to run a head-to-head matchup as there are fewer than two items" << endl;
      return false;
   }


   srand(time(0));


   int index1 = rand() % items;
   int index2;
   do {
      index2 = rand() % items;
   } while (index2 == index1);


   float score = getChoice(rankings[index1], rankings[index2]);


   int newRank1 = calcNewRank(rankings[index1].rank, rankings[index2].rank, score);
   int newRank2 = calcNewRank(rankings[index2].rank, rankings[index1].rank, 1.0 - score);


   rankings[index1].rank = newRank1;
   rankings[index2].rank = newRank2;

   return true;
}

// write rankings to a file
// return true iff successful
bool writeRankings(string filename, ItemRank rankings[], int numItems)
{

   ofstream wfile;
   wfile.open(filename);


   if (!wfile.is_open()) {
      cerr << "Error: unable to open file " << filename << " for writing" << endl;
      return false;
   }


   for (int i = 0; i < numItems; i++) {
      wfile << rankings[i].rank << rankings[i].description << endl;
   }

   wfile.close();

   cout << "\nUpdated rankings written back to file " << filename << endl;
   return true;
}
