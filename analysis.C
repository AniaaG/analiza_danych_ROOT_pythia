#include "TFile.h"
#include "TTree.h"
#include "TCanvas.h"
#include "TH1F.h"
#include "TMath.h"
#include <vector>
#include <tuple>
#include <string>


void analysis() {
    TFile *file = TFile::Open("events.root");
    
    TTree *tree1 = (TTree*)file->Get("tree1");
    TTree *tree2 = (TTree*)file->Get("tree2");

    TFile *out = new TFile("analysis.root", "recreate");
    std::vector<std::tuple<std::string, std::string,int>> particles = {
    {"p","p",2212},
    {"pbar","#bar{p}",-2212},
    {"pip","#pi^{+}",211},
    {"pim","#pi^{-}",-211},
    {"Kp","K^{+}",321},
    {"Km","K^{-}",-321},
    {"all","all charged and final particles",0}
    };

    std::vector<std::tuple<std::string, std::string, std::string,int,double,double,std::string,std::string>> variables = {
    {"Pt", "pT","transverse momentum",100,0,10,"[GeV]","pT"},
    {"Eta","#eta","pseudorapidity",100,-5,5,"","eta"},
    {"Phi","#phi","azimuthal angle",64, 0, TMath::Pi(),"[rad]","phi"},
    };


    for(const auto& [part1,part2,id]:particles){
        for(const auto& [var1,var2,var3,bins,start,end,unit,column_tree]:variables){
            TH1F *h = new TH1F(Form("h%s_%s",var1.c_str(),part1.c_str()), Form("Histogram: %s %s of %s",var3.c_str(),var2.c_str(),part2.c_str()), bins, start, end);
            h->GetXaxis()->SetTitle(Form("%s %s",var2.c_str(),unit.c_str()));
            h->GetYaxis()->SetTitle("count");
            h->SetLineColor(kBlue + 1);
            h->SetLineWidth(2); 
            if(id==0){
                tree2->Draw(Form("%s >> h%s_%s",column_tree.c_str(),var1.c_str(),part1.c_str()),"","goff");
            }
            else{
                tree2->Draw(Form("%s >> h%s_%s",column_tree.c_str(),var1.c_str(),part1.c_str()),Form("id==%d",id),"goff");
            }
        }
        if(id==0){
            TH1F *hN_all=new TH1F("hN_all","Histogram: Multiplicity N",400,0,400);
            hN_all->GetXaxis()->SetTitle("Multiplicity N");
            hN_all->GetYaxis()->SetTitle("count");
            hN_all->SetLineColor(kBlue + 1);
            hN_all->SetLineWidth(1); 
            tree1->Draw("N >> hN_all","","goff");
        }else{    
            TH1F *hN=new TH1F(Form("hN_%s",part1.c_str()),Form("Histogram: Multiplicity N of %s",part2.c_str()),400,0,400);
            hN->GetXaxis()->SetTitle("Multiplicity N");
            hN->GetYaxis()->SetTitle("count");
            hN->SetLineColor(kBlue + 1);
            hN->SetLineWidth(2); 
            if(id<0){
                tree1->Draw(Form("N_m%d>>hN_%s",abs(id),part1.c_str()),"","goff");
            }else{
                tree1->Draw(Form("N_%d>>hN_%s",id,part1.c_str()),"","goff");
            }
            
        }
    }

        
    out->Write();
    out->Close();

   
}