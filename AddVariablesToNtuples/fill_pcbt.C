
#include <TFile.h>
#include <TSystem.h>
#include <TKey.h>
#include <TTree.h>
#include <TLorentzVector.h>
#include <vector>
#include "TROOT.h"

void fill_pcbt() {
    const char* directory = ".";   // Running from current directory as the ROOT files

    // Open the directory using TSystem
    void *dirp = gSystem->OpenDirectory(directory); 
    const char *filename;
    while ((filename = gSystem->GetDirEntry(dirp))) {
        TString fname = TString(filename);
        if (!fname.EndsWith(".root")) continue;
        std::cout<<">>>|||||Processing File: "<< fname << "||||||||>>>"<< std::endl;
        // Open the ROOT file
        TFile *file = new TFile(fname, "UPDATE");
        if (!file || file->IsZombie()) {
            std::cerr << "Error opening file: " << fname << std::endl;
            delete file;
            continue;
        }

        // Iterate over all keys (objects) in the file
        int count=0;            // Counter for each time it runs over TTrees, otherwise the script finds new instance of TTrees (nominal, 2 in root) and re-runs infinitely.
        
        TList& keys = *file->GetListOfKeys();
         // Iterate over all keys (objects) in the file
        int treeCount = file->GetNkeys(); 
        
        std::cout << "Total number of TTrees in the file: " << treeCount << std::endl;   // Used as check on number of TTrees

        
        for(TObject *obj: keys) {     // running TObject within for loop. Most recommended method for ROOT latest. 

            std::cout<<"COUNT = "<< count++ <<std::endl;   // Keeping count of Trees
            if (count > treeCount) break;                 // to check against total trees, not to run infinitely
            auto key = (TKey*)obj;
            
            TClass *cl = gROOT->GetClass(key->GetClassName());    
            if (!cl->InheritsFrom("TTree")) continue;
 
            TTree *tree = (TTree*)key->ReadObj();


            std::cout << "Processing TTree: " << tree->GetName() << std::endl;

            // Setup branch to read the existing data
            std::vector<int>* jetTags = 0;
            tree->SetBranchAddress("jet_tagWeightBin_DL1r_Continuous", &jetTags);

            // Prepare a new branch to store the maximum values
            int maxJetTag = 0;
            TBranch* newBranch = tree->Branch("jet_tagWeightBin_DL1r_Continuous_Max", &maxJetTag, "jet_tagWeightBin_DL1r_Continuous_Max/I");


            // Loop over all entries in the tree
            for (Long64_t i = 0; i < tree->GetEntries(); ++i) {
                 tree->GetEntry(i);

                 // Compute the maximum value in the vector for this entry
                 maxJetTag = *max_element(jetTags->begin(), jetTags->end());

                 // Fill the new branch with the maximum value
                 newBranch->Fill();
            }

            // Write changes to the tree and file
            tree->Write("", TObject::kOverwrite);                 // Important line to Overwrite the TTree; Commenting out this line won't do anything to the ROOT file, but execute the rest steps just fine, like calculation etc.
            std::cout << "Finished processing TTree: " << tree->GetName() << std::endl;
            //tree->Write();
            
        } 

        // Close the file - Important
        file->Close();    
        delete file;
        std::cout << "Closed and saved file: " << fname << std::endl;
    }
}


//#include <vector>
//#include <iostream>
//#include <TSystem.h>
//#include <TSystemDirectory.h>
//#include <TSystemFile.h>
//#include <TList.h>
//#include <TFile.h>
//#include <TTree.h>
//#include <TBranch.h>
//#include <TKey.h>
//
//using namespace std;
//
//void updateAllRootFiles() {
//    const char* directoryPath = ".";   // /afs/cern.ch/user/a/aghosal/eos/SWAN_projects/BDT_model/new_ntuples_24052024/PCBT_/";
//
//    // Access the directory
//    TSystemDirectory dir("", directoryPath);
//    TList *files = dir.GetListOfFiles();
//    if (!files) {
//        cerr << "Failed to list files in directory: " << directoryPath << endl;
//        return;
//    }
//
//    TIter next(files);
//    TSystemFile *fileEntry;
//    while ((fileEntry = (TSystemFile*)next())) {
//        TString fileName = fileEntry->GetName();
//        if (fileEntry->IsDirectory() || !fileName.EndsWith(".root"))
//            continue;
//
//        TString filePath = TString(directoryPath) + "/" + fileName;
//        // Open the ROOT file
//        TFile* file = TFile::Open(filePath, "UPDATE");
//        cout << "File found" << endl;
//        if (!file || file->IsZombie()) {
//            cerr << "Error opening file: " << filePath << endl;
//            continue;
//        }
//
//        // Loop over all keys in this file
//        TList* listKeys = file->GetListOfKeys();
//        TKey* key;
//        TIter nextKey(listKeys);
//        while ((key = (TKey*)nextKey())) {
//            TObject* obj = key->ReadObj();
//            if (obj->IsA()->InheritsFrom(TTree::Class())) {
//                TTree* tree = (TTree*)obj;
//
//                // Setup branch to read the existing data
//                std::vector<int>* jetTags = nullptr;
//                tree->SetBranchAddress("jet_tagWeightBin_DL1r_Continuous", &jetTags);
//
//                // Prepare a new branch to store the maximum values
//                int maxJetTag = 0;
//                TBranch* newBranch = tree->Branch("jet_tagWeightBin_DL1r_Continuous_Max", &maxJetTag, "jet_tagWeightBin_DL1r_Continuous_Max/I");
//
//                // Process each entry in the tree
//                Long64_t nEntries = tree->GetEntries();
//                for (Long64_t i = 0; i < nEntries; ++i) {
//                    tree->GetEntry(i);
//
//                    // Compute the maximum value in the vector for this entry
//                    maxJetTag = *max_element(jetTags->begin(), jetTags->end());
//
//                    // Fill the new branch with the maximum value
//                    newBranch->Fill();
//                }
//
//                // Write changes to the tree
//                tree->Write("", TObject::kOverwrite); // Overwrite the existing tree
//            }
//        }
//
//        file->Close();
//        cout << "File updated successfully: " << filePath << endl;
//    }
//}
//
