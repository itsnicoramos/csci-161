#include "testb.h"

int main()
{
   debugtree b, b2;

   // I'm assuming you've got your core lab5 code working before attempting
   // to do the bonus lab, so the testing here begins with the assumption
   // that the handful of inserts below all work
   cout << "==== INITIAL TREE STRUCTURE ====" << endl;
   b.insert("mmm", "inserted 1st", "f6");
   b.insert("hhh", "inserted 2nd", "f4");
   b.insert("ddd", "inserted 3rd", "f1");
   b.insert("fff", "inserted 4th", "f3");
   b.insert("sss", "inserted 5th", "f7");
   b.insert("jjj", "inserted 6th", "f5");
   b.insert("vvv", "inserted 7th", "f10");
   b.insert("zzz", "inserted 8th", "f11");
   b.insert("eee", "inserted 9th", "f2");
   b.insert("uuu", "inserted 10th", "f9");
   b.insert("ttt", "inserted 11th", "f8");
   b.prtAll();

   /* theoretically, tree structure should now be
    *                mmm
    *              /     \ 
    *          hhh         sss
    *         /   \           \ 
    *      ddd    jjj          vvv
    *         \               /   \ 
    *          fff          uuu    zzz
    *         /            /
    *       eee          ttt
    *
    * and the print order should be
    *     ddd, eee, fff, hhh, jjj, mmm, sss, ttt, uuu, vvv, zzz
    */


   cout << "\nCHECK #1: assigning b to b2, checking b2" << endl;
   b2 = b;
   b2.showRoot();
   int errs = b2.checkStructure();
   if (errs) {
      cerr << "Errors (" << errs << ") detected!" << endl;
   } else {
      cout << "Structure looks ok" << endl;
   }
   b2.prtAll();

   cout << "\nCHECK #2: try removing a node with no children, jjj" << endl;
   if (!b.remove("jjj")) {
      cout << "Error: says remove failed, it should have worked" << endl;
   }
   b.showRoot();
   errs = b.checkStructure();
   if (errs) {
      cerr << "Errors (" << errs << ") detected!" << endl;
   } else {
      cout << "Structure looks ok" << endl;
   }
   b.prtAll();
   /* theoretically, tree structure should now be
    *                mmm
    *              /     \ 
    *          hhh         sss
    *         /               \ 
    *      ddd                 vvv
    *         \               /   \ 
    *          fff          uuu    zzz
    *         /            /
    *       eee          ttt
    *
    * and the print order should be
    *     ddd, eee, fff, hhh, mmm, sss, ttt, uuu, vvv, zzz
    */


   cout << "\nCHECK #3: try removing a node with only a right child, ddd" << endl;
   if (!b.remove("ddd")) {
      cout << "Error: says remove failed, it should have worked" << endl;
   }
   b.showRoot();
   errs = b.checkStructure();
   if (errs) {
      cerr << "Errors (" << errs << ") detected!" << endl;
   } else {
      cout << "Structure looks ok" << endl;
   }
   b.prtAll();
   /* theoretically, tree structure should now be
    *                mmm
    *              /     \ 
    *          hhh         sss
    *         /               \ 
    *      fff                 vvv
    *     /                   /   \ 
    *  eee                  uuu    zzz
    *                      /
    *                    ttt
    *
    * and the print order should be
    *     eee, fff, hhh, mmm, sss, ttt, uuu, vvv, zzz
    */

   cout << "\nCHECK #4: try removing a node with two children, root mmm" << endl;
   if (!b.remove("mmm")) {
      cout << "Error: says remove failed, it should have worked" << endl;
   }
   b.showRoot();
   errs = b.checkStructure();
   if (errs) {
      cerr << "Errors (" << errs << ") detected!" << endl;
   } else {
      cout << "Structure looks ok" << endl;
   }
   b.prtAll();
   /* theoretically, tree structure should now be
    *                sss
    *              /    \
    *          hhh       vvv
    *         /         /   \
    *      fff       uuu     zzz
    *     /         /
    *  eee       ttt
    *
    * and the print order should be
    *     eee, fff, hhh, sss, ttt, uuu, vvv, zzz
    */

   cout << "\nCHECK #5: try removing a node with only a left child, hhh" << endl;
   if (!b.remove("hhh")) {
      cout << "Error: says remove failed, it should have worked" << endl;
   }
   b.showRoot();
   errs = b.checkStructure();
   if (errs) {
      cerr << "Errors (" << errs << ") detected!" << endl;
   } else {
      cout << "Structure looks ok" << endl;
   }
   b.prtAll();
   /* theoretically, tree structure should now be
    *                ttt
    *              /     \ 
    *          fff         sss
    *         /               \ 
    *      eee                 vvv
    *                         /   \ 
    *                       uuu    zzz
    *
    * and the print order should be
    *     eee, fff, sss, ttt, uuu, vvv, zzz
    */

   cout << "\nNow just destructors" << endl;
}

void debugtree::showRoot()
{
   if (root) {
      cout << "Root node  is: ";
      prtBug(root->name, root->desc, root->file);
      cout << endl;
   } else {
      cout << "Root is null" << endl;
   }
}

int debugtree::countNodes(bug* t)
{
   if (t) {
      return (countNodes(t->left) + countNodes(t->right) + 1);
   } else {
      return 0;
   }
}

// checks all nodes have non-empty strings,
//     names of nodes in subtrees are >=minname and < maxname,
//     and for root node only (minname == maxname == "")
//         also checks if numBugs == CountNodes(root)
// returns number of errors found
int debugtree::checkStructure(bug* n, string minname, string maxname)
{
   // no errors in an empty true
   if (n == nullptr) {
      return 0;
   }

   int numErrors = 0; // counts total errors found

   // if n is the root then check numBugs vs CountNodes
   if ((minname == "") && (maxname == "")) {
      int count = countNodes(root);
      if (count != numBugs) {
         numErrors++;
         cerr << "Error: numBugs (" << numBugs << ") != count of nodes (";
         cerr << count << ")" << endl;
      }
   }

   // check this node's name is >=  minname and < maxname ("" indicates no current min/max)
   if ((minname != "") && (n->name < minname)) {
      cerr << "Error: bug name " << n->name << " < " << minname;
      cerr << ", appears to be in wrong subtree" << endl;
      numErrors++;
   }
   if ((maxname != "") && (n->name >= maxname)) {
      cerr << "Error: bug name " << n->name << " >= " << maxname;
      cerr << ", appears to be in wrong subtree" << endl;
      numErrors++;
   }

   // check left subtree, all it's names must be >= minname and < this node's name
   numErrors += checkStructure(n->left, minname, n->name);

   // check right subtree, all it's names must be >= this node's name and < maxname
   numErrors += checkStructure(n->right, n->name, maxname);

   return numErrors;
}
