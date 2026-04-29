#include "buglist.h"

// allocate, initialize, and return a new bug node
buglist::bug* buglist::create(string name, string desc, string file)
{
   bug* newer = new bug;
   newer->name = name;
   newer->desc = desc;
   newer->file = file;
   newer->next = nullptr;
   newer->prev = nullptr;
   return newer;
}


// find and return the first bug with the given name
// returns nullptr if no such bug exists
buglist::bug* buglist::getByName(string name)
{
   bug* curr = front;

   while (curr != nullptr) {
      if (curr->name == name) {
         return curr;
      }
      curr = curr->next;
   }

   return nullptr;
}


// if bptr is not null, display that bug using the string-based prtBug
void buglist::prtBug(bug* bptr)
{
   if (bptr) {
      prtBug(bptr->name, bptr->desc, bptr->file);
   }
}


// create a new bug and place it at the back of the list
void buglist::insertBack(string name, string desc, string file)
{
   bug* newer = create(name, desc, file);

   if (!front) {
      front = newer;
      back = newer;
   } else {
      newer->prev = back;
      back->next = newer;
      back = newer;
   }

   numBugs++;
}


// display the string fields for the passed bug in the format
// name(file): desc (all one line, no newline/endl at the end)
void buglist::prtBug(string name, string desc, string file)
{
   cout << name << "(" << file << "): " << desc;
}


// generates an empty buglist
buglist::buglist()
{
   front = nullptr;
   back = nullptr;
   numBugs = 0;
}


// initialize this list as a deep copy of the provided list
buglist::buglist(const buglist &b)
{
   front = nullptr;
   back = nullptr;
   numBugs = 0;

   bug* curr = b.front;
   while (curr) {
      insertBack(curr->name, curr->desc, curr->file);
      curr = curr->next;
   }
}


// delete every bug node in the list
buglist::~buglist()
{
   bug* current;

   while (front != nullptr) {
      current = front;
      front = front->next;
      delete current;
   }

   front = nullptr;
   back = nullptr;
   numBugs = 0;
}


// display all bugs in the list, front to back, use prtBug
void buglist::prtAll()
{
   bug* curr = front;

   while (curr) {
      cout << "   ";
      prtBug(curr);
      cout << endl;
      curr = curr->next;
   }
}


// display all bugs tied to the named file, front to back
void buglist::prtFile(string file)
{
   bug* curr = front;

   while (curr) {
      if (curr->file == file) {
         cout << "   ";
         prtBug(curr);
         cout << endl;
      }
      curr = curr->next;
   }
}


// insert a new bug into its sorted position
// duplicate name+file pairs are not allowed
bool buglist::insert(string name, string desc, string file)
{
   bug* curr = front;

   while (curr != nullptr) {
      if (curr->name == name && curr->file == file) {
         return false;
      }
      curr = curr->next;
   }

   bug* newer = create(name, desc, file);

   if (front == nullptr) {
      front = newer;
      back = newer;
      numBugs = 1;
      return true;
   }

   if (name < front->name) {
      newer->next = front;
      front->prev = newer;
      front = newer;
      numBugs++;
      return true;
   }

   if (name >= back->name) {
      newer->prev = back;
      back->next = newer;
      back = newer;
      numBugs++;
      return true;
   }

   bug* after = front;
   while (name > after->name) {
      after = after->next;
   }

   bug* before = after->prev;
   newer->prev = before;
   newer->next = after;
   before->next = newer;
   after->prev = newer;

   numBugs++;
   return true;
}


// look up the first bug with the given name
// if found, copy its desc and file into the output parameters
bool buglist::lookup(string name, string &desc, string &file)
{
   bug* found = getByName(name);

   if (!found) {
      return false;
   }

   desc = found->desc;
   file = found->file;
   return true;
}


// remove the first bug with the given name
bool buglist::remove(string name)
{
   bug* current = getByName(name);

   if (current == nullptr) {
      return false;
   }

   if (front == back) {
      delete current;
      front = nullptr;
      back = nullptr;
   } else if (current == front) {
      front = front->next;
      front->prev = nullptr;
      delete current;
   } else if (current == back) {
      back = back->prev;
      back->next = nullptr;
      delete current;
   } else {
      current->prev->next = current->next;
      current->next->prev = current->prev;
      delete current;
   }

   numBugs--;
   return true;
}
