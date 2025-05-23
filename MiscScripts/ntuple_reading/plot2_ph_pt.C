#include <TFile.h>
#include <TTree.h>
#include <TH1F.h>
#include <TChain.h>
#include <iostream>
#include <vector>
#include <string>
#include <dirent.h>

void plot2_ph_pt() {

    // Create a chain of TTrees
    TChain* tree = new TChain("particleLevel");

    // Get current directory
    char cwd[1024];
    if (getcwd(cwd, sizeof(cwd)) != NULL) {
        std::cout << "Current working dir: " << cwd << std::endl;
    } else {
        perror("getcwd() error");
        return;
    }

    // Loop over files in the current directory
    DIR *dir;
    struct dirent *ent;
    if ((dir = opendir(".")) != NULL) {
        while ((ent = readdir(dir)) != NULL) {
            std::string filename = ent->d_name;
            if (filename.find("user") != std::string::npos && filename.find(".root") != std::string::npos) {
                tree->AddFile(filename.c_str());
               std::cout<<"\nFile added "<< filename.c_str() << std::endl;
            }
        }
        closedir(dir);
    } else {
        perror("Could not open directory");
        return;
    }

    // Declare branches
    std::vector<float>* ph_pt = 0;
    std::vector<float>* mc_generator_weights = 0;
//    std::vector<float>* event_norm_vector = 0;
    Float_t weight_mc = 0;
//    Float_t event_norm = 0;

    tree->SetBranchAddress("ph_pt", &ph_pt);
    tree->SetBranchAddress("mc_generator_weights", &mc_generator_weights);
//    tree->SetBranchAddress("event_norm_vector", &event_norm_vector);
//    tree->SetBranchAddress("event_norm", &event_norm);
    tree->SetBranchAddress("weight_mc", &weight_mc);

    // Create a TCanvas
    TCanvas* c1 = new TCanvas("c1", "ph_pt Distribution", 1400, 1200);
    
    // Define histograms
    TH1F* hist_up = new TH1F("hist_up", "ph_pt[0] * weight_mc (up)", 200, 0, 600000);
    TH1F* hist_down = new TH1F("hist_down", "ph_pt[0] * weight_mc (down)", 200, 0, 600000);
    TH1F* hist_nominal = new TH1F("hist_nominal", "ph_pt[0] * weight_mc (nominal)", 200, 0, 600000);


    // Loop over entries
    Long64_t nentries = tree->GetEntries();
    for (Long64_t ientry = 0; ientry < nentries; ++ientry) {
        tree->GetEntry(ientry);

        // Apply weights and fill histograms
        int photon_index = 0;  
        hist_up->Fill((*ph_pt)[photon_index], (*mc_generator_weights)[108]); // * (*event_norm_vector)[108]);
        //std::cout<<(*event_norm_vector)[108];
        hist_down->Fill((*ph_pt)[photon_index], (*mc_generator_weights)[53]); // * (*event_norm_vector)[53]);
        //std::cout<<(*event_norm_vector)[53];
        hist_nominal->Fill((*ph_pt)[photon_index], weight_mc);
    }


    // Get the area under the curve (integral) for each histogram
    double area_up = hist_up->Integral();
    double area_down = hist_down->Integral();
    double area_nominal = hist_nominal->Integral();
    
    // Get the number of entries in each histogram
    double entries_up = hist_up->GetEntries();
    double entries_down = hist_down->GetEntries();
    double entries_nominal = hist_nominal->GetEntries();
    
    // Print the results
    std::cout << "Area under the curve for hist_up: " << area_up << std::endl;
    std::cout << "Area under the curve for hist_down: " << area_down << std::endl;
    std::cout << "Area under the curve for hist_nominal: " << area_nominal << std::endl;
    
    std::cout << "Number of entries for hist_up: " << entries_up << std::endl;
    std::cout << "Number of entries for hist_down: " << entries_down << std::endl;
    std::cout << "Number of entries for hist_nominal: " << entries_nominal << std::endl;


    // Normalize histograms (optional)
    //hist_up->Scale(1. / hist_up->Integral());
    //hist_down->Scale(1. / hist_down->Integral());
    //hist_nominal->Scale(1. / hist_nominal->Integral());

    // Set a fixed upper limit for the y-axis
    hist_nominal->SetMaximum(4000);
    hist_up->SetMaximum(4000);
    hist_down->SetMaximum(4000);


    // Draw histograms
    hist_nominal->SetLineColor(kBlack);
    hist_up->SetLineColor(kRed);
    hist_down->SetLineColor(kBlue);

    hist_nominal->Draw("hist");
    hist_up->Draw("hist same");
    hist_down->Draw("hist same");

    // Legend
    TLegend* legend = new TLegend(0.6, 0.7, 0.8, 0.9);
    legend->AddEntry(hist_nominal, "Nominal", "l");
    legend->AddEntry(hist_up, "Up Variation", "l");
    legend->AddEntry(hist_down, "Down Variation", "l");
    legend->Draw();

    // Save canvas
    c1->SaveAs("ph_pt_distribution.png");

    // Clean up
    delete tree;
    delete hist_up;
    delete hist_down;
    delete hist_nominal;
    delete c1;
}

