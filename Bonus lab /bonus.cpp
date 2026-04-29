#include "bonus.h"
#include <cctype>
#include <iostream>
#include <string>
using std::cout;
using std::cin;
using std::string;


int main()
{
   bugtree bugs1;
   bugtree bugs2;

   help();
   char cmd;
   bool useBugs1 = true;
   do {
      cmd = getCommand();
      processCmd(cmd, bugs1, bugs2, useBugs1);
   } while (cmd != Quit);

}

void help()
{
   cout << "Available commands are:" << endl;
   cout << "   " << Help << " (this menu)" << endl;
   cout << "   " << Quit << " (end program)" << endl;
   cout << "   " << Print << " (print all bugs in current tree)" << endl;
   cout << "   " << File << " (print all current-tree bugs relating to specific file)" << endl;
   cout << "   " << Insert << " (insert new bug into current tree)" << endl;
   cout << "   " << Lookup << " (lookup bug in current tree)" << endl;
   cout << "   " << Remove << " (remove bug from current tree)" << endl;
   cout << "   " << Duplicate << " (copy tree 1 into tree 2)" << endl;
   cout << "   " << Switch << " (switch between working on tree 1 and tree 2)" << endl;
}

char getCommand()
{
   char cmd;
   cout << "\nEnter your next command (from ";
   cout << Help << Quit << Print << File << Insert << Lookup << Remove << Duplicate << Switch;
   cout << ")" << endl;
   cin >> cmd;
   cmd = toupper(cmd);
   switch (cmd) {
      case Help:
      case Quit:
      case Print:
      case File:
      case Insert:
      case Lookup:
      case Remove:
      case Duplicate:
      case Switch:
         return cmd;
      default:
         cout << "Invalid command chosen: " << cmd << ", please try again" << endl;
         return getCommand();
   }
}

void processCmd(char cmd, bugtree &b1, bugtree &b2, bool &useb1)
{
   string name, desc, file, xtraNewline;
   bool found;
   bugtree *activeTree;
   int treeNum;

   if (useb1) {
      activeTree = &b1;
      treeNum = 1;
   } else {
      activeTree = &b2;
      treeNum = 2;
   }

   switch (cmd) {
      case Help:
         help();
         break;

      case Quit:
         cout << "\nBye!\n" << endl;
         break;

      case Print:
         cout << "Contents of tree " << treeNum << ":" << endl;
         activeTree->prtAll();
         cout << endl;
         break;

      case File:
         cout << "Enter the name of the file of interest (no spaces)" << endl;
         cin >> file;
         cout << "Tree " << treeNum << " bugs related to " << file << ":" << endl;
         activeTree->prtFile(file);
         break;

      case Insert:
         cout << "Enter the name of the new bug (no spaces)" << endl;
         cin >> name;
         getline(cin, xtraNewline); // gets rid of leftover newline after name
         cout << "Enter the bug description (one line)" << endl;
         getline(cin, desc);
         cout << "Enter the name of the file containing the bug (no spaces)" << endl;
         cin >> file;
         activeTree->insert(name, desc, file);
         break;

      case Lookup:
         cout << "Enter the name of the bug of interest (no spaces)" << endl;
         cin >> name;
         found = activeTree->lookup(name, desc, file);
         if (!found) {
            cout << "No bug named " << name << " found in tree " << treeNum << endl;
         } else {
            cout << "Found: ";
            activeTree->prtBug(name, desc, file);
            cout << endl;
         }
         break;

      case Remove:
         cout << "Enter the name of the bug to remove (no spaces)" << endl;
         cin >> name;
         found = activeTree->remove(name);
         if (!found) {
            cout << "No bug named " << name << " found in tree " << treeNum << endl;
         } else {
            cout << "Removed bug " << name << " from tree " << treeNum << endl;
         }
         break;

      case Duplicate:
         b2 = b1;
         cout << "Tree 2 is now a duplicate of tree 1" << endl;
         break;

      case Switch:
         useb1 = !useb1;
         if (useb1) {
            cout << "Now using tree 1" << endl;
         } else {
            cout << "Now using tree 2" << endl;
         }
         break;


      default:
         cout << "Invalid command ignored: " << cmd << endl;
   }
}
