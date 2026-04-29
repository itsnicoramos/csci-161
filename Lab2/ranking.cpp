#include "ranking.h"
#include <fstream>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <cctype>

using std::ifstream;
using std::ofstream;
using std::getline;

// double array capacity and copy existing items
void resizeArray(ItemRank *&rankings, int items, int &capacity)
{
   int newCapacity = capacity * 2;

   ItemRank *bigger = new ItemRank[newCapacity];

   for (int i = 0; i < items; i++) {
      bigger[i] = rankings[i];
   }

   delete [] rankings;
   rankings = bigger;
   capacity = newCapacity;
}

bool validDescription(string descript)
{
   for (int i = 0; i < static_cast<int>(descript.length()); i++) {
      if (!isspace(descript[i])) {
         return true;
      }
   }

   return false;
}

int readRankings(string filename, ItemRank *&rankings, int &capacity)
{
   int numItems = 0;

   ifstream rfile;
   rfile.open(filename);

   if (!rfile.is_open()) {
      cerr << "Error: unable to open file " << filename << " for reading" << endl;
      return 0;
   }

   if (capacity < 1 || rankings == nullptr) {
      cerr << "Error: invalid rankings array/capacity" << endl;
      rfile.close();
      return 0;
   }

   string line;
   while (getline(rfile, line)) {
      int spacePos = -1;
      for (int i = 0; i < static_cast<int>(line.length()); i++) {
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
      }
      else {
         rankStr = line.substr(0, spacePos);
         description = line.substr(spacePos);
      }

      bool validRank = true;
      int rankValue = 0;

      if (rankStr.empty()) {
         validRank = false;
      }
      else {
         for (int i = 0; i < static_cast<int>(rankStr.length()); i++) {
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

      if (numItems == capacity) {
         resizeArray(rankings, numItems, capacity);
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
      }
      else if (response == "s" || response == "S") {
         return 0.0;
      }
      else if (response == "d" || response == "D") {
         return 0.5;
      }
      else {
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

     bool seeded = false;
   if (!seeded) {
      srand(time(0));
      seeded = true;
   }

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

int partitionRankings(ItemRank rankings[], int low, int high)
{
   int pivot = rankings[high].rank;
   int i = low - 1;

   for (int j = low; j < high; j++) {
      if (rankings[j].rank <= pivot) {
         i++;

         ItemRank temp = rankings[i];
         rankings[i] = rankings[j];
         rankings[j] = temp;
      }
   }

   ItemRank temp = rankings[i + 1];
   rankings[i + 1] = rankings[high];
   rankings[high] = temp;

   return i + 1;
}

void quickSortRankings(ItemRank rankings[], int low, int high)
{
   if (low < high) {
      int pivotIndex = partitionRankings(rankings, low, high);
      quickSortRankings(rankings, low, pivotIndex - 1);
      quickSortRankings(rankings, pivotIndex + 1, high);
   }
}

void sortRankings(ItemRank rankings[], int numItems)
{
   if (numItems <= 1) {
      return;
   }

   quickSortRankings(rankings, 0, numItems - 1);
}

bool writeRankings(string filename, ItemRank rankings[], int numItems)
{
   sortRankings(rankings, numItems);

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
