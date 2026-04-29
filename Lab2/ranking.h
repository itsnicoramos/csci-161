#pragma once
#include <iostream>
#include <string>
using std::cout;
using std::cin;
using std::cerr;
using std::endl;
using std::string;

const bool DEBUGMODE = false;

struct ItemRank {
   int rank;
   string description;
};

// dynamic array  resized 
int readRankings(string filename, ItemRank *&rankings, int &capacity);

bool validDescription(string descript);
bool runMatchup(ItemRank rankings[], int items);
bool writeRankings(string filename, ItemRank rankings[], int numItems);
int calcNewRank(int RankX, int RankY, float score);
float getChoice(ItemRank X, ItemRank Y);


void quickSortRankings(ItemRank rankings[], int low, int high);
int partitionRankings(ItemRank rankings[], int low, int high);

void sortRankings(ItemRank rankings[], int numItems);
