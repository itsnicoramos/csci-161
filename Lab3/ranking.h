#pragma once
#include <string>

const bool DEBUGMODE = false; 

// representation of a single item within a linked list
struct ItemRank {
   int rank;           
   std::string description;  
   ItemRank* next; 
   ItemRank* prev;
};

// representation of a list of items
struct ItemList {
   ItemRank* front; 
   ItemRank* back;  
   int size;        
};
// delete all the allocated items in a list then re-initialize it
void deallocate(ItemList &rankings);

bool readRankings(std::string filename, ItemList &rankings);
// initialize a list as empty
void initList(ItemList &rankings);

bool insertBack(ItemList &rankings, ItemRank* item);

ItemRank* removeFront(ItemList &rankings);

ItemRank* getNthItem(ItemList rankings, int N);

bool validDescription(std::string descript);

bool runMatchup(ItemList &rankings);

bool writeRankings(std::string filename, ItemList rankings);

int calcNewRank(int RankX, int RankY, float score);

float getChoice(ItemRank* X, ItemRank* Y);

bool merge(ItemList &source1, ItemList &source2, ItemList &destination);

void msortRanks(ItemList &rankings);
