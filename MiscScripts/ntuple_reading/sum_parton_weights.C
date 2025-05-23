#include <TFile.h>
#include <TTree.h>
#include <TSystemDirectory.h>
#include <TSystemFile.h>
#include <TList.h>
#include <TString.h>
#include <TH1F.h>
#include <TCanvas.h>
#include <TROOT.h>
#include <iostream>
#include <fstream>

void sum_parton_weights() {
    gROOT->SetBatch(kTRUE); // avoid GUI

    // Histogram with 3 bins: bin 1 = parton 1, bin 2 = parton 2
    TH1F *h = new TH1F("h", "Weighted MC_initial_parton", 3, 0.5, 3.5);
    h->GetXaxis()->SetTitle("MC_initial_parton");
    h->GetYaxis()->SetTitle("Weighted Events");

    // Scan current directory for .root files
    TSystemDirectory dir(".", ".");
    TList *files = dir.GetListOfFiles();
    if (!files) return;

    TIter next(files);
    TSystemFile *file;
    while ((file = (TSystemFile*)next())) {
        TString fname = file->GetName();
        if (!file->IsDirectory() && fname.EndsWith(".root")) {
            TFile *f = TFile::Open(fname);
            if (!f || f->IsZombie()) continue;

            TTree *t = (TTree*)f->Get("truth");
            if (!t) { f->Close(); continue; }

            int parton;
            float w_mc, w_pu;

            t->SetBranchAddress("MC_initial_parton", &parton);
            t->SetBranchAddress("weight_mc", &w_mc);
            t->SetBranchAddress("weight_pileup", &w_pu);

            Long64_t nentries = t->GetEntries();
            for (Long64_t i = 0; i < nentries; ++i) {
                t->GetEntry(i);
                double w = w_mc * w_pu;
                if (parton == 1 || parton == 2)
                    h->Fill(parton, w);
            }

            f->Close();
        }
    }

    // Save results
    TCanvas *c = new TCanvas("c", "canvas", 800, 600);
    h->Draw();
    c->SaveAs("MC_initial_parton_weights.png");

    // Also write numbers to text file
    std::ofstream out("MC_initial_parton_weights.txt");
    out << "Weighted Events for parton 1: " << h->GetBinContent(1) << "\n";
    out << "Weighted Events for parton 2: " << h->GetBinContent(2) << "\n";
    out.close();

    std::cout << "Results saved to MC_initial_parton_weights.png and .txt\n";
}

