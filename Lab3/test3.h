#pragma once
#include "ranking.h"
#include <string>

// caller is responsible for deallocating
void buildList(ItemList &list, int n);

ItemRank* makeNode(int rank, std::string desc);

bool testInitList();
bool testInsertBack();
bool testRemoveFront();
bool testGetNthItem();
bool testValidDescription();
bool testDeallocate();
bool testCalcNewRank();
bool testMerge();
bool testMsortRanks();
