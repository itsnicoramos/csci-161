#include "test3.h"
#include <iostream>
using std::cout;
using std::endl;
using std::string;

int main() {
   cout << "Running tests..." << endl << endl;

   int passed = 0;
   int total  = 0;

   auto run = [&](string name, bool result) {
      total++;
      if (result) {
         passed++;
         cout << "PASS: " << name << endl;
      } else {
         cout << "FAIL: " << name << endl;
      }
   };

   run("testInitList", testInitList());
   run("testInsertBack", testInsertBack());
   run("testRemoveFront", testRemoveFront());
   run("testGetNthItem", testGetNthItem());
   run("testValidDescription", testValidDescription());
   run("testDeallocate", testDeallocate());
   run("testCalcNewRank", testCalcNewRank());
   run("testMerge", testMerge());
   run("testMsortRanks", testMsortRanks());

   cout << endl;
   cout << passed << "/" << total << " tests passed." << endl;

   return 0;
}

// Allocates and returns a single ItemRank node.
ItemRank* makeNode(int rank, string desc) {
   ItemRank* node = new ItemRank;
   node->rank = rank;
   node->description = desc;
   node->next = nullptr;
   node->prev = nullptr;
   return node;
}

// caller is responsible for deallocating
void buildList(ItemList &list, int n) {
   initList(list);
   for (int i = 0; i < n; i++) {
      insertBack(list, makeNode(1000, "Item"));
   }
}

bool testInitList() {
   ItemList list;
   initList(list);

   if (list.front != nullptr) {
      return false;
   } else if (list.back != nullptr) {
      return false;
   } else if (list.size != 0) {
      return false;
   }

   return true;
}

bool testInsertBack() {
   ItemList list;
   initList(list);

   // inserting null should fail and not change the list
   if (insertBack(list, nullptr)) {
      return false;
   } else if (list.size != 0) {
      return false;
   }

   // insert first node
   ItemRank* a = makeNode(100, "Apple");
   if (!insertBack(list, a)) {
      return false;
   } else if (list.size != 1) {
      return false;
   } else if (list.front != a) {
      return false;
   } else if (list.back != a) {
      return false;
   } else if (a->prev != nullptr) {
      return false;
   } else if (a->next != nullptr) {
      return false;
   }

   // insert second node
   ItemRank* b = makeNode(200, "Banana");
   if (!insertBack(list, b)) {
      return false;
   } else if (list.size != 2) {
      return false;
   } else if (list.front != a) {
      return false;
   } else if (list.back != b) {
      return false;
   } else if (a->next != b) {
      return false;
   } else if (b->prev != a) {
      return false;
   } else if (b->next != nullptr) {
      return false;
   }

   deallocate(list);
   return true;
}

bool testRemoveFront() {
   ItemList list;
   initList(list);

   if (removeFront(list) != nullptr) {
      return false;
   }

   // insert two nodes then remove both
   ItemRank* a = makeNode(10, "Alpha");
   ItemRank* b = makeNode(20, "Beta");
   insertBack(list, a);
   insertBack(list, b);

   ItemRank* got = removeFront(list);
   if (got != a) {
      return false;
   } else if (list.size != 1) {
      return false;
   } else if (list.front != b) {
      return false;
   } else if (b->prev != nullptr) {
      return false;
   }
   delete got;

   got = removeFront(list);
   if (got != b) {
      return false;
   } else if (list.size != 0) {
      return false;
   } else if (list.front != nullptr) {
      return false;
   } else if (list.back != nullptr) {
      return false;
   }
   delete got;

   return true;
}

bool testGetNthItem() {
   ItemList list;
   initList(list);

   ItemRank* a = makeNode(10, "A");
   ItemRank* b = makeNode(20, "B");
   ItemRank* c = makeNode(30, "C");
   insertBack(list, a);
   insertBack(list, b);
   insertBack(list, c);

   if (getNthItem(list, 1) != a) {
      deallocate(list);
      return false;
   } else if (getNthItem(list, 2) != b) {
      deallocate(list);
      return false;
   } else if (getNthItem(list, 3) != c) {
      deallocate(list);
      return false;
   } else if (getNthItem(list, 0) != nullptr) {
      deallocate(list);
      return false;
   } else if (getNthItem(list, 4) != nullptr) {
      deallocate(list);
      return false;
   }

   deallocate(list);
   return true;
}

bool testValidDescription() {
   if (!validDescription("hello")) {
      return false;
   } else if (!validDescription("  hi  ")) {
      return false;
   } else if (!validDescription("a")) {
      return false;
   } else if (!validDescription("a")) {
      return false;
   } else if (validDescription("")) {
      return false;
   } else if (validDescription("   ")) {
      return false;
   } else if (validDescription("\t\t")) {
      return false;
   } else if (validDescription("  \t  ")) {
      return false;
   }

   return true;
}

bool testDeallocate() {
   ItemList list;
   buildList(list, 3);

   deallocate(list);

   if (list.front != nullptr) {
      return false;
   } else if (list.back != nullptr) {
      return false;
   } else if (list.size != 0) {
      return false;
   }

   deallocate(list);

   return true;
}

bool testCalcNewRank() {
   if (calcNewRank(0, 100, 1.0f) != 0) {
      return false;
   } else if (calcNewRank(100, 0, 1.0f) != 100) {
      return false;
   } else if (calcNewRank(100, 100, 0.3f) != 100) {
      return false;
   }

   int afterWin = calcNewRank(1000, 1000, 1.0f);
   if (afterWin <= 1000) {
      return false;
   }

   int afterLoss = calcNewRank(1000, 1000, 0.0f);
   if (afterLoss >= 1000) {
      return false;
   }

   int afterDraw = calcNewRank(1000, 1000, 0.5f);
   if (afterDraw != 1000) {
      return false;
   }

   // floor clamp: result must be at least 1
   int floored = calcNewRank(1, 9999, 0.0f);
   if (floored < 1) {
      return false;
   }

   return true;
}

bool testMerge() {
   ItemList src1, src2, dest;
   initList(src1);
   initList(src2);
   initList(dest);

   insertBack(src1, makeNode(10, "A"));
   insertBack(src1, makeNode(30, "C"));
   insertBack(src1, makeNode(50, "E"));
   insertBack(src2, makeNode(20, "B"));
   insertBack(src2, makeNode(40, "D"));
   insertBack(src2, makeNode(60, "F"));

   if (!merge(src1, src2, dest)) {
      return false;
   } else if (src1.size != 0) {
      deallocate(dest);
      return false;
   } else if (src2.size != 0) {
      deallocate(dest);
      return false;
   } else if (dest.size != 6) {
      deallocate(dest);
      return false;
   }

   int expected[] = {10, 20, 30, 40, 50, 60};
   ItemRank* curr = dest.front;
   for (int i = 0; i < 6; i++) {
      if (curr == nullptr) {
         deallocate(dest);
         return false;
      } else if (curr->rank != expected[i]) {
         deallocate(dest);
         return false;
      }
      curr = curr->next;
   }

   deallocate(dest);
   return true;
}

bool testMsortRanks() {
   ItemList list;

   initList(list);
   insertBack(list, makeNode(10, "A"));
   insertBack(list, makeNode(20, "B"));
   insertBack(list, makeNode(30, "C"));
   msortRanks(list);
   if (getNthItem(list, 1)->rank != 10) {
      deallocate(list);
      return false;
   } else if (getNthItem(list, 2)->rank != 20) {
      deallocate(list);
      return false;
   } else if (getNthItem(list, 3)->rank != 30) {
      deallocate(list);
      return false;
   }
   deallocate(list);

   initList(list);
   insertBack(list, makeNode(30, "C"));
   insertBack(list, makeNode(20, "B"));
   insertBack(list, makeNode(10, "A"));
   msortRanks(list);
   if (getNthItem(list, 1)->rank != 10) {
      deallocate(list);
      return false;
   } else if (getNthItem(list, 2)->rank != 20) {
      deallocate(list);
      return false;
   } else if (getNthItem(list, 3)->rank != 30) {
      deallocate(list);
      return false;
   }
   deallocate(list);

   initList(list);
   insertBack(list, makeNode(20, "B"));
   insertBack(list, makeNode(10, "A"));
   insertBack(list, makeNode(20, "B2"));
   insertBack(list, makeNode(5, "Z"));
   msortRanks(list);
   if (list.size != 4) {
      deallocate(list);
      return false;
   } else if (getNthItem(list, 1)->rank != 5) {
      deallocate(list);
      return false;
   } else if (getNthItem(list, 2)->rank != 10) {
      deallocate(list);
      return false;
   } else if (getNthItem(list, 3)->rank != 20) {
      deallocate(list);
      return false;
   } else if (getNthItem(list, 4)->rank != 20) {
      deallocate(list);
      return false;
   }
   deallocate(list);

   initList(list);
   insertBack(list, makeNode(42, "Solo"));
   msortRanks(list);
   if (list.size != 1) {
      deallocate(list);
      return false;
   } else if (getNthItem(list, 1)->rank != 42) {
      deallocate(list);
      return false;
   }
   deallocate(list);

   initList(list);
   msortRanks(list);
   if (list.size != 0) {
      return false;
   }

   return true;
}
