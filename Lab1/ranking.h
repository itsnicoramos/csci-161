#pragma once
#include <iostream>
#include <string>
using std::cout;
using std::cin;
using std::cerr;
using std::endl;
using std::string;

const bool DEBUGMODE = false; // used to turn debugging output on/off

// representation of a single item
struct ItemRank {
   int rank;            // positive integer rank
   string description;  // text description of item
};

// load item rankings from the named file, store in rankings,
//    max identifiers limit on number of rankings to be stored
// return number of items stored
int readRankings(string filename, ItemRank rankings[], int maxItems);

// return true iff descript is a valid item description
// (i.e. contains at least one non-whitespace character)
bool validDescription(string descript);

// run a head-to-head matchup
//     - pick distinct pair of items
//     - present user with choice, get valid response
//     - update rankings based on response
// return true iff the matchup is successful
bool runMatchup(ItemRank rankings[], int items);

// write rankings to a file
// return true iff successful
bool writeRankings(string filename, ItemRank rankings[], int numItems);

// calculate and return new rank for X based on current ranks for X and Y
//    and score from X's perspective: 1=X win, 0.5=draw, 0=Y win
// return unchanged RankX in the event of an invalid parameter
int calcNewRank(int RankX, int RankY, float score);


float getChoice(ItemRank X, ItemRank Y);
