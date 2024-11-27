/**
 * How to use
 * root -l -q renameTree.C'("file.root", "tree")'
 *
 *
 */
#include <string>
#include "TFile.h"
void renameTree(std::string filename_read,std::string filename_write, std::string tree_to_rename, std::string new_tree_name){
  TString m_tree_to_rename=tree_to_rename.c_str();
  TString m_new_tree_name=new_tree_name.c_str();
  TFile *m_file_read=new TFile((filename_read).c_str(),"read");
  TTree* tree_read = (TTree*)m_file_read->Get(m_tree_to_rename);
  TFile *m_file_write=new TFile((filename_write).c_str(),"recreate");
  TTree* tree_read_clone = new TTree();
  tree_read_clone = tree_read->CloneTree();
  tree_read_clone->SetName(m_new_tree_name);
  tree_read_clone->Write();
  
  m_file_write->Close();
}