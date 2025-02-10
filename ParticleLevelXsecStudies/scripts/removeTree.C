/**
 * How to use
 * root -l -q removeTree.C'("file.root", "tree")'
 *
 *
 */
#include <string>
#include "TFile.h"
void removeTree(std::string filename, std::string treeToRemove){

  std::string file_name=filename.c_str();
  TFile *file=new TFile((file_name).c_str(),"update");
  std::string object_to_remove=treeToRemove.c_str();
  //the object can be a tree, a histogram, etc, in this case "test1" is a TTree
  //notice the ";1" which means cycle 1; to remove all cycles do ";*"
  //if your object is not at the top directory, but in a directory in the .root file, called foo
  // you do first
  //file->cd("foo");
  //then continue with the Delete command which is only applied to the current gDirectory
  gDirectory->Delete(object_to_remove.c_str());
  file->Close();
}
