#include <iostream>
#include "Pythia8/Pythia.h"
#include "TFile.h"
#include "TTree.h"

int main(){
    TFile *output =new TFile("events.root","recreate");
    TTree *tree1 = new TTree ("tree1","tree");
    TTree *tree2 = new TTree ("tree2","tree");
    int id,N,event_nr,N_211,N_m211,N_321,N_m321,N_2212,N_m2212;
    int n_particles;
    double pT,eta,phi;
    int nevents=100000;

    tree1->Branch("event_nr",&event_nr,"event_nr/I");
    tree1->Branch("N",&N,"N/I");
    tree1->Branch("N_211",&N_211,"N_211/I");
    tree1->Branch("N_m211",&N_m211,"N_m211/I");
    tree1->Branch("N_321",&N_321,"N_321/I");
    tree1->Branch("N_m321",&N_m321,"N_m321/I");
    tree1->Branch("N_2212",&N_2212,"N_2212/I");
    tree1->Branch("N_m2212",&N_m2212,"N_m2212/I");

    
    tree2->Branch("event_nr",&event_nr,"event_nr/I");
    tree2->Branch("id",&id,"id/I");
    tree2->Branch("pT",&pT,"pT/D");
    tree2->Branch("eta",&eta,"eta/D");
    tree2->Branch("phi",&phi,"phi/D");
    Pythia8::Pythia pythia;

    pythia.readString("Beams:idA=2212");
    pythia.readString("Beams:idB=2212");
    pythia.readString("Beams:eCM=13600");
    pythia.readString("SoftQCD:all = on");
    pythia.readString("Random:setSeed = on");
    pythia.readString("Random:seed = 123");
    pythia.init();
    
    for(int i=0;i<nevents;i++)
    {   N = N_211 = N_m211 = N_321 = N_m321 = N_2212 = N_m2212 = 0;
        
        event_nr=i;
        if(!pythia.next())
        {continue;}
        n_particles=pythia.event.size();
        if(n_particles==0){
            continue;
        }
        for(int j=0; j<n_particles;j++){
            if(!pythia.event[j].isFinal()){
                continue;
            }
            if(pythia.event[j].charge()!=0){
                id=pythia.event[j].id();
                pT=pythia.event[j].pT();
                eta=pythia.event[j].eta();
                phi=pythia.event[j].phi();
                tree2->Fill();
                N++;
                if(pythia.event[j].id()==211){
                    N_211++;
                }else if(pythia.event[j].id()==-211){
                    N_m211++;
                }else if(pythia.event[j].id()==321){
                    N_321++;
                }else if(pythia.event[j].id()==-321){
                    N_m321++;
                }else if(pythia.event[j].id()==2212){
                    N_2212++;
                }else if(pythia.event[j].id()==-2212){
                    N_m2212++;
                }
            }
        
        }
        tree1->Fill();
        

    }
    output->Write();
    output->Close();




    return 0;
}