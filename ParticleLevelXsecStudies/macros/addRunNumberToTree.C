/// Open the first file from a given file list, and retrieve
/// the list of all trees in it.
std::vector<std::string> get_list_of_trees(std::vector<std::string>& file_list) {
  const auto& file = TFile::Open(file_list.at(0).c_str(), "READ");
  std::vector<std::string> trees;
  TIter nextkey(file->GetListOfKeys());
  TKey *key = nullptr;
  while ((key = static_cast<TKey*>(nextkey()))) {
    TObject *obj = key->ReadObj();
    if (!obj->IsA()->InheritsFrom(TTree::Class())) continue;
    trees.push_back(obj->GetName());
  }
  file->Close();
  return trees;
}

void addRunNumberToTree(){
  std::string path_to_the_rootfiles = "/eos/user/a/ankirchh/ttgamma-analysis/mini-ntuples/test";
  std::vector<std::string>* file_list;
  file_list->push_back((path_to_the_rootfiles+"mc16a_TOPQ1_ttgamma_NLO_prod504554.1.root"));
  file_list->push_back(path_to_the_rootfiles+"mc16a_TOPQ1_ttgamma_NLO_prod504554.2.root");
  file_list->push_back(path_to_the_rootfiles+"mc16a_TOPQ1_ttgamma_NLO_prod504554.3.root");
  file_list->push_back(path_to_the_rootfiles+"mc16d_TOPQ1_ttgamma_NLO_prod504554.1.root");
  file_list->push_back(path_to_the_rootfiles+"mc16e_TOPQ1_ttgamma_NLO_prod504554.1.root");


  const auto& tree_list = get_list_of_trees(*file_list);

  /*
  for (int ifile=0; ifile<file_list->size(); ifile++)
  {
    double m_runNumber;
    std::string outputfile_prefix="";
    if ((ifile==0) || (ifile ==1) || (ifile==2))
    {
      m_runNumber = 284500;
      outputfile_prefix = "mc16a_TOPQ1_ttgamma_NLO_prod504554.1._output.root";
    } 
    if (ifile==3){ 
      m_runNumber = 300000;
      outputfile_prefix= "mc16d_TOPQ1_ttgamma_NLO_prod504554.1._output.root";
    }
    if (ifile==4){ 
      m_runNumber = 310000;
      outputfile_prefix= "mc16e_TOPQ1_ttgamma_NLO_prod504554.1._output.root";
    }

    std::string outputfile_name = std::to_string(ifile)+outputfile_prefix;
    auto output_file = TFile::Open(outputfile_name.c_str(), "RECREATE");

    for (const auto& entry : tree_list) {
        TChain chain{entry.c_str()};
        chain.Add((file_list->at(ifile)).c_str());

        auto skimmed_tree = chain.CloneTree(0);
        skimmed_tree->SetDirectory(output_file);
        skimmed_tree->Branch("runNumber", &m_runNumber);
        //for(Long64_t event = 0; event < chain.GetEntries(); ++event){
        for(Long64_t event = 0; event < 100; ++event){
            chain.GetEntry(chain.GetEntryNumber(event));
            skimmed_tree->Fill();
        }
        //delete the current chain
        delete chain.GetCurrentFile();

        // continue to the next entry in the files
        continue;
    }
    output_file->Write();
    output_file->Close();

  }

*/

}