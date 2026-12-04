#include "TFile.h"
#include "TCanvas.h"
#include "TH1F.h"
#include <vector>
#include <string>
#include <utility>



void draw_plots() {
    TFile *file = TFile::Open("analysis.root","READ");
    if (!file || file->IsZombie()) return;

    std::vector<std::pair<std::string, std::string>> particles = {
    {"p","p"},
    {"pbar","p̄"},
    {"pip","π⁺"},
    {"pim","π⁻"},
    {"Kp","K⁺"},
    {"Km","K⁻"},
    {"all","all"}
    };

    std::vector<std::pair<std::string, std::string>> variables = {
    {"Pt", "pT"},
    {"Eta","η"},
    {"Phi","φ"},
    {"N","N"}
    };
    int i=0;
    for(const auto& [part1,part2]:particles){
        for(const auto& [var1,var2]:variables){
            i++;
            TH1F *h=file->Get<TH1F>(Form("h%s_%s",var1.c_str(),part1.c_str()));
            if(!h) continue;
            TCanvas *c = new TCanvas(Form("c%d", i),Form("Histogram: %s for %s",var2.c_str(),part2.c_str()), 800,500);
            if(var1=="N") c->SetLogy();
            h->Draw();
            c->SaveAs(Form("h%s_%s.pdf",var1.c_str(),part1.c_str()));
            c->SaveAs(Form("h%s_%s.png",var1.c_str(),part1.c_str()));
        }
    }
}
    