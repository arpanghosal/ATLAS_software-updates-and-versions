void skim_skimmed_sample(TString file, TString output_file, TString tree_name, TString cut_string){
  TFile* m_file = TFile::Open(file);
  TTree* m_tree = (TTree*)m_file->Get(tree_name);

  TEntryList *elist = nullptr;
  auto m_output_file = TFile::Open(output_file, "RECREATE");
  m_tree->Draw(">>elist", cut_string, "entrylist");
  elist = static_cast<TEntryList*>(gDirectory->Get("elist"));
  m_tree->SetEntryList(elist);
  auto skimmed_tree = m_tree->CloneTree(0);
  skimmed_tree->SetDirectory(m_output_file);
  skimmed_tree->SetAutoFlush(500);
  const auto& n_selected = elist->GetN();
  std::cout<<"nevents : "<<n_selected<<std::endl;
  //for (Long64_t event = 0; event < n_selected; ++event){
  //  m_tree->GetEntry(m_tree->GetEntryNumber(event));
  //  skimmed_tree->Fill();
  //}
  //delete m_tree->GetCurrentFile();
  //elist->Reset();
  m_output_file->Write();
  m_output_file->Close();
}