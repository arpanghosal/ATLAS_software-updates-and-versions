#include <TH2.h>
#include <TH1.h>
#include <TStyle.h>
#include <TCanvas.h>
#include<iostream>
#include<TLorentzVector.h>
#include<TPaveText.h>
#include<TProfile.h>
#include<TLatex.h>
#include<TF1.h>
#include<TFile.h>
#include<TROOT.h>
#include<THStack.h>
#include<TProfile.h>

#include <TROOT.h>
#include <TFile.h>
#include <TTree.h>
#include <TLegend.h>
#include <TLatex.h>
#include <TStyle.h>
#include <TAttAxis.h>
#include<TColor.h>
#include <vector>
#include <iostream>
#include <cstdlib>
#include<TChain.h>

#include <algorithm>
#include<TF1.h>
#include <TH2.h>
#include <assert.h>
#include <fstream>      // std::ofstream

#include <numeric>
#include <vector>
#include <array>
#include <iostream>
#include <functional>
#include <iterator>

using namespace std;

void DrawCanvasRes(TProfile *h, TString hname);
void DrawCanvasStatUnc(TH1F *h, TString hname);
//void DrawCanvasResAndBinWidth(TProfile *h1, TH1F *h2, TString hname);
void DrawCanvasResAndBinWidth(TH1F *h1, TH1F *h2, TString hname);

void Binning(TH1F *h, TProfile *hRes, TString name){ 
//int main(){
//    DrawCanvasRes(hRes, name + "_Resolution");    
    DrawCanvasRes(hRes, name);    

    //Resolution is the RMS (error) around (mean of) difference bet. reoc and truth distributions 
    TH1F *hResBinErrors = (TH1F*) (hRes->ProjectionX())->Clone();  
    for(int i=0; i< hResBinErrors->GetNbinsX()+1; i++)
        hResBinErrors->SetBinContent(i, hRes->GetBinError(i));
   
    hResBinErrors->Scale(2.0);

    double  histIntegral{0.0};
    double  allButLastBinContentSum{0.0};
    double  binNominalContent{0.0};
    double  BinContentSum{0.0};
    
    // Quadarature sum of errors
    double  quadSum{0.0};
    float binContentArray[300]{0.0};
      std::vector<float> histBinEdges;
      std::vector<float> histBinContent;
 
      std::vector<float> statUnc;
        // setting bin error to square root
        // this means "error is from data" because it is expected signal
        // instead of original bin error which was sum of weights
        // which represents "errors from MC"
        for(int ibinx=1; ibinx<= h->GetNbinsX(); ibinx++){
        h->SetBinError(ibinx, std::sqrt(h->GetBinContent(ibinx)));
        }

//            std::cout<<"histIntegral: "<<histIntegral<<std::endl;
        //Storing new binEdges into a vector after satisfying the stat. error threshold(e.g. < 0.1 meaning < 10% unc.)
        for(int ibinx=1; ibinx<= h->GetNbinsX(); ibinx++){
            histIntegral = h->Integral();
            if(ibinx==1)
            histBinEdges.push_back(h->GetBinLowEdge(1));   //add first bin lower edge
            else if(ibinx == h->GetNbinsX())
	   //std::cout << " ############# h->GetBinLowEdge(h->GetNbinsX())   =  " << h->GetBinLowEdge(h->GetNbinsX()) << endl; 
            histBinEdges.push_back(h->GetBinLowEdge(h->GetNbinsX())); //add last bin upper edge
//	    histBinEdges.push_back(500.0);
	    //std::cout << " ############# h->GetBinLowEdge(h->GetNbinsX())   =  " << h->GetBinLowEdge(h->GetNbinsX()) << endl; 
            binNominalContent = h->GetBinContent(ibinx);
            binContentArray[ibinx-1] = h->GetBinContent(ibinx);

            BinContentSum += h->GetBinContent(ibinx);
            if(h->GetBinContent(ibinx) > 0)
//            quadSum += std::pow(hBinned->GetBinError(ibinx)/hBinned->GetBinContent(ibinx), 2);
            quadSum += std::pow(h->GetBinError(ibinx), 2);

//            if(((std::sqrt(quadSum)/BinContentSum) < 0.1) && (quadSum != 0.0)){
            if(((std::sqrt(quadSum)/BinContentSum) < 0.1) && (quadSum != 0.0)){
            allButLastBinContentSum += BinContentSum; 
            histBinEdges.push_back(h->GetBinLowEdge(ibinx+1));
            histBinContent.push_back(BinContentSum);
            std::cout<<"GetBinLowEdge()+1:                "<<h->GetBinLowEdge(ibinx+1)<<std::endl; //This returns the upper edge of the bin
                    										  // up-to which a certain condition is met!
            std::cout<<"BinContentSum:                    "<<BinContentSum<<std::endl;
            std::cout<<"std::sqrt(quadSum)/BinContentSum: "<<std::sqrt(quadSum)/BinContentSum<<std::endl;

            statUnc.push_back(std::sqrt(quadSum)/BinContentSum);
            quadSum = 0.0;
            BinContentSum = 0.0;
            }  
        }
            statUnc.push_back(std::sqrt(histIntegral-allButLastBinContentSum)/(histIntegral-allButLastBinContentSum));
        
//Storing binEdges vector into an array
const int xbins_size = histBinEdges.size();
float xbins_5[xbins_size]  ;  //= {0.0};
std::cout<<"histBinEdges.size(): "<<histBinEdges.size()<<std::endl;
    for(int i = 0; i < xbins_size ; ++i){
        std::cout<<"histBinEdges.at("<<i<<"): "<<histBinEdges.at(i)<<std::endl;
        xbins_5[i] = histBinEdges.at(i);
    }
    std::cout<<std::endl;

//Calc. diff bet adjacent binEdges
float binWidth[xbins_size];
std::adjacent_difference(xbins_5, xbins_5+xbins_size, binWidth);

    for(int i=0; i< xbins_size; i++)
        std::cout<<"for element "<<i<<", value: "<<xbins_5[i]<<std::endl;
 //setting dVariable-histo BinContents to diff. bet adjacent binEdges (binWidth) 
// TH1F *hresult = new TH1F("", "", xbinnum_5, xbins_5);
 TH1F *hresult = new TH1F("", "", xbins_size-1, xbins_5);
std::cout<<"333"<<std::endl;
 int xbinsSize{0};
 if(name == "dPhill") //2nd to last bin is zero so stat unc of last bin is infinity!
     xbinsSize = xbins_size -1;
 else xbinsSize = xbins_size;
 for(int ibinx= 1; ibinx < xbinsSize; ibinx++){
 std::cout<<"binWidth:"<<binWidth[ibinx]<<" = " << name  << std::endl;
 hresult->SetBinContent(ibinx, binWidth[ibinx]);
 }
//    DrawCanvasResAndBinWidth(hRes, hresult, "ph_pt_resolutionClone");    
    DrawCanvasResAndBinWidth(hResBinErrors, hresult, name);    

//    TH1F *hStatUnc = new TH1F("", "", xbinnum_5, xbins_5); 
    TH1F *hStatUnc = new TH1F("", "", xbins_size-1, xbins_5); 
//    TH1F *hStatUnc = (TH1F*)hresult->Clone(); 
    
    int statUncSize{0};
    if(name == "dPhill") //2nd to last bin is zero so stat unc of last bin is infinity!
    statUncSize = statUnc.size()-1;
    else  statUncSize = statUnc.size();
    for(int i=0; i< statUncSize; i++){
    std::cout<<"statUnc.at("<<i<<"): "<<statUnc.at(i)<<  " = " << name << std::endl;
    hStatUnc->SetBinContent(i+1, statUnc.at(i));
    }
    DrawCanvasStatUnc(hStatUnc, name);
    TFile *outputFile =  new TFile("bin_optimzation_plots_10/binnedHistos.root", "RECREATE"); 
//    h->Write("h_"+name +"h_Nominal_ll_reco_full");
    h->Write("h"+ name+"Nominal_ejet_reco_full_binned");
    outputFile->Close();

//    return 0;
}


void DrawCanvasStatUnc(TH1F *h, TString hname){
        TCanvas *c =new TCanvas("c",hname, 0, 0, 600, 600);
        c->cd();
        //gStyle->SetPalette(51);
        h->SetStats(0);      // No statistics box
        h->SetTitle("");
        h->SetLineColor(kBlack);
        h->SetMarkerColor(kBlack);
        h->SetMarkerStyle(20);//ATLAS  recommendation: primary (default) marker series full circle, second series emetay circle
        if(hname == "ph_pt"){
            h->GetXaxis()->SetTitle("p_{T}(#gamma) [GeV]");
            h->GetYaxis()->SetTitle("#Delta (p_{T}(#gamma)) [GeV]");
        }
        else if(hname == "ph_eta"){
            h->GetXaxis()->SetTitle("|#eta(#gamma)|");
            h->GetYaxis()->SetTitle("#Delta (|#eta(#gamma)|)");
        }

        h->GetYaxis()->SetTitle("1/#sqrt{N}");
        h->GetYaxis()->SetTitleOffset(1.4);
        h->Draw("same");

        TLatex *   tex = new TLatex(0.5,0.5,"");
        tex = new TLatex(0.2,0.8316666,"#sqrt{s} = 13 TeV, 139 fb^{-1}");
        tex->SetNDC();
        tex->SetTextFont(73);
        tex->SetTextSize(30);
        tex->SetLineWidth(2);
        tex->Draw();
        tex = new TLatex(0.2,0.7816666,"ejets");
        tex->SetNDC();
        tex->SetTextFont(43);
        tex->SetTextSize(30);
        tex->SetLineWidth(2);
        tex->Draw();
//        tex = new TLatex(0.1,0.9,"#bf{#it{ATLAS}} Simulation Internal Simulation");
        tex = new TLatex(0.1,0.9,"#bf{#it{ATLAS}} Simulation Internal");
        tex->SetNDC();
        tex->SetTextFont(43);
        tex->SetTextSize(30);
        tex->SetLineWidth(2);
        tex->Draw();
        c->SaveAs("bin_optimzation_plots_10/"+hname+"_stat_unc"+".pdf");
        c->SaveAs("bin_optimzation_plots_10/"+hname+"_stat_unc"+".C");
        delete c;
}


// Drawing resolution TProfile canvas
void DrawCanvasRes(TProfile *h, TString hname){
        TCanvas *c =new TCanvas("c",hname, 0, 0, 600, 600);
        c->cd();
        //gStyle->SetPalette(51);
        h->SetStats(0);      // No statistics box
        h->SetTitle("");
        h->SetLineColor(kBlack);
        h->SetMarkerColor(kBlack);
        h->SetMarkerStyle(20);//ATLAS  recommendation: primary (default) marker series full circle, second series emetay circle
//        h->GetXaxis()->SetTitle();
        if(hname == "ph_pt"){
            h->GetXaxis()->SetTitle("p_{T}(#gamma) [GeV]");
            h->GetYaxis()->SetTitle("#Delta (p_{T}(#gamma)) [GeV]");
        }
        else if(hname == "ph_eta"){
            h->GetXaxis()->SetTitle("|#eta(#gamma)|");
            h->GetYaxis()->SetTitle("#Delta (|#eta(#gamma)|)");
        }
        h->GetYaxis()->SetTitleOffset(1.4);
        h->Draw("same");

        TLatex *   tex = new TLatex(0.5,0.5,"");
        tex = new TLatex(0.2,0.8316666,"#sqrt{s} = 13 TeV, 139 fb^{-1}");
        tex->SetNDC();
        tex->SetTextFont(73);
        tex->SetTextSize(30);
        tex->SetLineWidth(2);
        tex->Draw();
        tex = new TLatex(0.2,0.7816666,"ejets");
        tex->SetNDC();
        tex->SetTextFont(43);
        tex->SetTextSize(30);
        tex->SetLineWidth(2);
        tex->Draw();
//        tex = new TLatex(0.1,0.9,"#bf{#it{ATLAS}} Simulation Internal Simulation");
        tex = new TLatex(0.1,0.9,"#bf{#it{ATLAS}} Simulation Internal");
        tex->SetNDC();
        tex->SetTextFont(43);
        tex->SetTextSize(30);
        tex->SetLineWidth(2);
        tex->Draw();
        c->SaveAs("bin_optimzation_plots_10/"+hname+"_Resolution.pdf");
        c->SaveAs("bin_optimzation_plots_10/"+hname+"_Resolution.C");

        delete c;
}


// Drawing TProfile canvas
//void DrawCanvasResAndBinWidth(TProfile *hRes, TH1F *hBandWidth, TString hname){
void DrawCanvasResAndBinWidth(TH1F *hRes, TH1F *hBandWidth, TString hname){
        TCanvas *c =new TCanvas("c",hname, 0, 0, 600, 600);
        c->cd();
        c->SetLogy();
        //gStyle->SetPalette(51);
        hRes->SetStats(0);      // No statistics box
        hRes->SetTitle("");
        hRes->SetLineColor(kRed);
        if(hname == "ph_pt")
        hRes->SetMaximum(450.0);
        else hRes->SetMaximum(1.4);
        hBandWidth->SetStats(0);      // No statistics box

        if(hname == "ph_pt"){
            hBandWidth->GetXaxis()->SetTitle("p_{T}(#gamma) [GeV]");
            hBandWidth->GetYaxis()->SetTitle("#Delta (p_{T}(#gamma)) [GeV]");
        }
        else if(hname == "ph_eta"){
            hBandWidth->GetXaxis()->SetTitle("|#eta(#gamma)|");
             hBandWidth->GetYaxis()->SetTitle("#Delta (|#eta(#gamma)|)");
        }
        hBandWidth->GetYaxis()->SetTitleOffset(1.2);
        hRes->Draw("HIST");
        hBandWidth->Draw("HIST same");     

    TLegend *leg  = new TLegend(0.6,0.5,0.8,0.4);
    leg->SetBorderSize(0);
    leg->SetFillStyle(0);
    leg->SetTextAlign(12);
    leg->SetTextFont(gStyle->GetTextFont());
    leg->SetTextSize(gStyle->GetTextSize()*0.88);
    leg->SetMargin(0.2);

    leg->AddEntry(hRes, "2 x Resolution", "L");
//    leg->AddEntry(hRes, "10 x Resolution", "L");
    leg->AddEntry(hBandWidth, "Bin width", "L");
    leg->Draw();
 
        TLatex *   tex = new TLatex(0.5,0.5,"");
        tex = new TLatex(0.15,0.8,"#sqrt{s} = 13 TeV, 139 fb^{-1}");
        tex->SetNDC();
        tex->SetTextFont(73);
        tex->SetTextSize(30);
        tex->SetLineWidth(2);
        tex->Draw();
        tex = new TLatex(0.15,0.75,"ejets");
        tex->SetNDC();
        tex->SetTextFont(43);
        tex->SetTextSize(30);
        tex->SetLineWidth(2);
        tex->Draw();
//        tex = new TLatex(0.1,0.9,"#bf{#it{ATLAS}} Simulation Internal Simulation");
        tex = new TLatex(0.1,0.9,"#bf{#it{ATLAS}} Simulation Internal");
        tex->SetNDC();
        tex->SetTextFont(43);
        tex->SetTextSize(30);
        tex->SetLineWidth(2);
        tex->Draw();
        c->SaveAs("bin_optimzation_plots_10/" + hname + "_resolution_compared_w_bin_width" + ".pdf");
        c->SaveAs("bin_optimzation_plots_10/" + hname + "_resolution_compared_w_bin_width" + ".C");
        delete c;
}


int main(){

    //input file
//    TFile *inputFile = new TFile("/afs/cern.ch/work/b/bbatool/private/nwork/UnfoldInputs/unfoldinputs/build/PL6_emu_mc16ade_ttgamma_nominal.root"); 
	TFile *inputFile = new TFile("PL6_emu_mc16ade_ttgamma_nominal.root"); 
    //expected signal (reco) histo

//   		TH1F *h1       = (TH1F*)inputFile->Get("h_emuch_rec_ph_pt_largeBins_weighted"); 
    TH1F *h1       = (TH1F*)inputFile->Get("h_emuch_rec_ph_pt_fineBins_weighted"); 
    TProfile *hRes1 = (TProfile*) inputFile->Get("hvar_emuch_pl_ph_pt_fineBins_res_tprofile");
//    		TProfile *hRes1 = (TProfile*) inputFile->Get("hvar_emuch_pl_ph_pt_largeBins_res_tprofile");
/*
    TH1F *h       = (TH1F*)inputFile->Get("h_emuch_rec_ph_pt_fineBins_weighted"); 
    TProfile *hRes = (TProfile*) inputFile->Get("hvar_emuch_pl_ph_pt_fineBins_res_tprofile");
*/


		Binning(h1 , hRes1, "ph_pt");

//    TH1F *h2       = (TH1F*)inputFile->Get("h_emuch_rec_ph_eta_fineBins_weighted");
//    TProfile *hRes2 = (TProfile*) inputFile->Get("hvar_emuch_pl_ph_eta_largeBins_res_tprofile");
//Binning(h2, hRes2, "ph_eta");

return 0;
}
