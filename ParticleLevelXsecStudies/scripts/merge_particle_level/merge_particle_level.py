#!/usr/bin/env python

"""
file1 is in which the tree from file2 will be written
I have all the trees (nominal and systematics) with NN information included in file1.root
I want to take the particleLevel tree from file2.root  and attach it to file1.root
"""

import argparse
import ROOT

def delete_tree(tree_name, filename):
  file_ = ROOT.TFile(filename, "update")
  file_.cd()
  file_.Delete(tree_name)
  file_.Close()
  

def merge_tree_from_file2_to_file1(tree, file1, file2):
  file1 = ROOT.TFile(file1, "update")
  file2 = ROOT.TFile(file2)
  file1.cd()
  particleLevel = file2.Get(tree)
  tree_cloned = particleLevel.CloneTree()
  tree_cloned.Write("", ROOT.TObject.kOverwrite)
  file1.Close()
  file2.Close()

if __name__=="__main__":
  parser = argparse.ArgumentParser(description='Merge two root files')
  parser.add_argument('--file1', metavar='file1', type=str, help='Name of first root file')
  parser.add_argument('--file2', metavar='file2', type=str, help='Name of second root file')
  args = parser.parse_args()
  merge_tree_from_file2_to_file1("particleLevel", args.file1, args.file2)
  #delete_tree("particleLevel", args.file1)
