#pragma once
#include "ranking.h"

const int MaxItems = 50; // upper limit on the number of items to be read/stored/used

// give the user a description of the program behaviour
void welcome();

// check a filename is non-empty and contains only valid characters
// return true iff good
bool okfilename(string fname);

// check the user passed one argument, to be used as a filename
bool checkUsage(int numArgs, char *arguments[]);
