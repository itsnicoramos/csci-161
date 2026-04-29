#include "test4.h"
#include <cstdio>
#include <fstream>
#include <iostream>
using std::cout;
using std::endl;
using std::ifstream;
using std::ofstream;
using std::string;

class testableBuglist : public buglist {
   public:
      int count() const;
      string frontName() const;
      string backName() const;
      string nextName(string name);
      string prevName(string name);
      bool hasName(string name);
      bool isWellFormed() const;
      bool isSortedByName() const;
};

void runTest(string name, bool result, int &passed, int &total);
string readFileText(string filename);

int main()
{
   cout << "Running tests..." << endl << endl;

   int passed = 0;
   int total = 0;

   runTest("testConstructor", testConstructor(), passed, total);
   runTest("testInsertSorted", testInsertSorted(), passed, total);
   runTest("testDuplicateInsert", testDuplicateInsert(), passed, total);
   runTest("testLookup", testLookup(), passed, total);
   runTest("testRemove", testRemove(), passed, total);
   runTest("testCopyConstructor", testCopyConstructor(), passed, total);
   runTest("testPrintFunctions", testPrintFunctions(), passed, total);

   cout << endl;
   cout << passed << "/" << total << " tests passed." << endl;

   return 0;
}

// Returns the current number of bugs in the list.
int testableBuglist::count() const
{
   return numBugs;
}

// Returns the name at the front of the list or an empty string if the list is empty.
string testableBuglist::frontName() const
{
   if (!front) {
      return "";
   }
   return front->name;
}

// Returns the name at the back of the list or an empty string if the list is empty.
string testableBuglist::backName() const
{
   if (!back) {
      return "";
   }
   return back->name;
}

// Returns the name after the named bug or an empty string if there is no next bug.
string testableBuglist::nextName(string name)
{
   bug* curr = getByName(name);
   if (!curr || !curr->next) {
      return "";
   }
   return curr->next->name;
}

// Returns the name before the named bug or an empty string if there is no previous bug.
string testableBuglist::prevName(string name)
{
   bug* curr = getByName(name);
   if (!curr || !curr->prev) {
      return "";
   }
   return curr->prev->name;
}

// Reports whether a bug with the given name exists in the list.
bool testableBuglist::hasName(string name)
{
   return getByName(name) != nullptr;
}

// Checks that the list links and bug count are internally consistent.
bool testableBuglist::isWellFormed() const
{
   if (numBugs == 0) {
      return front == nullptr && back == nullptr;
   }

   if (!front || !back) {
      return false;
   }

   if (front->prev != nullptr) {
      return false;
   }

   if (back->next != nullptr) {
      return false;
   }

   int seen = 0;
   bug* prevBug = nullptr;
   bug* curr = front;

   while (curr) {
      if (curr->prev != prevBug) {
         return false;
      }
      prevBug = curr;
      curr = curr->next;
      seen++;
   }

   if (prevBug != back) {
      return false;
   }

   return seen == numBugs;
}

// Checks that the bug names stay in sorted order from front to back.
bool testableBuglist::isSortedByName() const
{
   bug* curr = front;
   while (curr && curr->next) {
      if (curr->name > curr->next->name) {
         return false;
      }
      curr = curr->next;
   }
   return true;
}

// Prints the result of one test and updates the running totals.
void runTest(string name, bool result, int &passed, int &total)
{
   total++;
   if (result) {
      passed++;
      cout << "PASS: " << name << endl;
   } else {
      cout << "FAIL: " << name << endl;
   }
}

// Reads the entire contents of a text file into one string.
string readFileText(string filename)
{
   ifstream inFile(filename);
   string contents;
   string line;

   while (getline(inFile, line)) {
      contents += line;
      if (!inFile.eof()) {
         contents += "\n";
      }
   }

   return contents;
}

// Verifies that a newly created buglist starts empty and valid.
bool testConstructor()
{
   testableBuglist list;

   if (list.count() != 0) {
      return false;
   }

   if (!list.isWellFormed()) {
      return false;
   }

   if (list.frontName() != "") {
      return false;
   }

   if (list.backName() != "") {
      return false;
   }

   return true;
}

// Verifies that insert keeps bug names in sorted order.
bool testInsertSorted()
{
   testableBuglist list;

   if (!list.insert("Zulu", "last alphabetically", "z.cpp")) {
      return false;
   }

   if (!list.insert("Alpha", "first alphabetically", "a.cpp")) {
      return false;
   }

   if (!list.insert("Mango", "middle alphabetically", "m.cpp")) {
      return false;
   }

   if (list.count() != 3) {
      return false;
   }

   if (!list.isWellFormed()) {
      return false;
   }

   if (!list.isSortedByName()) {
      return false;
   }

   if (list.frontName() != "Alpha") {
      return false;
   }

   if (list.backName() != "Zulu") {
      return false;
   }

   if (list.nextName("Alpha") != "Mango") {
      return false;
   }

   if (list.prevName("Zulu") != "Mango") {
      return false;
   }

   return true;
}

// Verifies that a duplicate name and file pair is rejected.
bool testDuplicateInsert()
{
   testableBuglist list;

   if (!list.insert("ParserBug", "first report", "parser.cpp")) {
      return false;
   }

   if (list.insert("ParserBug", "duplicate report", "parser.cpp")) {
      return false;
   }

   if (!list.insert("ParserBug", "same name, different file", "scanner.cpp")) {
      return false;
   }

   if (list.count() != 2) {
      return false;
   }

   if (!list.isWellFormed()) {
      return false;
   }

   if (!list.isSortedByName()) {
      return false;
   }

   return true;
}

// Verifies that lookup returns the correct description and file.
bool testLookup()
{
   testableBuglist list;
   string desc;
   string file;

   list.insert("MemoryLeak", "missing delete", "memory.cpp");
   list.insert("NullCheck", "null pointer not checked", "main.cpp");

   if (!list.lookup("MemoryLeak", desc, file)) {
      return false;
   }

   if (desc != "missing delete") {
      return false;
   }

   if (file != "memory.cpp") {
      return false;
   }

   if (list.lookup("NotThere", desc, file)) {
      return false;
   }

   return true;
}

// Verifies that remove works for middle, front, back, and missing bugs.
bool testRemove()
{
   testableBuglist list;

   list.insert("Bravo", "middle item", "b.cpp");
   list.insert("Alpha", "front item", "a.cpp");
   list.insert("Charlie", "back item", "c.cpp");

   if (!list.remove("Bravo")) {
      return false;
   }

   if (list.count() != 2) {
      return false;
   }

   if (!list.isWellFormed()) {
      return false;
   }

   if (list.nextName("Alpha") != "Charlie") {
      return false;
   }

   if (!list.remove("Alpha")) {
      return false;
   }

   if (list.frontName() != "Charlie") {
      return false;
   }

   if (list.backName() != "Charlie") {
      return false;
   }

   if (!list.isWellFormed()) {
      return false;
   }

   if (!list.remove("Charlie")) {
      return false;
   }

   if (list.count() != 0) {
      return false;
   }

   if (!list.isWellFormed()) {
      return false;
   }

   if (list.remove("GhostBug")) {
      return false;
   }

   return true;
}

// Verifies that the copy constructor makes an independent deep copy.
bool testCopyConstructor()
{
   testableBuglist original;
   original.insert("Alpha", "first", "a.cpp");
   original.insert("Charlie", "third", "c.cpp");
   original.insert("Bravo", "second", "b.cpp");

   testableBuglist copy(original);
   string desc;
   string file;

   if (copy.count() != 3) {
      return false;
   }

   if (!copy.isWellFormed()) {
      return false;
   }

   if (!copy.isSortedByName()) {
      return false;
   }

   if (!copy.lookup("Bravo", desc, file)) {
      return false;
   }

   if (desc != "second" || file != "b.cpp") {
      return false;
   }

   original.remove("Alpha");
   original.insert("Delta", "new item", "d.cpp");

   if (!copy.lookup("Alpha", desc, file)) {
      return false;
   }

   if (copy.lookup("Delta", desc, file)) {
      return false;
   }

   return true;
}

// Verifies the exact print format for single, full, and file-filtered output.
bool testPrintFunctions()
{
   testableBuglist list;
   list.insert("Beta", "second bug", "util.cpp");
   list.insert("Alpha", "first bug", "main.cpp");
   list.insert("Gamma", "third bug", "main.cpp");

   string filename = "test4_output.txt";
   ofstream outFile(filename);
   std::streambuf* oldBuffer = cout.rdbuf(outFile.rdbuf());

   list.prtBug("Solo", "one bug", "solo.cpp");
   cout.rdbuf(oldBuffer);
   outFile.close();
   string bugOutput = readFileText(filename);

   outFile.open(filename);
   oldBuffer = cout.rdbuf(outFile.rdbuf());
   list.prtAll();
   cout.rdbuf(oldBuffer);
   outFile.close();
   string allOutput = readFileText(filename);

   outFile.open(filename);
   oldBuffer = cout.rdbuf(outFile.rdbuf());
   list.prtFile("main.cpp");
   cout.rdbuf(oldBuffer);
   outFile.close();
   string fileOutput = readFileText(filename);

   outFile.open(filename);
   oldBuffer = cout.rdbuf(outFile.rdbuf());
   list.prtFile("missing.cpp");
   cout.rdbuf(oldBuffer);
   outFile.close();
   string missingFileOutput = readFileText(filename);

   if (bugOutput != "Solo(solo.cpp): one bug") {
      return false;
   }

   if (allOutput != "   Alpha(main.cpp): first bug\n"
                    "   Beta(util.cpp): second bug\n"
                    "   Gamma(main.cpp): third bug\n") {
      return false;
   }

   if (fileOutput != "   Alpha(main.cpp): first bug\n"
                     "   Gamma(main.cpp): third bug\n") {
      return false;
   }

   if (missingFileOutput != "") {
      return false;
   }

   remove(filename.c_str());
   return true;
}
