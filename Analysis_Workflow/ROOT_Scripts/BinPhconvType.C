// Binning the photon conversion type to 0 and 1 -> not sure where it was used, but okay
 // File same as ProcessTressAuto.C in /MiscFiles

#include <vector>
#include <TFile.h>
#include <TTree.h>
#include <TBranch.h>
#include <iostream>
std::vector<string> get_tree_list(const char* file_name) {
  TFile *file = TFile::Open(file_name, "READ");
  std::vector<std::string> list_of_tree;
  TIter nextKey(file->GetListOfKeys());
  TKey* key;
   while ((key = (TKey*)nextKey())) {
     if (strcmp(key->GetClassName(), "TTree") != 0) continue;
     list_of_tree.push_back(key->GetName());
   }
   file->Close();
   
   return list_of_tree;
}

void ProcessTreesAuto() {
    const char* fileNames[] = {
        "mc16a_TOPQ1_ejets_diboson.merged.root",
        "mc16e_TOPQ1_ejets_ttV.merged.root"
    };
    const int nFiles = sizeof(fileNames) / sizeof(fileNames[0]);
    std::vector<std::string> tree_list = get_tree_list(fileNames[0]);
    std::cout<<"size of the systematic trees "<< tree_list.size()<<std::endl;

    for (int i = 0; i < nFiles; ++i) {
        TFile* file = TFile::Open(fileNames[i], "UPDATE");
        if (!file || file->IsZombie()) {
            std::cerr << "Error opening file: " << fileNames[i] << std::endl;
            continue;
        }


        //while ((key = (TKey*)nextKey())) {
        //    if (strcmp(key->GetClassName(), "TTree") != 0) continue;
        for (const auto &tree_name : tree_list){

            std::cout<< ">>> processing tree "<<tree_name<<std::endl;
            TTree* tree = nullptr;
            file->GetObject(tree_name.c_str(), tree);
            std::vector<int>* ph_conversion_type = nullptr;
            if (!tree->GetBranch("ph_conversion_type")) {
                std::cerr << "'ph_conversion_type' branch not found in tree: " << tree_name.c_str()<< std::endl;
                continue;
            }
            if (tree->GetBranch("ph_conversion_type_binned")) {
              std::cout<<"branch ph_conversion_type_binned exist"<<std::endl;
              continue; 
            }

            tree->SetBranchAddress("ph_conversion_type", &ph_conversion_type);
            std::vector<int>* ph_conversion_type_binned = nullptr;
            TBranch* newBranch = tree->Branch("ph_conversion_type_binned", &ph_conversion_type_binned);

            Long64_t nEntries = tree->GetEntries();
            std::cout<<" Entries: "<<nEntries<<std::endl;
            for (Long64_t j = 0; j < nEntries; ++j) {
                tree->GetEntry(j);
                ph_conversion_type_binned->clear();

                for (size_t k = 0; k < ph_conversion_type->size(); ++k) {
                    ph_conversion_type_binned->push_back((ph_conversion_type->at(k) == 0 ? 0 : 1));
                    //std::cout<< "photon type and old and binned: "<<ph_conversion_type->at(k)<<"  "<<ph_conversion_type_binned->at(k)<<std::endl;
                }

                newBranch->Fill();
            }
            tree->Write();
        }
        file->Close();
    }
    std::cout << "Processing completed." << std::endl;
}
