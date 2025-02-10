/**
 * How to use
 * root -l -q mergeTree.C'("file1.root","file2.root","particleLevel")'
 *
 */
#include <string>
#include "TFile.h"

/**
 * @brief 
 * 
 * @param filename_1  tree will be added in this file.
 * @param filename_2  tree will be read from this file and will be added to filename_1
 * @param treeToMerge  name of the tree
 * Lets say you have filename_1 with all the trees and missing particleLevel tree. now
 * you want to read this particleLevel tree fro other file (filename_2) and attach this
 * to filename_1
 * 
 * General idea:
 *   - read from tree from one file
 *   - clone tree to a tree object
 *   - write this cloned tree to file1
 */
void mergeTree(std::string filename_1, std::string filename_2, std::string treeToMerge){ // tree will be merged to filename_1

  std::string file_name_1=filename_1.c_str();
  std::string file_name_2=filename_2.c_str();
  TFile *file_2 = new TFile((file_name_2).c_str(),"read");
  TTree* tree = (TTree*)file_2->Get(treeToMerge.c_str());
  TFile *file_1 =new TFile((file_name_1).c_str(),"update");
  TTree* tree_cloned = new TTree();
  tree_cloned = tree->CloneTree();

  tree_cloned->Write();
  file_1->Close();
}
