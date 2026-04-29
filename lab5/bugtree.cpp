#include "bugtree.h"

void bugtree::prtFile(string file)
{
   printBugs(root, file);
}

void bugtree::prtAll()
{
   printBugs(root, "");
}

void bugtree::prtBug(string name, string desc, string file)
{
   cout << name << "(" << file << "): " << desc;
}

bugtree::bugtree()
{
   root = nullptr;
   numBugs = 0;
}

bugtree::~bugtree()
{
   deallocate(root);
}

bugtree::bug* bugtree::create(string name, string desc, string file)
{
   bug* b = new bug;
   b->name = name;
   b->desc = desc;
   b->file = file;
   b->left = nullptr;
   b->right = nullptr;
   return b;
}

bugtree::bug* bugtree::getByName(string name, bug* b)
{
   if (b == nullptr) {
      return nullptr;
   }

   if (name == b->name) {
      return b;
   }

   if (name < b->name) {
      return getByName(name, b->left);
   }

   return getByName(name, b->right);
}

void bugtree::deallocate(bug* &b)
{
   if (b == nullptr) {
      return;
   }

   deallocate(b->left);
   deallocate(b->right);
   delete b;
   b = nullptr;
   numBugs--;
}

void bugtree::printBugs(bug* b, string file)
{
   if (b == nullptr) {
      return;
   }

   printBugs(b->left, file);

   if (file == "" || b->file == file) {
      cout << "   ";
      prtBug(b->name, b->desc, b->file);
      cout << endl;
   }

   printBugs(b->right, file);
}

bool bugtree::insert(string name, string desc, string file, bug* &b)
{
   if (b == nullptr) {
      b = create(name, desc, file);
      numBugs++;
      return true;
   }

   if (name == b->name) {
      return false;
   }

   if (name < b->name) {
      return insert(name, desc, file, b->left);
   }

   return insert(name, desc, file, b->right);
}

bool bugtree::insert(string name, string desc, string file)
{
   return insert(name, desc, file, root);
}

bool bugtree::lookup(string name, string &desc, string &file)
{
   bug* b = getByName(name, root);
   if (b) {
      desc = b->desc;
      file = b->file;
      return true;
   }
   return false;
}
