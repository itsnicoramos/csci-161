#include "ranking.h"
#include <iostream>
#include <string>
#include <fstream>
#include <cstdlib>
#include <ctime>
using std::cout;
using std::cin;
using std::cerr;
using std::endl;
using std::string;
using std::ifstream;
using std::ofstream;

void initList(ItemList &rankings) {
   rankings.front = nullptr;
   rankings.back  = nullptr;
   rankings.size  = 0;
}

// deallocate
void deallocate(ItemList &rankings) {
   ItemRank* curr = rankings.front;
   while (curr != nullptr) {
      ItemRank* next = curr->next;
      delete curr;
      curr = next;
   }
   initList(rankings);
}

// insertBack
bool insertBack(ItemList &rankings, ItemRank* item) {
   if (item == nullptr) {
      return false;
   }

   item->next = nullptr;
   item->prev = rankings.back;

   if (rankings.back != nullptr) {
      rankings.back->next = item;
   } else {
      rankings.front = item; 
   }
   rankings.back = item;
   rankings.size++;
   return true;
}

// removeFront
ItemRank* removeFront(ItemList &rankings) {
   if (rankings.front == nullptr) {
      return nullptr;
   }

   ItemRank* item  = rankings.front;
   rankings.front  = item->next;

   if (rankings.front != nullptr) {
      rankings.front->prev = nullptr;
   } else {
      rankings.back = nullptr; // list is now empty
   }

   item->next = nullptr;
   item->prev = nullptr;
   rankings.size--;
   return item;
}

ItemRank* getNthItem(ItemList rankings, int N) {
   if (N < 1 || N > rankings.size) {
      return nullptr;
   }

   ItemRank* curr = rankings.front;
   for (int i = 1; i < N; i++) {
      curr = curr->next;
   }
   return curr;
}

bool validDescription(string descript) {
   for (int i = 0; i < (int)descript.size(); i++) {
      if (descript[i] != ' ' && descript[i] != '\t' && descript[i] != '\r') {
         return true;
      }
   }
   return false;
}

bool readRankings(string filename, ItemList &rankings) {
   ifstream fin(filename);
   if (!fin.is_open()) {
      return false;
   }

   int  rank;
   string description;

   while (fin >> rank) {
      getline(fin, description);

      int start = 0;
      while (start < (int)description.size() &&
             (description[start] == ' ' || description[start] == '\t')) {
         start++;
      }
      description = description.substr(start);

      if (rank > 0 && validDescription(description)) {
         ItemRank* item  = new ItemRank;
         item->rank = rank;
         item->description = description;
         item->next = nullptr;
         item->prev = nullptr;
         insertBack(rankings, item);
      }
   }

   fin.close();
   return (rankings.size > 0);
}

bool writeRankings(string filename, ItemList rankings) {
   ofstream fout(filename);
   if (!fout.is_open()) {
      return false;
   }

   ItemRank* curr = rankings.front;
   while (curr != nullptr) {
      fout << curr->rank << " " << curr->description << "\n";
      curr = curr->next;
   }

   fout.close();
   return true;
}

int calcNewRank(int RankX, int RankY, float score) {
   if (RankX < 1 || RankY < 1) {
      return RankX;
   }
   if (score != 0.0f && score != 0.5f && score != 1.0f) {
      return RankX;
   }

   const int K = 32;
   float expected = (float)RankX / (float)(RankX + RankY);
   int   newRank  = RankX + (int)(K * (score - expected));

   if (newRank < 1) {
      newRank = 1;
   }
   return newRank;
}

float getChoice(ItemRank* X, ItemRank* Y) {
   const int MAX_IGNORE = 1000;
   const char NEWLINE   = '\n';

   cout << "\nWhich do you prefer?" << endl;
   cout << "  1. " << X->description << " (rank: " << X->rank << ")" << endl;
   cout << "  2. " << Y->description << " (rank: " << Y->rank << ")" << endl;
   cout << "  3. Draw" << endl;
   cout << "Enter 1, 2, or 3: ";

   int choice = 0;
   while (!(cin >> choice) || choice < 1 || choice > 3) {
      cin.clear();
      cin.ignore(MAX_IGNORE, NEWLINE);
      cout << "Enter 1, 2, or 3: ";
   }
   cin.ignore(MAX_IGNORE, NEWLINE);

   if (choice == 1) {
      return 1.0f;
   }
   if (choice == 2) {
      return 0.0f;
   }
   return 0.5f;
}

bool runMatchup(ItemList &rankings) {
   if (rankings.size < 2) {
      return false;
   }

   // seed once per program run
    bool seeded = false;
   if (!seeded) {
      srand((unsigned int)time(nullptr));
      seeded = true;
   }

   // pick two distinct 1-based indices
   int idxX = rand() % rankings.size + 1;
   int idxY;
   do {
      idxY = rand() % rankings.size + 1;
   } while (idxY == idxX);

   ItemRank* X = getNthItem(rankings, idxX);
   ItemRank* Y = getNthItem(rankings, idxY);
   if (X == nullptr || Y == nullptr) {
      return false;
   }

   float score = getChoice(X, Y);

   int newRankX = calcNewRank(X->rank, Y->rank, score);
   int newRankY = calcNewRank(Y->rank, X->rank, 1.0f - score);

   X->rank = newRankX;
   Y->rank = newRankY;
   return true;
}

bool merge(ItemList &source1, ItemList &source2, ItemList &destination) {
   initList(destination);

   // interleave: always take the smaller front rank
   while (source1.front != nullptr && source2.front != nullptr) {
      if (source1.front->rank <= source2.front->rank) {
         insertBack(destination, removeFront(source1));
      } else {
         insertBack(destination, removeFront(source2));
      }
   }

   // drain whichever source still has nodes
   while (source1.front != nullptr) {
      insertBack(destination, removeFront(source1));
   }
   while (source2.front != nullptr) {
      insertBack(destination, removeFront(source2));
   }

   return true;
}


void msortRanks(ItemList &rankings) {
   if (rankings.size <= 1) {
      return; // base case 
   }

   ItemList left, right;
   initList(left);
   initList(right);

   int half = rankings.size / 2;

   for (int i = 0; i < half; i++) {
      insertBack(left, removeFront(rankings));
   }
   while (rankings.front != nullptr) {
      insertBack(right, removeFront(rankings));
   }

   // recursively sort each half
   msortRanks(left);
   msortRanks(right);
   // merge sorted halves back into rankings
   merge(left, right, rankings);
}
