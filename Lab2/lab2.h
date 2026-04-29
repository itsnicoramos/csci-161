#pragma once
#include "ranking.h"

const int StartItems = 10; // starting dynamic array size

void welcome();
bool okfilename(string fname);
bool checkUsage(int numArgs, char *arguments[]);


int getMatchCount();
