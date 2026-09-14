//////////////////////////////////////////////////////////
// This class has been automatically generated on
// Fri Aug 14 10:21:35 2026 by ROOT version 6.38.04
// from TTree Events/Events
// found on file: /Users/seungkyuha/SK_Analysis_v2/ServiceWork/JetMETTrigger/Phase2_Study/AK8JetStudy_v1/Ntuples/20260814_v1/ntuple_merged_partial_ZtoTT.root
//////////////////////////////////////////////////////////

#ifndef JMETree_h
#define JMETree_h

#include <TROOT.h>
#include <TChain.h>
#include <TFile.h>

// Header file for the classes stored in the TTree if any.
#include "vector"
#include "vector"
#include "vector"
#include "vector"

using namespace std;

class JMETree {
public :
   TTree          *fChain;   //!pointer to the analyzed TTree or TChain
   Int_t           fCurrent; //!current Tree number in a TChain

// Fixed size dimensions of array or collections stored in the TTree if any.

   // Declaration of leaf types
   UInt_t          run;
   UInt_t          luminosityBlock;
   ULong64_t       event;
   Float_t         HepMCGenEvent_scale;
   Float_t         GenEventInfo_qScale;
   Int_t           pileupInfo_BX0_numPUInteractions;
   Float_t         pileupInfo_BX0_numTrueInteractions;
   Float_t         pileupInfo_BX0_max_pT_hats;
   UInt_t          pileupInfo_BX0_n_pThat000to020;
   UInt_t          pileupInfo_BX0_n_pThat020to030;
   UInt_t          pileupInfo_BX0_n_pThat030to050;
   UInt_t          pileupInfo_BX0_n_pThat050to080;
   UInt_t          pileupInfo_BX0_n_pThat080to120;
   UInt_t          pileupInfo_BX0_n_pThat120to170;
   UInt_t          pileupInfo_BX0_n_pThat170to300;
   UInt_t          pileupInfo_BX0_n_pThat300to470;
   UInt_t          pileupInfo_BX0_n_pThat470to600;
   UInt_t          pileupInfo_BX0_n_pThat600toInf;
   Bool_t          MC_JME;
   Bool_t          HLT_AK4PFPuppiJet520;
   Bool_t          HLT_PFPuppiHT1070;
   Bool_t          HLT_PFPuppiMETTypeOne140_PFPuppiMHT140;
   Double_t        fixedGridRhoFastjetAllTmp;
   Double_t        hltPixelClustersMultiplicity;
   Double_t        hltPixelVerticesMultiplicity;
   Double_t        hltPrimaryVerticesMultiplicity;
   vector<unsigned int> *hltPrimaryVertices_tracksSize;
   vector<bool>    *hltPrimaryVertices_isFake;
   vector<float>   *hltPrimaryVertices_chi2;
   vector<float>   *hltPrimaryVertices_ndof;
   vector<float>   *hltPrimaryVertices_x;
   vector<float>   *hltPrimaryVertices_y;
   vector<float>   *hltPrimaryVertices_z;
   vector<float>   *hltPrimaryVertices_xError;
   vector<float>   *hltPrimaryVertices_yError;
   vector<float>   *hltPrimaryVertices_zError;
   vector<int>     *genParticles_pdgId;
   vector<int>     *genParticles_status;
   vector<unsigned int> *genParticles_statusFlags;
   vector<float>   *genParticles_pt;
   vector<float>   *genParticles_eta;
   vector<float>   *genParticles_phi;
   vector<float>   *genParticles_mass;
   vector<float>   *genParticles_vx;
   vector<float>   *genParticles_vy;
   vector<float>   *genParticles_vz;
   vector<vector<int> > *genParticles_motherIndices;
   vector<vector<int> > *genParticles_daughterIndices;
   vector<float>   *ak4GenJetsNoNu_pt;
   vector<float>   *ak4GenJetsNoNu_eta;
   vector<float>   *ak4GenJetsNoNu_phi;
   vector<float>   *ak4GenJetsNoNu_mass;
   vector<unsigned int> *ak4GenJetsNoNu_numberOfDaughters;
   vector<float>   *ak4GenJetsNoNu_chargedHadronEnergyFraction;
   vector<float>   *ak4GenJetsNoNu_neutralHadronEnergyFraction;
   vector<float>   *ak4GenJetsNoNu_electronEnergyFraction;
   vector<float>   *ak4GenJetsNoNu_photonEnergyFraction;
   vector<float>   *ak4GenJetsNoNu_muonEnergyFraction;
   vector<int>     *ak4GenJetsNoNu_chargedHadronMultiplicity;
   vector<int>     *ak4GenJetsNoNu_neutralHadronMultiplicity;
   vector<int>     *ak4GenJetsNoNu_electronMultiplicity;
   vector<int>     *ak4GenJetsNoNu_photonMultiplicity;
   vector<int>     *ak4GenJetsNoNu_muonMultiplicity;
   vector<float>   *ak4GenJetsNoNu_CandidateVz;
   vector<int>     *ak4GenJetsNoNu_CandidatePdgId;
   vector<float>   *ak4GenJetsNoNu_CandidateMass;
   vector<float>   *ak8GenJetsNoNu_pt;
   vector<float>   *ak8GenJetsNoNu_eta;
   vector<float>   *ak8GenJetsNoNu_phi;
   vector<float>   *ak8GenJetsNoNu_mass;
   vector<unsigned int> *ak8GenJetsNoNu_numberOfDaughters;
   vector<float>   *ak8GenJetsNoNu_chargedHadronEnergyFraction;
   vector<float>   *ak8GenJetsNoNu_neutralHadronEnergyFraction;
   vector<float>   *ak8GenJetsNoNu_electronEnergyFraction;
   vector<float>   *ak8GenJetsNoNu_photonEnergyFraction;
   vector<float>   *ak8GenJetsNoNu_muonEnergyFraction;
   vector<int>     *ak8GenJetsNoNu_chargedHadronMultiplicity;
   vector<int>     *ak8GenJetsNoNu_neutralHadronMultiplicity;
   vector<int>     *ak8GenJetsNoNu_electronMultiplicity;
   vector<int>     *ak8GenJetsNoNu_photonMultiplicity;
   vector<int>     *ak8GenJetsNoNu_muonMultiplicity;
   vector<float>   *ak8GenJetsNoNu_CandidateVz;
   vector<int>     *ak8GenJetsNoNu_CandidatePdgId;
   vector<float>   *ak8GenJetsNoNu_CandidateMass;
   vector<float>   *hltAK8PFPuppiSoftDropJets_energy;
   vector<float>   *hltAK8PFPuppiSoftDropJets_pt;
   vector<float>   *hltAK8PFPuppiSoftDropJets_eta;
   vector<float>   *hltAK8PFPuppiSoftDropJets_phi;
   vector<float>   *hltAK8PFPuppiSoftDropJets_mass;
   vector<float>   *hltAK8PFPuppiSoftDropJets_jetArea;
   vector<unsigned int> *hltAK8PFPuppiSoftDropJets_numberOfDaughters;
   vector<float>   *hltAK4PFCHSJets_energy;
   vector<float>   *hltAK4PFCHSJets_pt;
   vector<float>   *hltAK4PFCHSJets_eta;
   vector<float>   *hltAK4PFCHSJets_phi;
   vector<float>   *hltAK4PFCHSJets_mass;
   vector<float>   *hltAK4PFCHSJets_jesc;
   vector<float>   *hltAK4PFCHSJets_jetArea;
   vector<unsigned int> *hltAK4PFCHSJets_numberOfDaughters;
   vector<float>   *hltAK4PFCHSJets_chargedHadronEnergyFraction;
   vector<float>   *hltAK4PFCHSJets_neutralHadronEnergyFraction;
   vector<float>   *hltAK4PFCHSJets_electronEnergyFraction;
   vector<float>   *hltAK4PFCHSJets_photonEnergyFraction;
   vector<float>   *hltAK4PFCHSJets_muonEnergyFraction;
   vector<int>     *hltAK4PFCHSJets_chargedHadronMultiplicity;
   vector<int>     *hltAK4PFCHSJets_neutralHadronMultiplicity;
   vector<int>     *hltAK4PFCHSJets_electronMultiplicity;
   vector<int>     *hltAK4PFCHSJets_photonMultiplicity;
   vector<int>     *hltAK4PFCHSJets_muonMultiplicity;
   vector<float>   *hltAK4PFJets_energy;
   vector<float>   *hltAK4PFJets_pt;
   vector<float>   *hltAK4PFJets_eta;
   vector<float>   *hltAK4PFJets_phi;
   vector<float>   *hltAK4PFJets_mass;
   vector<float>   *hltAK4PFJets_jesc;
   vector<float>   *hltAK4PFJets_jetArea;
   vector<unsigned int> *hltAK4PFJets_numberOfDaughters;
   vector<float>   *hltAK4PFJets_chargedHadronEnergyFraction;
   vector<float>   *hltAK4PFJets_neutralHadronEnergyFraction;
   vector<float>   *hltAK4PFJets_electronEnergyFraction;
   vector<float>   *hltAK4PFJets_photonEnergyFraction;
   vector<float>   *hltAK4PFJets_muonEnergyFraction;
   vector<int>     *hltAK4PFJets_chargedHadronMultiplicity;
   vector<int>     *hltAK4PFJets_neutralHadronMultiplicity;
   vector<int>     *hltAK4PFJets_electronMultiplicity;
   vector<int>     *hltAK4PFJets_photonMultiplicity;
   vector<int>     *hltAK4PFJets_muonMultiplicity;
   vector<float>   *hltAK4PFPuppiJets_energy;
   vector<float>   *hltAK4PFPuppiJets_pt;
   vector<float>   *hltAK4PFPuppiJets_eta;
   vector<float>   *hltAK4PFPuppiJets_phi;
   vector<float>   *hltAK4PFPuppiJets_mass;
   vector<float>   *hltAK4PFPuppiJets_jesc;
   vector<float>   *hltAK4PFPuppiJets_jetArea;
   vector<unsigned int> *hltAK4PFPuppiJets_numberOfDaughters;
   vector<float>   *hltAK4PFPuppiJets_chargedHadronEnergyFraction;
   vector<float>   *hltAK4PFPuppiJets_neutralHadronEnergyFraction;
   vector<float>   *hltAK4PFPuppiJets_electronEnergyFraction;
   vector<float>   *hltAK4PFPuppiJets_photonEnergyFraction;
   vector<float>   *hltAK4PFPuppiJets_muonEnergyFraction;
   vector<int>     *hltAK4PFPuppiJets_chargedHadronMultiplicity;
   vector<int>     *hltAK4PFPuppiJets_neutralHadronMultiplicity;
   vector<int>     *hltAK4PFPuppiJets_electronMultiplicity;
   vector<int>     *hltAK4PFPuppiJets_photonMultiplicity;
   vector<int>     *hltAK4PFPuppiJets_muonMultiplicity;
   vector<float>   *hltAK4PFPuppiJetsCorrected_energy;
   vector<float>   *hltAK4PFPuppiJetsCorrected_pt;
   vector<float>   *hltAK4PFPuppiJetsCorrected_eta;
   vector<float>   *hltAK4PFPuppiJetsCorrected_phi;
   vector<float>   *hltAK4PFPuppiJetsCorrected_mass;
   vector<float>   *hltAK4PFPuppiJetsCorrected_jesc;
   vector<float>   *hltAK4PFPuppiJetsCorrected_jetArea;
   vector<unsigned int> *hltAK4PFPuppiJetsCorrected_numberOfDaughters;
   vector<float>   *hltAK4PFPuppiJetsCorrected_chargedHadronEnergyFraction;
   vector<float>   *hltAK4PFPuppiJetsCorrected_neutralHadronEnergyFraction;
   vector<float>   *hltAK4PFPuppiJetsCorrected_electronEnergyFraction;
   vector<float>   *hltAK4PFPuppiJetsCorrected_photonEnergyFraction;
   vector<float>   *hltAK4PFPuppiJetsCorrected_muonEnergyFraction;
   vector<int>     *hltAK4PFPuppiJetsCorrected_chargedHadronMultiplicity;
   vector<int>     *hltAK4PFPuppiJetsCorrected_neutralHadronMultiplicity;
   vector<int>     *hltAK4PFPuppiJetsCorrected_electronMultiplicity;
   vector<int>     *hltAK4PFPuppiJetsCorrected_photonMultiplicity;
   vector<int>     *hltAK4PFPuppiJetsCorrected_muonMultiplicity;
   vector<float>   *hltAK8PFCHSJets_energy;
   vector<float>   *hltAK8PFCHSJets_pt;
   vector<float>   *hltAK8PFCHSJets_eta;
   vector<float>   *hltAK8PFCHSJets_phi;
   vector<float>   *hltAK8PFCHSJets_mass;
   vector<float>   *hltAK8PFCHSJets_jesc;
   vector<float>   *hltAK8PFCHSJets_jetArea;
   vector<unsigned int> *hltAK8PFCHSJets_numberOfDaughters;
   vector<float>   *hltAK8PFCHSJets_chargedHadronEnergyFraction;
   vector<float>   *hltAK8PFCHSJets_neutralHadronEnergyFraction;
   vector<float>   *hltAK8PFCHSJets_electronEnergyFraction;
   vector<float>   *hltAK8PFCHSJets_photonEnergyFraction;
   vector<float>   *hltAK8PFCHSJets_muonEnergyFraction;
   vector<int>     *hltAK8PFCHSJets_chargedHadronMultiplicity;
   vector<int>     *hltAK8PFCHSJets_neutralHadronMultiplicity;
   vector<int>     *hltAK8PFCHSJets_electronMultiplicity;
   vector<int>     *hltAK8PFCHSJets_photonMultiplicity;
   vector<int>     *hltAK8PFCHSJets_muonMultiplicity;
   vector<float>   *hltAK8PFCHSJetsCorrected_energy;
   vector<float>   *hltAK8PFCHSJetsCorrected_pt;
   vector<float>   *hltAK8PFCHSJetsCorrected_eta;
   vector<float>   *hltAK8PFCHSJetsCorrected_phi;
   vector<float>   *hltAK8PFCHSJetsCorrected_mass;
   vector<float>   *hltAK8PFCHSJetsCorrected_jesc;
   vector<float>   *hltAK8PFCHSJetsCorrected_jetArea;
   vector<unsigned int> *hltAK8PFCHSJetsCorrected_numberOfDaughters;
   vector<float>   *hltAK8PFCHSJetsCorrected_chargedHadronEnergyFraction;
   vector<float>   *hltAK8PFCHSJetsCorrected_neutralHadronEnergyFraction;
   vector<float>   *hltAK8PFCHSJetsCorrected_electronEnergyFraction;
   vector<float>   *hltAK8PFCHSJetsCorrected_photonEnergyFraction;
   vector<float>   *hltAK8PFCHSJetsCorrected_muonEnergyFraction;
   vector<int>     *hltAK8PFCHSJetsCorrected_chargedHadronMultiplicity;
   vector<int>     *hltAK8PFCHSJetsCorrected_neutralHadronMultiplicity;
   vector<int>     *hltAK8PFCHSJetsCorrected_electronMultiplicity;
   vector<int>     *hltAK8PFCHSJetsCorrected_photonMultiplicity;
   vector<int>     *hltAK8PFCHSJetsCorrected_muonMultiplicity;
   vector<float>   *hltAK8PFJets_energy;
   vector<float>   *hltAK8PFJets_pt;
   vector<float>   *hltAK8PFJets_eta;
   vector<float>   *hltAK8PFJets_phi;
   vector<float>   *hltAK8PFJets_mass;
   vector<float>   *hltAK8PFJets_jesc;
   vector<float>   *hltAK8PFJets_jetArea;
   vector<unsigned int> *hltAK8PFJets_numberOfDaughters;
   vector<float>   *hltAK8PFJets_chargedHadronEnergyFraction;
   vector<float>   *hltAK8PFJets_neutralHadronEnergyFraction;
   vector<float>   *hltAK8PFJets_electronEnergyFraction;
   vector<float>   *hltAK8PFJets_photonEnergyFraction;
   vector<float>   *hltAK8PFJets_muonEnergyFraction;
   vector<int>     *hltAK8PFJets_chargedHadronMultiplicity;
   vector<int>     *hltAK8PFJets_neutralHadronMultiplicity;
   vector<int>     *hltAK8PFJets_electronMultiplicity;
   vector<int>     *hltAK8PFJets_photonMultiplicity;
   vector<int>     *hltAK8PFJets_muonMultiplicity;
   vector<float>   *hltAK8PFJetsCorrected_energy;
   vector<float>   *hltAK8PFJetsCorrected_pt;
   vector<float>   *hltAK8PFJetsCorrected_eta;
   vector<float>   *hltAK8PFJetsCorrected_phi;
   vector<float>   *hltAK8PFJetsCorrected_mass;
   vector<float>   *hltAK8PFJetsCorrected_jesc;
   vector<float>   *hltAK8PFJetsCorrected_jetArea;
   vector<unsigned int> *hltAK8PFJetsCorrected_numberOfDaughters;
   vector<float>   *hltAK8PFJetsCorrected_chargedHadronEnergyFraction;
   vector<float>   *hltAK8PFJetsCorrected_neutralHadronEnergyFraction;
   vector<float>   *hltAK8PFJetsCorrected_electronEnergyFraction;
   vector<float>   *hltAK8PFJetsCorrected_photonEnergyFraction;
   vector<float>   *hltAK8PFJetsCorrected_muonEnergyFraction;
   vector<int>     *hltAK8PFJetsCorrected_chargedHadronMultiplicity;
   vector<int>     *hltAK8PFJetsCorrected_neutralHadronMultiplicity;
   vector<int>     *hltAK8PFJetsCorrected_electronMultiplicity;
   vector<int>     *hltAK8PFJetsCorrected_photonMultiplicity;
   vector<int>     *hltAK8PFJetsCorrected_muonMultiplicity;
   vector<float>   *hltAK8PFPuppiJets_energy;
   vector<float>   *hltAK8PFPuppiJets_pt;
   vector<float>   *hltAK8PFPuppiJets_eta;
   vector<float>   *hltAK8PFPuppiJets_phi;
   vector<float>   *hltAK8PFPuppiJets_mass;
   vector<float>   *hltAK8PFPuppiJets_jesc;
   vector<float>   *hltAK8PFPuppiJets_jetArea;
   vector<unsigned int> *hltAK8PFPuppiJets_numberOfDaughters;
   vector<float>   *hltAK8PFPuppiJets_chargedHadronEnergyFraction;
   vector<float>   *hltAK8PFPuppiJets_neutralHadronEnergyFraction;
   vector<float>   *hltAK8PFPuppiJets_electronEnergyFraction;
   vector<float>   *hltAK8PFPuppiJets_photonEnergyFraction;
   vector<float>   *hltAK8PFPuppiJets_muonEnergyFraction;
   vector<int>     *hltAK8PFPuppiJets_chargedHadronMultiplicity;
   vector<int>     *hltAK8PFPuppiJets_neutralHadronMultiplicity;
   vector<int>     *hltAK8PFPuppiJets_electronMultiplicity;
   vector<int>     *hltAK8PFPuppiJets_photonMultiplicity;
   vector<int>     *hltAK8PFPuppiJets_muonMultiplicity;
   vector<float>   *hltAK8PFPuppiJetsCorrected_energy;
   vector<float>   *hltAK8PFPuppiJetsCorrected_pt;
   vector<float>   *hltAK8PFPuppiJetsCorrected_eta;
   vector<float>   *hltAK8PFPuppiJetsCorrected_phi;
   vector<float>   *hltAK8PFPuppiJetsCorrected_mass;
   vector<float>   *hltAK8PFPuppiJetsCorrected_jesc;
   vector<float>   *hltAK8PFPuppiJetsCorrected_jetArea;
   vector<unsigned int> *hltAK8PFPuppiJetsCorrected_numberOfDaughters;
   vector<float>   *hltAK8PFPuppiJetsCorrected_chargedHadronEnergyFraction;
   vector<float>   *hltAK8PFPuppiJetsCorrected_neutralHadronEnergyFraction;
   vector<float>   *hltAK8PFPuppiJetsCorrected_electronEnergyFraction;
   vector<float>   *hltAK8PFPuppiJetsCorrected_photonEnergyFraction;
   vector<float>   *hltAK8PFPuppiJetsCorrected_muonEnergyFraction;
   vector<int>     *hltAK8PFPuppiJetsCorrected_chargedHadronMultiplicity;
   vector<int>     *hltAK8PFPuppiJetsCorrected_neutralHadronMultiplicity;
   vector<int>     *hltAK8PFPuppiJetsCorrected_electronMultiplicity;
   vector<int>     *hltAK8PFPuppiJetsCorrected_photonMultiplicity;
   vector<int>     *hltAK8PFPuppiJetsCorrected_muonMultiplicity;
   vector<float>   *hltAK8PFPuppiSoftDropSubJets_energy;
   vector<float>   *hltAK8PFPuppiSoftDropSubJets_pt;
   vector<float>   *hltAK8PFPuppiSoftDropSubJets_eta;
   vector<float>   *hltAK8PFPuppiSoftDropSubJets_phi;
   vector<float>   *hltAK8PFPuppiSoftDropSubJets_mass;
   vector<float>   *hltAK8PFPuppiSoftDropSubJets_jesc;
   vector<float>   *hltAK8PFPuppiSoftDropSubJets_jetArea;
   vector<unsigned int> *hltAK8PFPuppiSoftDropSubJets_numberOfDaughters;
   vector<float>   *hltAK8PFPuppiSoftDropSubJets_chargedHadronEnergyFraction;
   vector<float>   *hltAK8PFPuppiSoftDropSubJets_neutralHadronEnergyFraction;
   vector<float>   *hltAK8PFPuppiSoftDropSubJets_electronEnergyFraction;
   vector<float>   *hltAK8PFPuppiSoftDropSubJets_photonEnergyFraction;
   vector<float>   *hltAK8PFPuppiSoftDropSubJets_muonEnergyFraction;
   vector<int>     *hltAK8PFPuppiSoftDropSubJets_chargedHadronMultiplicity;
   vector<int>     *hltAK8PFPuppiSoftDropSubJets_neutralHadronMultiplicity;
   vector<int>     *hltAK8PFPuppiSoftDropSubJets_electronMultiplicity;
   vector<int>     *hltAK8PFPuppiSoftDropSubJets_photonMultiplicity;
   vector<int>     *hltAK8PFPuppiSoftDropSubJets_muonMultiplicity;
   vector<float>   *genMETTrue_pt;
   vector<float>   *genMETTrue_phi;
   vector<float>   *genMETTrue_sumEt;
   vector<float>   *genMETTrue_NeutralEMEtFraction;
   vector<float>   *genMETTrue_NeutralHadEtFraction;
   vector<float>   *genMETTrue_ChargedEMEtFraction;
   vector<float>   *genMETTrue_ChargedHadEtFraction;
   vector<float>   *genMETTrue_MuonEtFraction;
   vector<float>   *genMETTrue_InvisibleEtFraction;
   vector<float>   *hltCaloMET_pt;
   vector<float>   *hltCaloMET_phi;
   vector<float>   *hltCaloMET_sumEt;
   vector<float>   *hltPFMET_pt;
   vector<float>   *hltPFMET_phi;
   vector<float>   *hltPFMET_sumEt;
   vector<float>   *hltPFMET_NeutralEMFraction;
   vector<float>   *hltPFMET_NeutralHadEtFraction;
   vector<float>   *hltPFMET_ChargedEMEtFraction;
   vector<float>   *hltPFMET_ChargedHadEtFraction;
   vector<float>   *hltPFMET_MuonEtFraction;
   vector<float>   *hltPFMET_Type6EtFraction;
   vector<float>   *hltPFMET_Type7EtFraction;
   vector<float>   *hltPFPuppiMET_pt;
   vector<float>   *hltPFPuppiMET_phi;
   vector<float>   *hltPFPuppiMET_sumEt;
   vector<float>   *hltPFPuppiMET_NeutralEMFraction;
   vector<float>   *hltPFPuppiMET_NeutralHadEtFraction;
   vector<float>   *hltPFPuppiMET_ChargedEMEtFraction;
   vector<float>   *hltPFPuppiMET_ChargedHadEtFraction;
   vector<float>   *hltPFPuppiMET_MuonEtFraction;
   vector<float>   *hltPFPuppiMET_Type6EtFraction;
   vector<float>   *hltPFPuppiMET_Type7EtFraction;
   vector<float>   *hltPFPuppiMETTypeOne_pt;
   vector<float>   *hltPFPuppiMETTypeOne_phi;
   vector<float>   *hltPFPuppiMETTypeOne_sumEt;
   vector<float>   *hltPFPuppiMETTypeOne_NeutralEMFraction;
   vector<float>   *hltPFPuppiMETTypeOne_NeutralHadEtFraction;
   vector<float>   *hltPFPuppiMETTypeOne_ChargedEMEtFraction;
   vector<float>   *hltPFPuppiMETTypeOne_ChargedHadEtFraction;
   vector<float>   *hltPFPuppiMETTypeOne_MuonEtFraction;
   vector<float>   *hltPFPuppiMETTypeOne_Type6EtFraction;
   vector<float>   *hltPFPuppiMETTypeOne_Type7EtFraction;

   // List of branches
   TBranch        *b_run;   //!
   TBranch        *b_luminosityBlock;   //!
   TBranch        *b_event;   //!
   TBranch        *b_HepMCGenEvent_scale;   //!
   TBranch        *b_GenEventInfo_qScale;   //!
   TBranch        *b_pileupInfo_BX0_numPUInteractions;   //!
   TBranch        *b_pileupInfo_BX0_numTrueInteractions;   //!
   TBranch        *b_pileupInfo_BX0_max_pT_hats;   //!
   TBranch        *b_pileupInfo_BX0_n_pThat000to020;   //!
   TBranch        *b_pileupInfo_BX0_n_pThat020to030;   //!
   TBranch        *b_pileupInfo_BX0_n_pThat030to050;   //!
   TBranch        *b_pileupInfo_BX0_n_pThat050to080;   //!
   TBranch        *b_pileupInfo_BX0_n_pThat080to120;   //!
   TBranch        *b_pileupInfo_BX0_n_pThat120to170;   //!
   TBranch        *b_pileupInfo_BX0_n_pThat170to300;   //!
   TBranch        *b_pileupInfo_BX0_n_pThat300to470;   //!
   TBranch        *b_pileupInfo_BX0_n_pThat470to600;   //!
   TBranch        *b_pileupInfo_BX0_n_pThat600toInf;   //!
   TBranch        *b_MC_JME;   //!
   TBranch        *b_HLT_AK4PFPuppiJet520;   //!
   TBranch        *b_HLT_PFPuppiHT1070;   //!
   TBranch        *b_HLT_PFPuppiMETTypeOne140_PFPuppiMHT140;   //!
   TBranch        *b_fixedGridRhoFastjetAllTmp;   //!
   TBranch        *b_hltPixelClustersMultiplicity;   //!
   TBranch        *b_hltPixelVerticesMultiplicity;   //!
   TBranch        *b_hltPrimaryVerticesMultiplicity;   //!
   TBranch        *b_hltPrimaryVertices_tracksSize;   //!
   TBranch        *b_hltPrimaryVertices_isFake;   //!
   TBranch        *b_hltPrimaryVertices_chi2;   //!
   TBranch        *b_hltPrimaryVertices_ndof;   //!
   TBranch        *b_hltPrimaryVertices_x;   //!
   TBranch        *b_hltPrimaryVertices_y;   //!
   TBranch        *b_hltPrimaryVertices_z;   //!
   TBranch        *b_hltPrimaryVertices_xError;   //!
   TBranch        *b_hltPrimaryVertices_yError;   //!
   TBranch        *b_hltPrimaryVertices_zError;   //!
   TBranch        *b_genParticles_pdgId;   //!
   TBranch        *b_genParticles_status;   //!
   TBranch        *b_genParticles_statusFlags;   //!
   TBranch        *b_genParticles_pt;   //!
   TBranch        *b_genParticles_eta;   //!
   TBranch        *b_genParticles_phi;   //!
   TBranch        *b_genParticles_mass;   //!
   TBranch        *b_genParticles_vx;   //!
   TBranch        *b_genParticles_vy;   //!
   TBranch        *b_genParticles_vz;   //!
   TBranch        *b_genParticles_motherIndices;   //!
   TBranch        *b_genParticles_daughterIndices;   //!
   TBranch        *b_ak4GenJetsNoNu_pt;   //!
   TBranch        *b_ak4GenJetsNoNu_eta;   //!
   TBranch        *b_ak4GenJetsNoNu_phi;   //!
   TBranch        *b_ak4GenJetsNoNu_mass;   //!
   TBranch        *b_ak4GenJetsNoNu_numberOfDaughters;   //!
   TBranch        *b_ak4GenJetsNoNu_chargedHadronEnergyFraction;   //!
   TBranch        *b_ak4GenJetsNoNu_neutralHadronEnergyFraction;   //!
   TBranch        *b_ak4GenJetsNoNu_electronEnergyFraction;   //!
   TBranch        *b_ak4GenJetsNoNu_photonEnergyFraction;   //!
   TBranch        *b_ak4GenJetsNoNu_muonEnergyFraction;   //!
   TBranch        *b_ak4GenJetsNoNu_chargedHadronMultiplicity;   //!
   TBranch        *b_ak4GenJetsNoNu_neutralHadronMultiplicity;   //!
   TBranch        *b_ak4GenJetsNoNu_electronMultiplicity;   //!
   TBranch        *b_ak4GenJetsNoNu_photonMultiplicity;   //!
   TBranch        *b_ak4GenJetsNoNu_muonMultiplicity;   //!
   TBranch        *b_ak4GenJetsNoNu_CandidateVz;   //!
   TBranch        *b_ak4GenJetsNoNu_CandidatePdgId;   //!
   TBranch        *b_ak4GenJetsNoNu_CandidateMass;   //!
   TBranch        *b_ak8GenJetsNoNu_pt;   //!
   TBranch        *b_ak8GenJetsNoNu_eta;   //!
   TBranch        *b_ak8GenJetsNoNu_phi;   //!
   TBranch        *b_ak8GenJetsNoNu_mass;   //!
   TBranch        *b_ak8GenJetsNoNu_numberOfDaughters;   //!
   TBranch        *b_ak8GenJetsNoNu_chargedHadronEnergyFraction;   //!
   TBranch        *b_ak8GenJetsNoNu_neutralHadronEnergyFraction;   //!
   TBranch        *b_ak8GenJetsNoNu_electronEnergyFraction;   //!
   TBranch        *b_ak8GenJetsNoNu_photonEnergyFraction;   //!
   TBranch        *b_ak8GenJetsNoNu_muonEnergyFraction;   //!
   TBranch        *b_ak8GenJetsNoNu_chargedHadronMultiplicity;   //!
   TBranch        *b_ak8GenJetsNoNu_neutralHadronMultiplicity;   //!
   TBranch        *b_ak8GenJetsNoNu_electronMultiplicity;   //!
   TBranch        *b_ak8GenJetsNoNu_photonMultiplicity;   //!
   TBranch        *b_ak8GenJetsNoNu_muonMultiplicity;   //!
   TBranch        *b_ak8GenJetsNoNu_CandidateVz;   //!
   TBranch        *b_ak8GenJetsNoNu_CandidatePdgId;   //!
   TBranch        *b_ak8GenJetsNoNu_CandidateMass;   //!
   TBranch        *b_hltAK8PFPuppiSoftDropJets_energy;   //!
   TBranch        *b_hltAK8PFPuppiSoftDropJets_pt;   //!
   TBranch        *b_hltAK8PFPuppiSoftDropJets_eta;   //!
   TBranch        *b_hltAK8PFPuppiSoftDropJets_phi;   //!
   TBranch        *b_hltAK8PFPuppiSoftDropJets_mass;   //!
   TBranch        *b_hltAK8PFPuppiSoftDropJets_jetArea;   //!
   TBranch        *b_hltAK8PFPuppiSoftDropJets_numberOfDaughters;   //!
   TBranch        *b_hltAK4PFCHSJets_energy;   //!
   TBranch        *b_hltAK4PFCHSJets_pt;   //!
   TBranch        *b_hltAK4PFCHSJets_eta;   //!
   TBranch        *b_hltAK4PFCHSJets_phi;   //!
   TBranch        *b_hltAK4PFCHSJets_mass;   //!
   TBranch        *b_hltAK4PFCHSJets_jesc;   //!
   TBranch        *b_hltAK4PFCHSJets_jetArea;   //!
   TBranch        *b_hltAK4PFCHSJets_numberOfDaughters;   //!
   TBranch        *b_hltAK4PFCHSJets_chargedHadronEnergyFraction;   //!
   TBranch        *b_hltAK4PFCHSJets_neutralHadronEnergyFraction;   //!
   TBranch        *b_hltAK4PFCHSJets_electronEnergyFraction;   //!
   TBranch        *b_hltAK4PFCHSJets_photonEnergyFraction;   //!
   TBranch        *b_hltAK4PFCHSJets_muonEnergyFraction;   //!
   TBranch        *b_hltAK4PFCHSJets_chargedHadronMultiplicity;   //!
   TBranch        *b_hltAK4PFCHSJets_neutralHadronMultiplicity;   //!
   TBranch        *b_hltAK4PFCHSJets_electronMultiplicity;   //!
   TBranch        *b_hltAK4PFCHSJets_photonMultiplicity;   //!
   TBranch        *b_hltAK4PFCHSJets_muonMultiplicity;   //!
   TBranch        *b_hltAK4PFJets_energy;   //!
   TBranch        *b_hltAK4PFJets_pt;   //!
   TBranch        *b_hltAK4PFJets_eta;   //!
   TBranch        *b_hltAK4PFJets_phi;   //!
   TBranch        *b_hltAK4PFJets_mass;   //!
   TBranch        *b_hltAK4PFJets_jesc;   //!
   TBranch        *b_hltAK4PFJets_jetArea;   //!
   TBranch        *b_hltAK4PFJets_numberOfDaughters;   //!
   TBranch        *b_hltAK4PFJets_chargedHadronEnergyFraction;   //!
   TBranch        *b_hltAK4PFJets_neutralHadronEnergyFraction;   //!
   TBranch        *b_hltAK4PFJets_electronEnergyFraction;   //!
   TBranch        *b_hltAK4PFJets_photonEnergyFraction;   //!
   TBranch        *b_hltAK4PFJets_muonEnergyFraction;   //!
   TBranch        *b_hltAK4PFJets_chargedHadronMultiplicity;   //!
   TBranch        *b_hltAK4PFJets_neutralHadronMultiplicity;   //!
   TBranch        *b_hltAK4PFJets_electronMultiplicity;   //!
   TBranch        *b_hltAK4PFJets_photonMultiplicity;   //!
   TBranch        *b_hltAK4PFJets_muonMultiplicity;   //!
   TBranch        *b_hltAK4PFPuppiJets_energy;   //!
   TBranch        *b_hltAK4PFPuppiJets_pt;   //!
   TBranch        *b_hltAK4PFPuppiJets_eta;   //!
   TBranch        *b_hltAK4PFPuppiJets_phi;   //!
   TBranch        *b_hltAK4PFPuppiJets_mass;   //!
   TBranch        *b_hltAK4PFPuppiJets_jesc;   //!
   TBranch        *b_hltAK4PFPuppiJets_jetArea;   //!
   TBranch        *b_hltAK4PFPuppiJets_numberOfDaughters;   //!
   TBranch        *b_hltAK4PFPuppiJets_chargedHadronEnergyFraction;   //!
   TBranch        *b_hltAK4PFPuppiJets_neutralHadronEnergyFraction;   //!
   TBranch        *b_hltAK4PFPuppiJets_electronEnergyFraction;   //!
   TBranch        *b_hltAK4PFPuppiJets_photonEnergyFraction;   //!
   TBranch        *b_hltAK4PFPuppiJets_muonEnergyFraction;   //!
   TBranch        *b_hltAK4PFPuppiJets_chargedHadronMultiplicity;   //!
   TBranch        *b_hltAK4PFPuppiJets_neutralHadronMultiplicity;   //!
   TBranch        *b_hltAK4PFPuppiJets_electronMultiplicity;   //!
   TBranch        *b_hltAK4PFPuppiJets_photonMultiplicity;   //!
   TBranch        *b_hltAK4PFPuppiJets_muonMultiplicity;   //!
   TBranch        *b_hltAK4PFPuppiJetsCorrected_energy;   //!
   TBranch        *b_hltAK4PFPuppiJetsCorrected_pt;   //!
   TBranch        *b_hltAK4PFPuppiJetsCorrected_eta;   //!
   TBranch        *b_hltAK4PFPuppiJetsCorrected_phi;   //!
   TBranch        *b_hltAK4PFPuppiJetsCorrected_mass;   //!
   TBranch        *b_hltAK4PFPuppiJetsCorrected_jesc;   //!
   TBranch        *b_hltAK4PFPuppiJetsCorrected_jetArea;   //!
   TBranch        *b_hltAK4PFPuppiJetsCorrected_numberOfDaughters;   //!
   TBranch        *b_hltAK4PFPuppiJetsCorrected_chargedHadronEnergyFraction;   //!
   TBranch        *b_hltAK4PFPuppiJetsCorrected_neutralHadronEnergyFraction;   //!
   TBranch        *b_hltAK4PFPuppiJetsCorrected_electronEnergyFraction;   //!
   TBranch        *b_hltAK4PFPuppiJetsCorrected_photonEnergyFraction;   //!
   TBranch        *b_hltAK4PFPuppiJetsCorrected_muonEnergyFraction;   //!
   TBranch        *b_hltAK4PFPuppiJetsCorrected_chargedHadronMultiplicity;   //!
   TBranch        *b_hltAK4PFPuppiJetsCorrected_neutralHadronMultiplicity;   //!
   TBranch        *b_hltAK4PFPuppiJetsCorrected_electronMultiplicity;   //!
   TBranch        *b_hltAK4PFPuppiJetsCorrected_photonMultiplicity;   //!
   TBranch        *b_hltAK4PFPuppiJetsCorrected_muonMultiplicity;   //!
   TBranch        *b_hltAK8PFCHSJets_energy;   //!
   TBranch        *b_hltAK8PFCHSJets_pt;   //!
   TBranch        *b_hltAK8PFCHSJets_eta;   //!
   TBranch        *b_hltAK8PFCHSJets_phi;   //!
   TBranch        *b_hltAK8PFCHSJets_mass;   //!
   TBranch        *b_hltAK8PFCHSJets_jesc;   //!
   TBranch        *b_hltAK8PFCHSJets_jetArea;   //!
   TBranch        *b_hltAK8PFCHSJets_numberOfDaughters;   //!
   TBranch        *b_hltAK8PFCHSJets_chargedHadronEnergyFraction;   //!
   TBranch        *b_hltAK8PFCHSJets_neutralHadronEnergyFraction;   //!
   TBranch        *b_hltAK8PFCHSJets_electronEnergyFraction;   //!
   TBranch        *b_hltAK8PFCHSJets_photonEnergyFraction;   //!
   TBranch        *b_hltAK8PFCHSJets_muonEnergyFraction;   //!
   TBranch        *b_hltAK8PFCHSJets_chargedHadronMultiplicity;   //!
   TBranch        *b_hltAK8PFCHSJets_neutralHadronMultiplicity;   //!
   TBranch        *b_hltAK8PFCHSJets_electronMultiplicity;   //!
   TBranch        *b_hltAK8PFCHSJets_photonMultiplicity;   //!
   TBranch        *b_hltAK8PFCHSJets_muonMultiplicity;   //!
   TBranch        *b_hltAK8PFCHSJetsCorrected_energy;   //!
   TBranch        *b_hltAK8PFCHSJetsCorrected_pt;   //!
   TBranch        *b_hltAK8PFCHSJetsCorrected_eta;   //!
   TBranch        *b_hltAK8PFCHSJetsCorrected_phi;   //!
   TBranch        *b_hltAK8PFCHSJetsCorrected_mass;   //!
   TBranch        *b_hltAK8PFCHSJetsCorrected_jesc;   //!
   TBranch        *b_hltAK8PFCHSJetsCorrected_jetArea;   //!
   TBranch        *b_hltAK8PFCHSJetsCorrected_numberOfDaughters;   //!
   TBranch        *b_hltAK8PFCHSJetsCorrected_chargedHadronEnergyFraction;   //!
   TBranch        *b_hltAK8PFCHSJetsCorrected_neutralHadronEnergyFraction;   //!
   TBranch        *b_hltAK8PFCHSJetsCorrected_electronEnergyFraction;   //!
   TBranch        *b_hltAK8PFCHSJetsCorrected_photonEnergyFraction;   //!
   TBranch        *b_hltAK8PFCHSJetsCorrected_muonEnergyFraction;   //!
   TBranch        *b_hltAK8PFCHSJetsCorrected_chargedHadronMultiplicity;   //!
   TBranch        *b_hltAK8PFCHSJetsCorrected_neutralHadronMultiplicity;   //!
   TBranch        *b_hltAK8PFCHSJetsCorrected_electronMultiplicity;   //!
   TBranch        *b_hltAK8PFCHSJetsCorrected_photonMultiplicity;   //!
   TBranch        *b_hltAK8PFCHSJetsCorrected_muonMultiplicity;   //!
   TBranch        *b_hltAK8PFJets_energy;   //!
   TBranch        *b_hltAK8PFJets_pt;   //!
   TBranch        *b_hltAK8PFJets_eta;   //!
   TBranch        *b_hltAK8PFJets_phi;   //!
   TBranch        *b_hltAK8PFJets_mass;   //!
   TBranch        *b_hltAK8PFJets_jesc;   //!
   TBranch        *b_hltAK8PFJets_jetArea;   //!
   TBranch        *b_hltAK8PFJets_numberOfDaughters;   //!
   TBranch        *b_hltAK8PFJets_chargedHadronEnergyFraction;   //!
   TBranch        *b_hltAK8PFJets_neutralHadronEnergyFraction;   //!
   TBranch        *b_hltAK8PFJets_electronEnergyFraction;   //!
   TBranch        *b_hltAK8PFJets_photonEnergyFraction;   //!
   TBranch        *b_hltAK8PFJets_muonEnergyFraction;   //!
   TBranch        *b_hltAK8PFJets_chargedHadronMultiplicity;   //!
   TBranch        *b_hltAK8PFJets_neutralHadronMultiplicity;   //!
   TBranch        *b_hltAK8PFJets_electronMultiplicity;   //!
   TBranch        *b_hltAK8PFJets_photonMultiplicity;   //!
   TBranch        *b_hltAK8PFJets_muonMultiplicity;   //!
   TBranch        *b_hltAK8PFJetsCorrected_energy;   //!
   TBranch        *b_hltAK8PFJetsCorrected_pt;   //!
   TBranch        *b_hltAK8PFJetsCorrected_eta;   //!
   TBranch        *b_hltAK8PFJetsCorrected_phi;   //!
   TBranch        *b_hltAK8PFJetsCorrected_mass;   //!
   TBranch        *b_hltAK8PFJetsCorrected_jesc;   //!
   TBranch        *b_hltAK8PFJetsCorrected_jetArea;   //!
   TBranch        *b_hltAK8PFJetsCorrected_numberOfDaughters;   //!
   TBranch        *b_hltAK8PFJetsCorrected_chargedHadronEnergyFraction;   //!
   TBranch        *b_hltAK8PFJetsCorrected_neutralHadronEnergyFraction;   //!
   TBranch        *b_hltAK8PFJetsCorrected_electronEnergyFraction;   //!
   TBranch        *b_hltAK8PFJetsCorrected_photonEnergyFraction;   //!
   TBranch        *b_hltAK8PFJetsCorrected_muonEnergyFraction;   //!
   TBranch        *b_hltAK8PFJetsCorrected_chargedHadronMultiplicity;   //!
   TBranch        *b_hltAK8PFJetsCorrected_neutralHadronMultiplicity;   //!
   TBranch        *b_hltAK8PFJetsCorrected_electronMultiplicity;   //!
   TBranch        *b_hltAK8PFJetsCorrected_photonMultiplicity;   //!
   TBranch        *b_hltAK8PFJetsCorrected_muonMultiplicity;   //!
   TBranch        *b_hltAK8PFPuppiJets_energy;   //!
   TBranch        *b_hltAK8PFPuppiJets_pt;   //!
   TBranch        *b_hltAK8PFPuppiJets_eta;   //!
   TBranch        *b_hltAK8PFPuppiJets_phi;   //!
   TBranch        *b_hltAK8PFPuppiJets_mass;   //!
   TBranch        *b_hltAK8PFPuppiJets_jesc;   //!
   TBranch        *b_hltAK8PFPuppiJets_jetArea;   //!
   TBranch        *b_hltAK8PFPuppiJets_numberOfDaughters;   //!
   TBranch        *b_hltAK8PFPuppiJets_chargedHadronEnergyFraction;   //!
   TBranch        *b_hltAK8PFPuppiJets_neutralHadronEnergyFraction;   //!
   TBranch        *b_hltAK8PFPuppiJets_electronEnergyFraction;   //!
   TBranch        *b_hltAK8PFPuppiJets_photonEnergyFraction;   //!
   TBranch        *b_hltAK8PFPuppiJets_muonEnergyFraction;   //!
   TBranch        *b_hltAK8PFPuppiJets_chargedHadronMultiplicity;   //!
   TBranch        *b_hltAK8PFPuppiJets_neutralHadronMultiplicity;   //!
   TBranch        *b_hltAK8PFPuppiJets_electronMultiplicity;   //!
   TBranch        *b_hltAK8PFPuppiJets_photonMultiplicity;   //!
   TBranch        *b_hltAK8PFPuppiJets_muonMultiplicity;   //!
   TBranch        *b_hltAK8PFPuppiJetsCorrected_energy;   //!
   TBranch        *b_hltAK8PFPuppiJetsCorrected_pt;   //!
   TBranch        *b_hltAK8PFPuppiJetsCorrected_eta;   //!
   TBranch        *b_hltAK8PFPuppiJetsCorrected_phi;   //!
   TBranch        *b_hltAK8PFPuppiJetsCorrected_mass;   //!
   TBranch        *b_hltAK8PFPuppiJetsCorrected_jesc;   //!
   TBranch        *b_hltAK8PFPuppiJetsCorrected_jetArea;   //!
   TBranch        *b_hltAK8PFPuppiJetsCorrected_numberOfDaughters;   //!
   TBranch        *b_hltAK8PFPuppiJetsCorrected_chargedHadronEnergyFraction;   //!
   TBranch        *b_hltAK8PFPuppiJetsCorrected_neutralHadronEnergyFraction;   //!
   TBranch        *b_hltAK8PFPuppiJetsCorrected_electronEnergyFraction;   //!
   TBranch        *b_hltAK8PFPuppiJetsCorrected_photonEnergyFraction;   //!
   TBranch        *b_hltAK8PFPuppiJetsCorrected_muonEnergyFraction;   //!
   TBranch        *b_hltAK8PFPuppiJetsCorrected_chargedHadronMultiplicity;   //!
   TBranch        *b_hltAK8PFPuppiJetsCorrected_neutralHadronMultiplicity;   //!
   TBranch        *b_hltAK8PFPuppiJetsCorrected_electronMultiplicity;   //!
   TBranch        *b_hltAK8PFPuppiJetsCorrected_photonMultiplicity;   //!
   TBranch        *b_hltAK8PFPuppiJetsCorrected_muonMultiplicity;   //!
   TBranch        *b_hltAK8PFPuppiSoftDropSubJets_energy;   //!
   TBranch        *b_hltAK8PFPuppiSoftDropSubJets_pt;   //!
   TBranch        *b_hltAK8PFPuppiSoftDropSubJets_eta;   //!
   TBranch        *b_hltAK8PFPuppiSoftDropSubJets_phi;   //!
   TBranch        *b_hltAK8PFPuppiSoftDropSubJets_mass;   //!
   TBranch        *b_hltAK8PFPuppiSoftDropSubJets_jesc;   //!
   TBranch        *b_hltAK8PFPuppiSoftDropSubJets_jetArea;   //!
   TBranch        *b_hltAK8PFPuppiSoftDropSubJets_numberOfDaughters;   //!
   TBranch        *b_hltAK8PFPuppiSoftDropSubJets_chargedHadronEnergyFraction;   //!
   TBranch        *b_hltAK8PFPuppiSoftDropSubJets_neutralHadronEnergyFraction;   //!
   TBranch        *b_hltAK8PFPuppiSoftDropSubJets_electronEnergyFraction;   //!
   TBranch        *b_hltAK8PFPuppiSoftDropSubJets_photonEnergyFraction;   //!
   TBranch        *b_hltAK8PFPuppiSoftDropSubJets_muonEnergyFraction;   //!
   TBranch        *b_hltAK8PFPuppiSoftDropSubJets_chargedHadronMultiplicity;   //!
   TBranch        *b_hltAK8PFPuppiSoftDropSubJets_neutralHadronMultiplicity;   //!
   TBranch        *b_hltAK8PFPuppiSoftDropSubJets_electronMultiplicity;   //!
   TBranch        *b_hltAK8PFPuppiSoftDropSubJets_photonMultiplicity;   //!
   TBranch        *b_hltAK8PFPuppiSoftDropSubJets_muonMultiplicity;   //!
   TBranch        *b_genMETTrue_pt;   //!
   TBranch        *b_genMETTrue_phi;   //!
   TBranch        *b_genMETTrue_sumEt;   //!
   TBranch        *b_genMETTrue_NeutralEMEtFraction;   //!
   TBranch        *b_genMETTrue_NeutralHadEtFraction;   //!
   TBranch        *b_genMETTrue_ChargedEMEtFraction;   //!
   TBranch        *b_genMETTrue_ChargedHadEtFraction;   //!
   TBranch        *b_genMETTrue_MuonEtFraction;   //!
   TBranch        *b_genMETTrue_InvisibleEtFraction;   //!
   TBranch        *b_hltCaloMET_pt;   //!
   TBranch        *b_hltCaloMET_phi;   //!
   TBranch        *b_hltCaloMET_sumEt;   //!
   TBranch        *b_hltPFMET_pt;   //!
   TBranch        *b_hltPFMET_phi;   //!
   TBranch        *b_hltPFMET_sumEt;   //!
   TBranch        *b_hltPFMET_NeutralEMFraction;   //!
   TBranch        *b_hltPFMET_NeutralHadEtFraction;   //!
   TBranch        *b_hltPFMET_ChargedEMEtFraction;   //!
   TBranch        *b_hltPFMET_ChargedHadEtFraction;   //!
   TBranch        *b_hltPFMET_MuonEtFraction;   //!
   TBranch        *b_hltPFMET_Type6EtFraction;   //!
   TBranch        *b_hltPFMET_Type7EtFraction;   //!
   TBranch        *b_hltPFPuppiMET_pt;   //!
   TBranch        *b_hltPFPuppiMET_phi;   //!
   TBranch        *b_hltPFPuppiMET_sumEt;   //!
   TBranch        *b_hltPFPuppiMET_NeutralEMFraction;   //!
   TBranch        *b_hltPFPuppiMET_NeutralHadEtFraction;   //!
   TBranch        *b_hltPFPuppiMET_ChargedEMEtFraction;   //!
   TBranch        *b_hltPFPuppiMET_ChargedHadEtFraction;   //!
   TBranch        *b_hltPFPuppiMET_MuonEtFraction;   //!
   TBranch        *b_hltPFPuppiMET_Type6EtFraction;   //!
   TBranch        *b_hltPFPuppiMET_Type7EtFraction;   //!
   TBranch        *b_hltPFPuppiMETTypeOne_pt;   //!
   TBranch        *b_hltPFPuppiMETTypeOne_phi;   //!
   TBranch        *b_hltPFPuppiMETTypeOne_sumEt;   //!
   TBranch        *b_hltPFPuppiMETTypeOne_NeutralEMFraction;   //!
   TBranch        *b_hltPFPuppiMETTypeOne_NeutralHadEtFraction;   //!
   TBranch        *b_hltPFPuppiMETTypeOne_ChargedEMEtFraction;   //!
   TBranch        *b_hltPFPuppiMETTypeOne_ChargedHadEtFraction;   //!
   TBranch        *b_hltPFPuppiMETTypeOne_MuonEtFraction;   //!
   TBranch        *b_hltPFPuppiMETTypeOne_Type6EtFraction;   //!
   TBranch        *b_hltPFPuppiMETTypeOne_Type7EtFraction;   //!

   JMETree(TTree *tree=0);
   virtual ~JMETree();
   virtual Int_t    Cut(Long64_t entry);
   virtual Int_t    GetEntry(Long64_t entry);
   virtual Long64_t LoadTree(Long64_t entry);
   virtual void     Init(TTree *tree);
   virtual void     Loop();
   virtual bool     Notify();
   virtual void     Show(Long64_t entry = -1);
};

#endif

#ifdef JMETree_cxx
JMETree::JMETree(TTree *tree) : fChain(0) 
{
// if parameter tree is not specified (or zero), connect the file
// used to generate this class and read the Tree.
   if (tree == 0) {
      TFile *f = (TFile*)gROOT->GetListOfFiles()->FindObject("/Users/seungkyuha/SK_Analysis_v2/ServiceWork/JetMETTrigger/Phase2_Study/AK8JetStudy_v1/Ntuples/20260814_v1/ntuple_merged_partial_ZtoTT.root");
      if (!f || !f->IsOpen()) {
         f = new TFile("/Users/seungkyuha/SK_Analysis_v2/ServiceWork/JetMETTrigger/Phase2_Study/AK8JetStudy_v1/Ntuples/20260814_v1/ntuple_merged_partial_ZtoTT.root");
      }
      TDirectory * dir = (TDirectory*)f->Get("/Users/seungkyuha/SK_Analysis_v2/ServiceWork/JetMETTrigger/Phase2_Study/AK8JetStudy_v1/Ntuples/20260814_v1/ntuple_merged_partial_ZtoTT.root:/JMETriggerNTuple");
      dir->GetObject("Events",tree);

   }
   Init(tree);
}

JMETree::~JMETree()
{
   if (!fChain) return;
   delete fChain->GetCurrentFile();
}

Int_t JMETree::GetEntry(Long64_t entry)
{
// Read contents of entry.
   if (!fChain) return 0;
   return fChain->GetEntry(entry);
}
Long64_t JMETree::LoadTree(Long64_t entry)
{
// Set the environment to read one entry
   if (!fChain) return -5;
   Long64_t centry = fChain->LoadTree(entry);
   if (centry < 0) return centry;
   if (fChain->GetTreeNumber() != fCurrent) {
      fCurrent = fChain->GetTreeNumber();
      Notify();
   }
   return centry;
}

void JMETree::Init(TTree *tree)
{
   // The Init() function is called when the selector needs to initialize
   // a new tree or chain. Typically here the branch addresses and branch
   // pointers of the tree will be set.
   // It is normally not necessary to make changes to the generated
   // code, but the routine can be extended by the user if needed.

   // Set object pointer
   hltPrimaryVertices_tracksSize = 0;
   hltPrimaryVertices_isFake = 0;
   hltPrimaryVertices_chi2 = 0;
   hltPrimaryVertices_ndof = 0;
   hltPrimaryVertices_x = 0;
   hltPrimaryVertices_y = 0;
   hltPrimaryVertices_z = 0;
   hltPrimaryVertices_xError = 0;
   hltPrimaryVertices_yError = 0;
   hltPrimaryVertices_zError = 0;
   genParticles_pdgId = 0;
   genParticles_status = 0;
   genParticles_statusFlags = 0;
   genParticles_pt = 0;
   genParticles_eta = 0;
   genParticles_phi = 0;
   genParticles_mass = 0;
   genParticles_vx = 0;
   genParticles_vy = 0;
   genParticles_vz = 0;
   genParticles_motherIndices = 0;
   genParticles_daughterIndices = 0;
   ak4GenJetsNoNu_pt = 0;
   ak4GenJetsNoNu_eta = 0;
   ak4GenJetsNoNu_phi = 0;
   ak4GenJetsNoNu_mass = 0;
   ak4GenJetsNoNu_numberOfDaughters = 0;
   ak4GenJetsNoNu_chargedHadronEnergyFraction = 0;
   ak4GenJetsNoNu_neutralHadronEnergyFraction = 0;
   ak4GenJetsNoNu_electronEnergyFraction = 0;
   ak4GenJetsNoNu_photonEnergyFraction = 0;
   ak4GenJetsNoNu_muonEnergyFraction = 0;
   ak4GenJetsNoNu_chargedHadronMultiplicity = 0;
   ak4GenJetsNoNu_neutralHadronMultiplicity = 0;
   ak4GenJetsNoNu_electronMultiplicity = 0;
   ak4GenJetsNoNu_photonMultiplicity = 0;
   ak4GenJetsNoNu_muonMultiplicity = 0;
   ak4GenJetsNoNu_CandidateVz = 0;
   ak4GenJetsNoNu_CandidatePdgId = 0;
   ak4GenJetsNoNu_CandidateMass = 0;
   ak8GenJetsNoNu_pt = 0;
   ak8GenJetsNoNu_eta = 0;
   ak8GenJetsNoNu_phi = 0;
   ak8GenJetsNoNu_mass = 0;
   ak8GenJetsNoNu_numberOfDaughters = 0;
   ak8GenJetsNoNu_chargedHadronEnergyFraction = 0;
   ak8GenJetsNoNu_neutralHadronEnergyFraction = 0;
   ak8GenJetsNoNu_electronEnergyFraction = 0;
   ak8GenJetsNoNu_photonEnergyFraction = 0;
   ak8GenJetsNoNu_muonEnergyFraction = 0;
   ak8GenJetsNoNu_chargedHadronMultiplicity = 0;
   ak8GenJetsNoNu_neutralHadronMultiplicity = 0;
   ak8GenJetsNoNu_electronMultiplicity = 0;
   ak8GenJetsNoNu_photonMultiplicity = 0;
   ak8GenJetsNoNu_muonMultiplicity = 0;
   ak8GenJetsNoNu_CandidateVz = 0;
   ak8GenJetsNoNu_CandidatePdgId = 0;
   ak8GenJetsNoNu_CandidateMass = 0;
   hltAK8PFPuppiSoftDropJets_energy = 0;
   hltAK8PFPuppiSoftDropJets_pt = 0;
   hltAK8PFPuppiSoftDropJets_eta = 0;
   hltAK8PFPuppiSoftDropJets_phi = 0;
   hltAK8PFPuppiSoftDropJets_mass = 0;
   hltAK8PFPuppiSoftDropJets_jetArea = 0;
   hltAK8PFPuppiSoftDropJets_numberOfDaughters = 0;
   hltAK4PFCHSJets_energy = 0;
   hltAK4PFCHSJets_pt = 0;
   hltAK4PFCHSJets_eta = 0;
   hltAK4PFCHSJets_phi = 0;
   hltAK4PFCHSJets_mass = 0;
   hltAK4PFCHSJets_jesc = 0;
   hltAK4PFCHSJets_jetArea = 0;
   hltAK4PFCHSJets_numberOfDaughters = 0;
   hltAK4PFCHSJets_chargedHadronEnergyFraction = 0;
   hltAK4PFCHSJets_neutralHadronEnergyFraction = 0;
   hltAK4PFCHSJets_electronEnergyFraction = 0;
   hltAK4PFCHSJets_photonEnergyFraction = 0;
   hltAK4PFCHSJets_muonEnergyFraction = 0;
   hltAK4PFCHSJets_chargedHadronMultiplicity = 0;
   hltAK4PFCHSJets_neutralHadronMultiplicity = 0;
   hltAK4PFCHSJets_electronMultiplicity = 0;
   hltAK4PFCHSJets_photonMultiplicity = 0;
   hltAK4PFCHSJets_muonMultiplicity = 0;
   hltAK4PFJets_energy = 0;
   hltAK4PFJets_pt = 0;
   hltAK4PFJets_eta = 0;
   hltAK4PFJets_phi = 0;
   hltAK4PFJets_mass = 0;
   hltAK4PFJets_jesc = 0;
   hltAK4PFJets_jetArea = 0;
   hltAK4PFJets_numberOfDaughters = 0;
   hltAK4PFJets_chargedHadronEnergyFraction = 0;
   hltAK4PFJets_neutralHadronEnergyFraction = 0;
   hltAK4PFJets_electronEnergyFraction = 0;
   hltAK4PFJets_photonEnergyFraction = 0;
   hltAK4PFJets_muonEnergyFraction = 0;
   hltAK4PFJets_chargedHadronMultiplicity = 0;
   hltAK4PFJets_neutralHadronMultiplicity = 0;
   hltAK4PFJets_electronMultiplicity = 0;
   hltAK4PFJets_photonMultiplicity = 0;
   hltAK4PFJets_muonMultiplicity = 0;
   hltAK4PFPuppiJets_energy = 0;
   hltAK4PFPuppiJets_pt = 0;
   hltAK4PFPuppiJets_eta = 0;
   hltAK4PFPuppiJets_phi = 0;
   hltAK4PFPuppiJets_mass = 0;
   hltAK4PFPuppiJets_jesc = 0;
   hltAK4PFPuppiJets_jetArea = 0;
   hltAK4PFPuppiJets_numberOfDaughters = 0;
   hltAK4PFPuppiJets_chargedHadronEnergyFraction = 0;
   hltAK4PFPuppiJets_neutralHadronEnergyFraction = 0;
   hltAK4PFPuppiJets_electronEnergyFraction = 0;
   hltAK4PFPuppiJets_photonEnergyFraction = 0;
   hltAK4PFPuppiJets_muonEnergyFraction = 0;
   hltAK4PFPuppiJets_chargedHadronMultiplicity = 0;
   hltAK4PFPuppiJets_neutralHadronMultiplicity = 0;
   hltAK4PFPuppiJets_electronMultiplicity = 0;
   hltAK4PFPuppiJets_photonMultiplicity = 0;
   hltAK4PFPuppiJets_muonMultiplicity = 0;
   hltAK4PFPuppiJetsCorrected_energy = 0;
   hltAK4PFPuppiJetsCorrected_pt = 0;
   hltAK4PFPuppiJetsCorrected_eta = 0;
   hltAK4PFPuppiJetsCorrected_phi = 0;
   hltAK4PFPuppiJetsCorrected_mass = 0;
   hltAK4PFPuppiJetsCorrected_jesc = 0;
   hltAK4PFPuppiJetsCorrected_jetArea = 0;
   hltAK4PFPuppiJetsCorrected_numberOfDaughters = 0;
   hltAK4PFPuppiJetsCorrected_chargedHadronEnergyFraction = 0;
   hltAK4PFPuppiJetsCorrected_neutralHadronEnergyFraction = 0;
   hltAK4PFPuppiJetsCorrected_electronEnergyFraction = 0;
   hltAK4PFPuppiJetsCorrected_photonEnergyFraction = 0;
   hltAK4PFPuppiJetsCorrected_muonEnergyFraction = 0;
   hltAK4PFPuppiJetsCorrected_chargedHadronMultiplicity = 0;
   hltAK4PFPuppiJetsCorrected_neutralHadronMultiplicity = 0;
   hltAK4PFPuppiJetsCorrected_electronMultiplicity = 0;
   hltAK4PFPuppiJetsCorrected_photonMultiplicity = 0;
   hltAK4PFPuppiJetsCorrected_muonMultiplicity = 0;
   hltAK8PFCHSJets_energy = 0;
   hltAK8PFCHSJets_pt = 0;
   hltAK8PFCHSJets_eta = 0;
   hltAK8PFCHSJets_phi = 0;
   hltAK8PFCHSJets_mass = 0;
   hltAK8PFCHSJets_jesc = 0;
   hltAK8PFCHSJets_jetArea = 0;
   hltAK8PFCHSJets_numberOfDaughters = 0;
   hltAK8PFCHSJets_chargedHadronEnergyFraction = 0;
   hltAK8PFCHSJets_neutralHadronEnergyFraction = 0;
   hltAK8PFCHSJets_electronEnergyFraction = 0;
   hltAK8PFCHSJets_photonEnergyFraction = 0;
   hltAK8PFCHSJets_muonEnergyFraction = 0;
   hltAK8PFCHSJets_chargedHadronMultiplicity = 0;
   hltAK8PFCHSJets_neutralHadronMultiplicity = 0;
   hltAK8PFCHSJets_electronMultiplicity = 0;
   hltAK8PFCHSJets_photonMultiplicity = 0;
   hltAK8PFCHSJets_muonMultiplicity = 0;
   hltAK8PFCHSJetsCorrected_energy = 0;
   hltAK8PFCHSJetsCorrected_pt = 0;
   hltAK8PFCHSJetsCorrected_eta = 0;
   hltAK8PFCHSJetsCorrected_phi = 0;
   hltAK8PFCHSJetsCorrected_mass = 0;
   hltAK8PFCHSJetsCorrected_jesc = 0;
   hltAK8PFCHSJetsCorrected_jetArea = 0;
   hltAK8PFCHSJetsCorrected_numberOfDaughters = 0;
   hltAK8PFCHSJetsCorrected_chargedHadronEnergyFraction = 0;
   hltAK8PFCHSJetsCorrected_neutralHadronEnergyFraction = 0;
   hltAK8PFCHSJetsCorrected_electronEnergyFraction = 0;
   hltAK8PFCHSJetsCorrected_photonEnergyFraction = 0;
   hltAK8PFCHSJetsCorrected_muonEnergyFraction = 0;
   hltAK8PFCHSJetsCorrected_chargedHadronMultiplicity = 0;
   hltAK8PFCHSJetsCorrected_neutralHadronMultiplicity = 0;
   hltAK8PFCHSJetsCorrected_electronMultiplicity = 0;
   hltAK8PFCHSJetsCorrected_photonMultiplicity = 0;
   hltAK8PFCHSJetsCorrected_muonMultiplicity = 0;
   hltAK8PFJets_energy = 0;
   hltAK8PFJets_pt = 0;
   hltAK8PFJets_eta = 0;
   hltAK8PFJets_phi = 0;
   hltAK8PFJets_mass = 0;
   hltAK8PFJets_jesc = 0;
   hltAK8PFJets_jetArea = 0;
   hltAK8PFJets_numberOfDaughters = 0;
   hltAK8PFJets_chargedHadronEnergyFraction = 0;
   hltAK8PFJets_neutralHadronEnergyFraction = 0;
   hltAK8PFJets_electronEnergyFraction = 0;
   hltAK8PFJets_photonEnergyFraction = 0;
   hltAK8PFJets_muonEnergyFraction = 0;
   hltAK8PFJets_chargedHadronMultiplicity = 0;
   hltAK8PFJets_neutralHadronMultiplicity = 0;
   hltAK8PFJets_electronMultiplicity = 0;
   hltAK8PFJets_photonMultiplicity = 0;
   hltAK8PFJets_muonMultiplicity = 0;
   hltAK8PFJetsCorrected_energy = 0;
   hltAK8PFJetsCorrected_pt = 0;
   hltAK8PFJetsCorrected_eta = 0;
   hltAK8PFJetsCorrected_phi = 0;
   hltAK8PFJetsCorrected_mass = 0;
   hltAK8PFJetsCorrected_jesc = 0;
   hltAK8PFJetsCorrected_jetArea = 0;
   hltAK8PFJetsCorrected_numberOfDaughters = 0;
   hltAK8PFJetsCorrected_chargedHadronEnergyFraction = 0;
   hltAK8PFJetsCorrected_neutralHadronEnergyFraction = 0;
   hltAK8PFJetsCorrected_electronEnergyFraction = 0;
   hltAK8PFJetsCorrected_photonEnergyFraction = 0;
   hltAK8PFJetsCorrected_muonEnergyFraction = 0;
   hltAK8PFJetsCorrected_chargedHadronMultiplicity = 0;
   hltAK8PFJetsCorrected_neutralHadronMultiplicity = 0;
   hltAK8PFJetsCorrected_electronMultiplicity = 0;
   hltAK8PFJetsCorrected_photonMultiplicity = 0;
   hltAK8PFJetsCorrected_muonMultiplicity = 0;
   hltAK8PFPuppiJets_energy = 0;
   hltAK8PFPuppiJets_pt = 0;
   hltAK8PFPuppiJets_eta = 0;
   hltAK8PFPuppiJets_phi = 0;
   hltAK8PFPuppiJets_mass = 0;
   hltAK8PFPuppiJets_jesc = 0;
   hltAK8PFPuppiJets_jetArea = 0;
   hltAK8PFPuppiJets_numberOfDaughters = 0;
   hltAK8PFPuppiJets_chargedHadronEnergyFraction = 0;
   hltAK8PFPuppiJets_neutralHadronEnergyFraction = 0;
   hltAK8PFPuppiJets_electronEnergyFraction = 0;
   hltAK8PFPuppiJets_photonEnergyFraction = 0;
   hltAK8PFPuppiJets_muonEnergyFraction = 0;
   hltAK8PFPuppiJets_chargedHadronMultiplicity = 0;
   hltAK8PFPuppiJets_neutralHadronMultiplicity = 0;
   hltAK8PFPuppiJets_electronMultiplicity = 0;
   hltAK8PFPuppiJets_photonMultiplicity = 0;
   hltAK8PFPuppiJets_muonMultiplicity = 0;
   hltAK8PFPuppiJetsCorrected_energy = 0;
   hltAK8PFPuppiJetsCorrected_pt = 0;
   hltAK8PFPuppiJetsCorrected_eta = 0;
   hltAK8PFPuppiJetsCorrected_phi = 0;
   hltAK8PFPuppiJetsCorrected_mass = 0;
   hltAK8PFPuppiJetsCorrected_jesc = 0;
   hltAK8PFPuppiJetsCorrected_jetArea = 0;
   hltAK8PFPuppiJetsCorrected_numberOfDaughters = 0;
   hltAK8PFPuppiJetsCorrected_chargedHadronEnergyFraction = 0;
   hltAK8PFPuppiJetsCorrected_neutralHadronEnergyFraction = 0;
   hltAK8PFPuppiJetsCorrected_electronEnergyFraction = 0;
   hltAK8PFPuppiJetsCorrected_photonEnergyFraction = 0;
   hltAK8PFPuppiJetsCorrected_muonEnergyFraction = 0;
   hltAK8PFPuppiJetsCorrected_chargedHadronMultiplicity = 0;
   hltAK8PFPuppiJetsCorrected_neutralHadronMultiplicity = 0;
   hltAK8PFPuppiJetsCorrected_electronMultiplicity = 0;
   hltAK8PFPuppiJetsCorrected_photonMultiplicity = 0;
   hltAK8PFPuppiJetsCorrected_muonMultiplicity = 0;
   hltAK8PFPuppiSoftDropSubJets_energy = 0;
   hltAK8PFPuppiSoftDropSubJets_pt = 0;
   hltAK8PFPuppiSoftDropSubJets_eta = 0;
   hltAK8PFPuppiSoftDropSubJets_phi = 0;
   hltAK8PFPuppiSoftDropSubJets_mass = 0;
   hltAK8PFPuppiSoftDropSubJets_jesc = 0;
   hltAK8PFPuppiSoftDropSubJets_jetArea = 0;
   hltAK8PFPuppiSoftDropSubJets_numberOfDaughters = 0;
   hltAK8PFPuppiSoftDropSubJets_chargedHadronEnergyFraction = 0;
   hltAK8PFPuppiSoftDropSubJets_neutralHadronEnergyFraction = 0;
   hltAK8PFPuppiSoftDropSubJets_electronEnergyFraction = 0;
   hltAK8PFPuppiSoftDropSubJets_photonEnergyFraction = 0;
   hltAK8PFPuppiSoftDropSubJets_muonEnergyFraction = 0;
   hltAK8PFPuppiSoftDropSubJets_chargedHadronMultiplicity = 0;
   hltAK8PFPuppiSoftDropSubJets_neutralHadronMultiplicity = 0;
   hltAK8PFPuppiSoftDropSubJets_electronMultiplicity = 0;
   hltAK8PFPuppiSoftDropSubJets_photonMultiplicity = 0;
   hltAK8PFPuppiSoftDropSubJets_muonMultiplicity = 0;
   genMETTrue_pt = 0;
   genMETTrue_phi = 0;
   genMETTrue_sumEt = 0;
   genMETTrue_NeutralEMEtFraction = 0;
   genMETTrue_NeutralHadEtFraction = 0;
   genMETTrue_ChargedEMEtFraction = 0;
   genMETTrue_ChargedHadEtFraction = 0;
   genMETTrue_MuonEtFraction = 0;
   genMETTrue_InvisibleEtFraction = 0;
   hltCaloMET_pt = 0;
   hltCaloMET_phi = 0;
   hltCaloMET_sumEt = 0;
   hltPFMET_pt = 0;
   hltPFMET_phi = 0;
   hltPFMET_sumEt = 0;
   hltPFMET_NeutralEMFraction = 0;
   hltPFMET_NeutralHadEtFraction = 0;
   hltPFMET_ChargedEMEtFraction = 0;
   hltPFMET_ChargedHadEtFraction = 0;
   hltPFMET_MuonEtFraction = 0;
   hltPFMET_Type6EtFraction = 0;
   hltPFMET_Type7EtFraction = 0;
   hltPFPuppiMET_pt = 0;
   hltPFPuppiMET_phi = 0;
   hltPFPuppiMET_sumEt = 0;
   hltPFPuppiMET_NeutralEMFraction = 0;
   hltPFPuppiMET_NeutralHadEtFraction = 0;
   hltPFPuppiMET_ChargedEMEtFraction = 0;
   hltPFPuppiMET_ChargedHadEtFraction = 0;
   hltPFPuppiMET_MuonEtFraction = 0;
   hltPFPuppiMET_Type6EtFraction = 0;
   hltPFPuppiMET_Type7EtFraction = 0;
   hltPFPuppiMETTypeOne_pt = 0;
   hltPFPuppiMETTypeOne_phi = 0;
   hltPFPuppiMETTypeOne_sumEt = 0;
   hltPFPuppiMETTypeOne_NeutralEMFraction = 0;
   hltPFPuppiMETTypeOne_NeutralHadEtFraction = 0;
   hltPFPuppiMETTypeOne_ChargedEMEtFraction = 0;
   hltPFPuppiMETTypeOne_ChargedHadEtFraction = 0;
   hltPFPuppiMETTypeOne_MuonEtFraction = 0;
   hltPFPuppiMETTypeOne_Type6EtFraction = 0;
   hltPFPuppiMETTypeOne_Type7EtFraction = 0;
   // Set branch addresses and branch pointers
   if (!tree) return;
   fChain = tree;
   fCurrent = -1;
   fChain->SetMakeClass(1);

   fChain->SetBranchAddress("run", &run, &b_run);
   fChain->SetBranchAddress("luminosityBlock", &luminosityBlock, &b_luminosityBlock);
   fChain->SetBranchAddress("event", &event, &b_event);
   fChain->SetBranchAddress("HepMCGenEvent_scale", &HepMCGenEvent_scale, &b_HepMCGenEvent_scale);
   fChain->SetBranchAddress("GenEventInfo_qScale", &GenEventInfo_qScale, &b_GenEventInfo_qScale);
   fChain->SetBranchAddress("pileupInfo_BX0_numPUInteractions", &pileupInfo_BX0_numPUInteractions, &b_pileupInfo_BX0_numPUInteractions);
   fChain->SetBranchAddress("pileupInfo_BX0_numTrueInteractions", &pileupInfo_BX0_numTrueInteractions, &b_pileupInfo_BX0_numTrueInteractions);
   fChain->SetBranchAddress("pileupInfo_BX0_max_pT_hats", &pileupInfo_BX0_max_pT_hats, &b_pileupInfo_BX0_max_pT_hats);
   fChain->SetBranchAddress("pileupInfo_BX0_n_pThat000to020", &pileupInfo_BX0_n_pThat000to020, &b_pileupInfo_BX0_n_pThat000to020);
   fChain->SetBranchAddress("pileupInfo_BX0_n_pThat020to030", &pileupInfo_BX0_n_pThat020to030, &b_pileupInfo_BX0_n_pThat020to030);
   fChain->SetBranchAddress("pileupInfo_BX0_n_pThat030to050", &pileupInfo_BX0_n_pThat030to050, &b_pileupInfo_BX0_n_pThat030to050);
   fChain->SetBranchAddress("pileupInfo_BX0_n_pThat050to080", &pileupInfo_BX0_n_pThat050to080, &b_pileupInfo_BX0_n_pThat050to080);
   fChain->SetBranchAddress("pileupInfo_BX0_n_pThat080to120", &pileupInfo_BX0_n_pThat080to120, &b_pileupInfo_BX0_n_pThat080to120);
   fChain->SetBranchAddress("pileupInfo_BX0_n_pThat120to170", &pileupInfo_BX0_n_pThat120to170, &b_pileupInfo_BX0_n_pThat120to170);
   fChain->SetBranchAddress("pileupInfo_BX0_n_pThat170to300", &pileupInfo_BX0_n_pThat170to300, &b_pileupInfo_BX0_n_pThat170to300);
   fChain->SetBranchAddress("pileupInfo_BX0_n_pThat300to470", &pileupInfo_BX0_n_pThat300to470, &b_pileupInfo_BX0_n_pThat300to470);
   fChain->SetBranchAddress("pileupInfo_BX0_n_pThat470to600", &pileupInfo_BX0_n_pThat470to600, &b_pileupInfo_BX0_n_pThat470to600);
   fChain->SetBranchAddress("pileupInfo_BX0_n_pThat600toInf", &pileupInfo_BX0_n_pThat600toInf, &b_pileupInfo_BX0_n_pThat600toInf);
   fChain->SetBranchAddress("MC_JME", &MC_JME, &b_MC_JME);
   fChain->SetBranchAddress("HLT_AK4PFPuppiJet520", &HLT_AK4PFPuppiJet520, &b_HLT_AK4PFPuppiJet520);
   fChain->SetBranchAddress("HLT_PFPuppiHT1070", &HLT_PFPuppiHT1070, &b_HLT_PFPuppiHT1070);
   fChain->SetBranchAddress("HLT_PFPuppiMETTypeOne140_PFPuppiMHT140", &HLT_PFPuppiMETTypeOne140_PFPuppiMHT140, &b_HLT_PFPuppiMETTypeOne140_PFPuppiMHT140);
   fChain->SetBranchAddress("fixedGridRhoFastjetAllTmp", &fixedGridRhoFastjetAllTmp, &b_fixedGridRhoFastjetAllTmp);
   fChain->SetBranchAddress("hltPixelClustersMultiplicity", &hltPixelClustersMultiplicity, &b_hltPixelClustersMultiplicity);
   fChain->SetBranchAddress("hltPixelVerticesMultiplicity", &hltPixelVerticesMultiplicity, &b_hltPixelVerticesMultiplicity);
   fChain->SetBranchAddress("hltPrimaryVerticesMultiplicity", &hltPrimaryVerticesMultiplicity, &b_hltPrimaryVerticesMultiplicity);
   fChain->SetBranchAddress("hltPrimaryVertices_tracksSize", &hltPrimaryVertices_tracksSize, &b_hltPrimaryVertices_tracksSize);
   fChain->SetBranchAddress("hltPrimaryVertices_isFake", &hltPrimaryVertices_isFake, &b_hltPrimaryVertices_isFake);
   fChain->SetBranchAddress("hltPrimaryVertices_chi2", &hltPrimaryVertices_chi2, &b_hltPrimaryVertices_chi2);
   fChain->SetBranchAddress("hltPrimaryVertices_ndof", &hltPrimaryVertices_ndof, &b_hltPrimaryVertices_ndof);
   fChain->SetBranchAddress("hltPrimaryVertices_x", &hltPrimaryVertices_x, &b_hltPrimaryVertices_x);
   fChain->SetBranchAddress("hltPrimaryVertices_y", &hltPrimaryVertices_y, &b_hltPrimaryVertices_y);
   fChain->SetBranchAddress("hltPrimaryVertices_z", &hltPrimaryVertices_z, &b_hltPrimaryVertices_z);
   fChain->SetBranchAddress("hltPrimaryVertices_xError", &hltPrimaryVertices_xError, &b_hltPrimaryVertices_xError);
   fChain->SetBranchAddress("hltPrimaryVertices_yError", &hltPrimaryVertices_yError, &b_hltPrimaryVertices_yError);
   fChain->SetBranchAddress("hltPrimaryVertices_zError", &hltPrimaryVertices_zError, &b_hltPrimaryVertices_zError);
   fChain->SetBranchAddress("genParticles_pdgId", &genParticles_pdgId, &b_genParticles_pdgId);
   fChain->SetBranchAddress("genParticles_status", &genParticles_status, &b_genParticles_status);
   fChain->SetBranchAddress("genParticles_statusFlags", &genParticles_statusFlags, &b_genParticles_statusFlags);
   fChain->SetBranchAddress("genParticles_pt", &genParticles_pt, &b_genParticles_pt);
   fChain->SetBranchAddress("genParticles_eta", &genParticles_eta, &b_genParticles_eta);
   fChain->SetBranchAddress("genParticles_phi", &genParticles_phi, &b_genParticles_phi);
   fChain->SetBranchAddress("genParticles_mass", &genParticles_mass, &b_genParticles_mass);
   fChain->SetBranchAddress("genParticles_vx", &genParticles_vx, &b_genParticles_vx);
   fChain->SetBranchAddress("genParticles_vy", &genParticles_vy, &b_genParticles_vy);
   fChain->SetBranchAddress("genParticles_vz", &genParticles_vz, &b_genParticles_vz);
   fChain->SetBranchAddress("genParticles_motherIndices", &genParticles_motherIndices, &b_genParticles_motherIndices);
   fChain->SetBranchAddress("genParticles_daughterIndices", &genParticles_daughterIndices, &b_genParticles_daughterIndices);
   fChain->SetBranchAddress("ak4GenJetsNoNu_pt", &ak4GenJetsNoNu_pt, &b_ak4GenJetsNoNu_pt);
   fChain->SetBranchAddress("ak4GenJetsNoNu_eta", &ak4GenJetsNoNu_eta, &b_ak4GenJetsNoNu_eta);
   fChain->SetBranchAddress("ak4GenJetsNoNu_phi", &ak4GenJetsNoNu_phi, &b_ak4GenJetsNoNu_phi);
   fChain->SetBranchAddress("ak4GenJetsNoNu_mass", &ak4GenJetsNoNu_mass, &b_ak4GenJetsNoNu_mass);
   fChain->SetBranchAddress("ak4GenJetsNoNu_numberOfDaughters", &ak4GenJetsNoNu_numberOfDaughters, &b_ak4GenJetsNoNu_numberOfDaughters);
   fChain->SetBranchAddress("ak4GenJetsNoNu_chargedHadronEnergyFraction", &ak4GenJetsNoNu_chargedHadronEnergyFraction, &b_ak4GenJetsNoNu_chargedHadronEnergyFraction);
   fChain->SetBranchAddress("ak4GenJetsNoNu_neutralHadronEnergyFraction", &ak4GenJetsNoNu_neutralHadronEnergyFraction, &b_ak4GenJetsNoNu_neutralHadronEnergyFraction);
   fChain->SetBranchAddress("ak4GenJetsNoNu_electronEnergyFraction", &ak4GenJetsNoNu_electronEnergyFraction, &b_ak4GenJetsNoNu_electronEnergyFraction);
   fChain->SetBranchAddress("ak4GenJetsNoNu_photonEnergyFraction", &ak4GenJetsNoNu_photonEnergyFraction, &b_ak4GenJetsNoNu_photonEnergyFraction);
   fChain->SetBranchAddress("ak4GenJetsNoNu_muonEnergyFraction", &ak4GenJetsNoNu_muonEnergyFraction, &b_ak4GenJetsNoNu_muonEnergyFraction);
   fChain->SetBranchAddress("ak4GenJetsNoNu_chargedHadronMultiplicity", &ak4GenJetsNoNu_chargedHadronMultiplicity, &b_ak4GenJetsNoNu_chargedHadronMultiplicity);
   fChain->SetBranchAddress("ak4GenJetsNoNu_neutralHadronMultiplicity", &ak4GenJetsNoNu_neutralHadronMultiplicity, &b_ak4GenJetsNoNu_neutralHadronMultiplicity);
   fChain->SetBranchAddress("ak4GenJetsNoNu_electronMultiplicity", &ak4GenJetsNoNu_electronMultiplicity, &b_ak4GenJetsNoNu_electronMultiplicity);
   fChain->SetBranchAddress("ak4GenJetsNoNu_photonMultiplicity", &ak4GenJetsNoNu_photonMultiplicity, &b_ak4GenJetsNoNu_photonMultiplicity);
   fChain->SetBranchAddress("ak4GenJetsNoNu_muonMultiplicity", &ak4GenJetsNoNu_muonMultiplicity, &b_ak4GenJetsNoNu_muonMultiplicity);
   fChain->SetBranchAddress("ak4GenJetsNoNu_CandidateVz", &ak4GenJetsNoNu_CandidateVz, &b_ak4GenJetsNoNu_CandidateVz);
   fChain->SetBranchAddress("ak4GenJetsNoNu_CandidatePdgId", &ak4GenJetsNoNu_CandidatePdgId, &b_ak4GenJetsNoNu_CandidatePdgId);
   fChain->SetBranchAddress("ak4GenJetsNoNu_CandidateMass", &ak4GenJetsNoNu_CandidateMass, &b_ak4GenJetsNoNu_CandidateMass);
   fChain->SetBranchAddress("ak8GenJetsNoNu_pt", &ak8GenJetsNoNu_pt, &b_ak8GenJetsNoNu_pt);
   fChain->SetBranchAddress("ak8GenJetsNoNu_eta", &ak8GenJetsNoNu_eta, &b_ak8GenJetsNoNu_eta);
   fChain->SetBranchAddress("ak8GenJetsNoNu_phi", &ak8GenJetsNoNu_phi, &b_ak8GenJetsNoNu_phi);
   fChain->SetBranchAddress("ak8GenJetsNoNu_mass", &ak8GenJetsNoNu_mass, &b_ak8GenJetsNoNu_mass);
   fChain->SetBranchAddress("ak8GenJetsNoNu_numberOfDaughters", &ak8GenJetsNoNu_numberOfDaughters, &b_ak8GenJetsNoNu_numberOfDaughters);
   fChain->SetBranchAddress("ak8GenJetsNoNu_chargedHadronEnergyFraction", &ak8GenJetsNoNu_chargedHadronEnergyFraction, &b_ak8GenJetsNoNu_chargedHadronEnergyFraction);
   fChain->SetBranchAddress("ak8GenJetsNoNu_neutralHadronEnergyFraction", &ak8GenJetsNoNu_neutralHadronEnergyFraction, &b_ak8GenJetsNoNu_neutralHadronEnergyFraction);
   fChain->SetBranchAddress("ak8GenJetsNoNu_electronEnergyFraction", &ak8GenJetsNoNu_electronEnergyFraction, &b_ak8GenJetsNoNu_electronEnergyFraction);
   fChain->SetBranchAddress("ak8GenJetsNoNu_photonEnergyFraction", &ak8GenJetsNoNu_photonEnergyFraction, &b_ak8GenJetsNoNu_photonEnergyFraction);
   fChain->SetBranchAddress("ak8GenJetsNoNu_muonEnergyFraction", &ak8GenJetsNoNu_muonEnergyFraction, &b_ak8GenJetsNoNu_muonEnergyFraction);
   fChain->SetBranchAddress("ak8GenJetsNoNu_chargedHadronMultiplicity", &ak8GenJetsNoNu_chargedHadronMultiplicity, &b_ak8GenJetsNoNu_chargedHadronMultiplicity);
   fChain->SetBranchAddress("ak8GenJetsNoNu_neutralHadronMultiplicity", &ak8GenJetsNoNu_neutralHadronMultiplicity, &b_ak8GenJetsNoNu_neutralHadronMultiplicity);
   fChain->SetBranchAddress("ak8GenJetsNoNu_electronMultiplicity", &ak8GenJetsNoNu_electronMultiplicity, &b_ak8GenJetsNoNu_electronMultiplicity);
   fChain->SetBranchAddress("ak8GenJetsNoNu_photonMultiplicity", &ak8GenJetsNoNu_photonMultiplicity, &b_ak8GenJetsNoNu_photonMultiplicity);
   fChain->SetBranchAddress("ak8GenJetsNoNu_muonMultiplicity", &ak8GenJetsNoNu_muonMultiplicity, &b_ak8GenJetsNoNu_muonMultiplicity);
   fChain->SetBranchAddress("ak8GenJetsNoNu_CandidateVz", &ak8GenJetsNoNu_CandidateVz, &b_ak8GenJetsNoNu_CandidateVz);
   fChain->SetBranchAddress("ak8GenJetsNoNu_CandidatePdgId", &ak8GenJetsNoNu_CandidatePdgId, &b_ak8GenJetsNoNu_CandidatePdgId);
   fChain->SetBranchAddress("ak8GenJetsNoNu_CandidateMass", &ak8GenJetsNoNu_CandidateMass, &b_ak8GenJetsNoNu_CandidateMass);
   fChain->SetBranchAddress("hltAK8PFPuppiSoftDropJets_energy", &hltAK8PFPuppiSoftDropJets_energy, &b_hltAK8PFPuppiSoftDropJets_energy);
   fChain->SetBranchAddress("hltAK8PFPuppiSoftDropJets_pt", &hltAK8PFPuppiSoftDropJets_pt, &b_hltAK8PFPuppiSoftDropJets_pt);
   fChain->SetBranchAddress("hltAK8PFPuppiSoftDropJets_eta", &hltAK8PFPuppiSoftDropJets_eta, &b_hltAK8PFPuppiSoftDropJets_eta);
   fChain->SetBranchAddress("hltAK8PFPuppiSoftDropJets_phi", &hltAK8PFPuppiSoftDropJets_phi, &b_hltAK8PFPuppiSoftDropJets_phi);
   fChain->SetBranchAddress("hltAK8PFPuppiSoftDropJets_mass", &hltAK8PFPuppiSoftDropJets_mass, &b_hltAK8PFPuppiSoftDropJets_mass);
   fChain->SetBranchAddress("hltAK8PFPuppiSoftDropJets_jetArea", &hltAK8PFPuppiSoftDropJets_jetArea, &b_hltAK8PFPuppiSoftDropJets_jetArea);
   fChain->SetBranchAddress("hltAK8PFPuppiSoftDropJets_numberOfDaughters", &hltAK8PFPuppiSoftDropJets_numberOfDaughters, &b_hltAK8PFPuppiSoftDropJets_numberOfDaughters);
   fChain->SetBranchAddress("hltAK4PFCHSJets_energy", &hltAK4PFCHSJets_energy, &b_hltAK4PFCHSJets_energy);
   fChain->SetBranchAddress("hltAK4PFCHSJets_pt", &hltAK4PFCHSJets_pt, &b_hltAK4PFCHSJets_pt);
   fChain->SetBranchAddress("hltAK4PFCHSJets_eta", &hltAK4PFCHSJets_eta, &b_hltAK4PFCHSJets_eta);
   fChain->SetBranchAddress("hltAK4PFCHSJets_phi", &hltAK4PFCHSJets_phi, &b_hltAK4PFCHSJets_phi);
   fChain->SetBranchAddress("hltAK4PFCHSJets_mass", &hltAK4PFCHSJets_mass, &b_hltAK4PFCHSJets_mass);
   fChain->SetBranchAddress("hltAK4PFCHSJets_jesc", &hltAK4PFCHSJets_jesc, &b_hltAK4PFCHSJets_jesc);
   fChain->SetBranchAddress("hltAK4PFCHSJets_jetArea", &hltAK4PFCHSJets_jetArea, &b_hltAK4PFCHSJets_jetArea);
   fChain->SetBranchAddress("hltAK4PFCHSJets_numberOfDaughters", &hltAK4PFCHSJets_numberOfDaughters, &b_hltAK4PFCHSJets_numberOfDaughters);
   fChain->SetBranchAddress("hltAK4PFCHSJets_chargedHadronEnergyFraction", &hltAK4PFCHSJets_chargedHadronEnergyFraction, &b_hltAK4PFCHSJets_chargedHadronEnergyFraction);
   fChain->SetBranchAddress("hltAK4PFCHSJets_neutralHadronEnergyFraction", &hltAK4PFCHSJets_neutralHadronEnergyFraction, &b_hltAK4PFCHSJets_neutralHadronEnergyFraction);
   fChain->SetBranchAddress("hltAK4PFCHSJets_electronEnergyFraction", &hltAK4PFCHSJets_electronEnergyFraction, &b_hltAK4PFCHSJets_electronEnergyFraction);
   fChain->SetBranchAddress("hltAK4PFCHSJets_photonEnergyFraction", &hltAK4PFCHSJets_photonEnergyFraction, &b_hltAK4PFCHSJets_photonEnergyFraction);
   fChain->SetBranchAddress("hltAK4PFCHSJets_muonEnergyFraction", &hltAK4PFCHSJets_muonEnergyFraction, &b_hltAK4PFCHSJets_muonEnergyFraction);
   fChain->SetBranchAddress("hltAK4PFCHSJets_chargedHadronMultiplicity", &hltAK4PFCHSJets_chargedHadronMultiplicity, &b_hltAK4PFCHSJets_chargedHadronMultiplicity);
   fChain->SetBranchAddress("hltAK4PFCHSJets_neutralHadronMultiplicity", &hltAK4PFCHSJets_neutralHadronMultiplicity, &b_hltAK4PFCHSJets_neutralHadronMultiplicity);
   fChain->SetBranchAddress("hltAK4PFCHSJets_electronMultiplicity", &hltAK4PFCHSJets_electronMultiplicity, &b_hltAK4PFCHSJets_electronMultiplicity);
   fChain->SetBranchAddress("hltAK4PFCHSJets_photonMultiplicity", &hltAK4PFCHSJets_photonMultiplicity, &b_hltAK4PFCHSJets_photonMultiplicity);
   fChain->SetBranchAddress("hltAK4PFCHSJets_muonMultiplicity", &hltAK4PFCHSJets_muonMultiplicity, &b_hltAK4PFCHSJets_muonMultiplicity);
   fChain->SetBranchAddress("hltAK4PFJets_energy", &hltAK4PFJets_energy, &b_hltAK4PFJets_energy);
   fChain->SetBranchAddress("hltAK4PFJets_pt", &hltAK4PFJets_pt, &b_hltAK4PFJets_pt);
   fChain->SetBranchAddress("hltAK4PFJets_eta", &hltAK4PFJets_eta, &b_hltAK4PFJets_eta);
   fChain->SetBranchAddress("hltAK4PFJets_phi", &hltAK4PFJets_phi, &b_hltAK4PFJets_phi);
   fChain->SetBranchAddress("hltAK4PFJets_mass", &hltAK4PFJets_mass, &b_hltAK4PFJets_mass);
   fChain->SetBranchAddress("hltAK4PFJets_jesc", &hltAK4PFJets_jesc, &b_hltAK4PFJets_jesc);
   fChain->SetBranchAddress("hltAK4PFJets_jetArea", &hltAK4PFJets_jetArea, &b_hltAK4PFJets_jetArea);
   fChain->SetBranchAddress("hltAK4PFJets_numberOfDaughters", &hltAK4PFJets_numberOfDaughters, &b_hltAK4PFJets_numberOfDaughters);
   fChain->SetBranchAddress("hltAK4PFJets_chargedHadronEnergyFraction", &hltAK4PFJets_chargedHadronEnergyFraction, &b_hltAK4PFJets_chargedHadronEnergyFraction);
   fChain->SetBranchAddress("hltAK4PFJets_neutralHadronEnergyFraction", &hltAK4PFJets_neutralHadronEnergyFraction, &b_hltAK4PFJets_neutralHadronEnergyFraction);
   fChain->SetBranchAddress("hltAK4PFJets_electronEnergyFraction", &hltAK4PFJets_electronEnergyFraction, &b_hltAK4PFJets_electronEnergyFraction);
   fChain->SetBranchAddress("hltAK4PFJets_photonEnergyFraction", &hltAK4PFJets_photonEnergyFraction, &b_hltAK4PFJets_photonEnergyFraction);
   fChain->SetBranchAddress("hltAK4PFJets_muonEnergyFraction", &hltAK4PFJets_muonEnergyFraction, &b_hltAK4PFJets_muonEnergyFraction);
   fChain->SetBranchAddress("hltAK4PFJets_chargedHadronMultiplicity", &hltAK4PFJets_chargedHadronMultiplicity, &b_hltAK4PFJets_chargedHadronMultiplicity);
   fChain->SetBranchAddress("hltAK4PFJets_neutralHadronMultiplicity", &hltAK4PFJets_neutralHadronMultiplicity, &b_hltAK4PFJets_neutralHadronMultiplicity);
   fChain->SetBranchAddress("hltAK4PFJets_electronMultiplicity", &hltAK4PFJets_electronMultiplicity, &b_hltAK4PFJets_electronMultiplicity);
   fChain->SetBranchAddress("hltAK4PFJets_photonMultiplicity", &hltAK4PFJets_photonMultiplicity, &b_hltAK4PFJets_photonMultiplicity);
   fChain->SetBranchAddress("hltAK4PFJets_muonMultiplicity", &hltAK4PFJets_muonMultiplicity, &b_hltAK4PFJets_muonMultiplicity);
   fChain->SetBranchAddress("hltAK4PFPuppiJets_energy", &hltAK4PFPuppiJets_energy, &b_hltAK4PFPuppiJets_energy);
   fChain->SetBranchAddress("hltAK4PFPuppiJets_pt", &hltAK4PFPuppiJets_pt, &b_hltAK4PFPuppiJets_pt);
   fChain->SetBranchAddress("hltAK4PFPuppiJets_eta", &hltAK4PFPuppiJets_eta, &b_hltAK4PFPuppiJets_eta);
   fChain->SetBranchAddress("hltAK4PFPuppiJets_phi", &hltAK4PFPuppiJets_phi, &b_hltAK4PFPuppiJets_phi);
   fChain->SetBranchAddress("hltAK4PFPuppiJets_mass", &hltAK4PFPuppiJets_mass, &b_hltAK4PFPuppiJets_mass);
   fChain->SetBranchAddress("hltAK4PFPuppiJets_jesc", &hltAK4PFPuppiJets_jesc, &b_hltAK4PFPuppiJets_jesc);
   fChain->SetBranchAddress("hltAK4PFPuppiJets_jetArea", &hltAK4PFPuppiJets_jetArea, &b_hltAK4PFPuppiJets_jetArea);
   fChain->SetBranchAddress("hltAK4PFPuppiJets_numberOfDaughters", &hltAK4PFPuppiJets_numberOfDaughters, &b_hltAK4PFPuppiJets_numberOfDaughters);
   fChain->SetBranchAddress("hltAK4PFPuppiJets_chargedHadronEnergyFraction", &hltAK4PFPuppiJets_chargedHadronEnergyFraction, &b_hltAK4PFPuppiJets_chargedHadronEnergyFraction);
   fChain->SetBranchAddress("hltAK4PFPuppiJets_neutralHadronEnergyFraction", &hltAK4PFPuppiJets_neutralHadronEnergyFraction, &b_hltAK4PFPuppiJets_neutralHadronEnergyFraction);
   fChain->SetBranchAddress("hltAK4PFPuppiJets_electronEnergyFraction", &hltAK4PFPuppiJets_electronEnergyFraction, &b_hltAK4PFPuppiJets_electronEnergyFraction);
   fChain->SetBranchAddress("hltAK4PFPuppiJets_photonEnergyFraction", &hltAK4PFPuppiJets_photonEnergyFraction, &b_hltAK4PFPuppiJets_photonEnergyFraction);
   fChain->SetBranchAddress("hltAK4PFPuppiJets_muonEnergyFraction", &hltAK4PFPuppiJets_muonEnergyFraction, &b_hltAK4PFPuppiJets_muonEnergyFraction);
   fChain->SetBranchAddress("hltAK4PFPuppiJets_chargedHadronMultiplicity", &hltAK4PFPuppiJets_chargedHadronMultiplicity, &b_hltAK4PFPuppiJets_chargedHadronMultiplicity);
   fChain->SetBranchAddress("hltAK4PFPuppiJets_neutralHadronMultiplicity", &hltAK4PFPuppiJets_neutralHadronMultiplicity, &b_hltAK4PFPuppiJets_neutralHadronMultiplicity);
   fChain->SetBranchAddress("hltAK4PFPuppiJets_electronMultiplicity", &hltAK4PFPuppiJets_electronMultiplicity, &b_hltAK4PFPuppiJets_electronMultiplicity);
   fChain->SetBranchAddress("hltAK4PFPuppiJets_photonMultiplicity", &hltAK4PFPuppiJets_photonMultiplicity, &b_hltAK4PFPuppiJets_photonMultiplicity);
   fChain->SetBranchAddress("hltAK4PFPuppiJets_muonMultiplicity", &hltAK4PFPuppiJets_muonMultiplicity, &b_hltAK4PFPuppiJets_muonMultiplicity);
   fChain->SetBranchAddress("hltAK4PFPuppiJetsCorrected_energy", &hltAK4PFPuppiJetsCorrected_energy, &b_hltAK4PFPuppiJetsCorrected_energy);
   fChain->SetBranchAddress("hltAK4PFPuppiJetsCorrected_pt", &hltAK4PFPuppiJetsCorrected_pt, &b_hltAK4PFPuppiJetsCorrected_pt);
   fChain->SetBranchAddress("hltAK4PFPuppiJetsCorrected_eta", &hltAK4PFPuppiJetsCorrected_eta, &b_hltAK4PFPuppiJetsCorrected_eta);
   fChain->SetBranchAddress("hltAK4PFPuppiJetsCorrected_phi", &hltAK4PFPuppiJetsCorrected_phi, &b_hltAK4PFPuppiJetsCorrected_phi);
   fChain->SetBranchAddress("hltAK4PFPuppiJetsCorrected_mass", &hltAK4PFPuppiJetsCorrected_mass, &b_hltAK4PFPuppiJetsCorrected_mass);
   fChain->SetBranchAddress("hltAK4PFPuppiJetsCorrected_jesc", &hltAK4PFPuppiJetsCorrected_jesc, &b_hltAK4PFPuppiJetsCorrected_jesc);
   fChain->SetBranchAddress("hltAK4PFPuppiJetsCorrected_jetArea", &hltAK4PFPuppiJetsCorrected_jetArea, &b_hltAK4PFPuppiJetsCorrected_jetArea);
   fChain->SetBranchAddress("hltAK4PFPuppiJetsCorrected_numberOfDaughters", &hltAK4PFPuppiJetsCorrected_numberOfDaughters, &b_hltAK4PFPuppiJetsCorrected_numberOfDaughters);
   fChain->SetBranchAddress("hltAK4PFPuppiJetsCorrected_chargedHadronEnergyFraction", &hltAK4PFPuppiJetsCorrected_chargedHadronEnergyFraction, &b_hltAK4PFPuppiJetsCorrected_chargedHadronEnergyFraction);
   fChain->SetBranchAddress("hltAK4PFPuppiJetsCorrected_neutralHadronEnergyFraction", &hltAK4PFPuppiJetsCorrected_neutralHadronEnergyFraction, &b_hltAK4PFPuppiJetsCorrected_neutralHadronEnergyFraction);
   fChain->SetBranchAddress("hltAK4PFPuppiJetsCorrected_electronEnergyFraction", &hltAK4PFPuppiJetsCorrected_electronEnergyFraction, &b_hltAK4PFPuppiJetsCorrected_electronEnergyFraction);
   fChain->SetBranchAddress("hltAK4PFPuppiJetsCorrected_photonEnergyFraction", &hltAK4PFPuppiJetsCorrected_photonEnergyFraction, &b_hltAK4PFPuppiJetsCorrected_photonEnergyFraction);
   fChain->SetBranchAddress("hltAK4PFPuppiJetsCorrected_muonEnergyFraction", &hltAK4PFPuppiJetsCorrected_muonEnergyFraction, &b_hltAK4PFPuppiJetsCorrected_muonEnergyFraction);
   fChain->SetBranchAddress("hltAK4PFPuppiJetsCorrected_chargedHadronMultiplicity", &hltAK4PFPuppiJetsCorrected_chargedHadronMultiplicity, &b_hltAK4PFPuppiJetsCorrected_chargedHadronMultiplicity);
   fChain->SetBranchAddress("hltAK4PFPuppiJetsCorrected_neutralHadronMultiplicity", &hltAK4PFPuppiJetsCorrected_neutralHadronMultiplicity, &b_hltAK4PFPuppiJetsCorrected_neutralHadronMultiplicity);
   fChain->SetBranchAddress("hltAK4PFPuppiJetsCorrected_electronMultiplicity", &hltAK4PFPuppiJetsCorrected_electronMultiplicity, &b_hltAK4PFPuppiJetsCorrected_electronMultiplicity);
   fChain->SetBranchAddress("hltAK4PFPuppiJetsCorrected_photonMultiplicity", &hltAK4PFPuppiJetsCorrected_photonMultiplicity, &b_hltAK4PFPuppiJetsCorrected_photonMultiplicity);
   fChain->SetBranchAddress("hltAK4PFPuppiJetsCorrected_muonMultiplicity", &hltAK4PFPuppiJetsCorrected_muonMultiplicity, &b_hltAK4PFPuppiJetsCorrected_muonMultiplicity);
   fChain->SetBranchAddress("hltAK8PFCHSJets_energy", &hltAK8PFCHSJets_energy, &b_hltAK8PFCHSJets_energy);
   fChain->SetBranchAddress("hltAK8PFCHSJets_pt", &hltAK8PFCHSJets_pt, &b_hltAK8PFCHSJets_pt);
   fChain->SetBranchAddress("hltAK8PFCHSJets_eta", &hltAK8PFCHSJets_eta, &b_hltAK8PFCHSJets_eta);
   fChain->SetBranchAddress("hltAK8PFCHSJets_phi", &hltAK8PFCHSJets_phi, &b_hltAK8PFCHSJets_phi);
   fChain->SetBranchAddress("hltAK8PFCHSJets_mass", &hltAK8PFCHSJets_mass, &b_hltAK8PFCHSJets_mass);
   fChain->SetBranchAddress("hltAK8PFCHSJets_jesc", &hltAK8PFCHSJets_jesc, &b_hltAK8PFCHSJets_jesc);
   fChain->SetBranchAddress("hltAK8PFCHSJets_jetArea", &hltAK8PFCHSJets_jetArea, &b_hltAK8PFCHSJets_jetArea);
   fChain->SetBranchAddress("hltAK8PFCHSJets_numberOfDaughters", &hltAK8PFCHSJets_numberOfDaughters, &b_hltAK8PFCHSJets_numberOfDaughters);
   fChain->SetBranchAddress("hltAK8PFCHSJets_chargedHadronEnergyFraction", &hltAK8PFCHSJets_chargedHadronEnergyFraction, &b_hltAK8PFCHSJets_chargedHadronEnergyFraction);
   fChain->SetBranchAddress("hltAK8PFCHSJets_neutralHadronEnergyFraction", &hltAK8PFCHSJets_neutralHadronEnergyFraction, &b_hltAK8PFCHSJets_neutralHadronEnergyFraction);
   fChain->SetBranchAddress("hltAK8PFCHSJets_electronEnergyFraction", &hltAK8PFCHSJets_electronEnergyFraction, &b_hltAK8PFCHSJets_electronEnergyFraction);
   fChain->SetBranchAddress("hltAK8PFCHSJets_photonEnergyFraction", &hltAK8PFCHSJets_photonEnergyFraction, &b_hltAK8PFCHSJets_photonEnergyFraction);
   fChain->SetBranchAddress("hltAK8PFCHSJets_muonEnergyFraction", &hltAK8PFCHSJets_muonEnergyFraction, &b_hltAK8PFCHSJets_muonEnergyFraction);
   fChain->SetBranchAddress("hltAK8PFCHSJets_chargedHadronMultiplicity", &hltAK8PFCHSJets_chargedHadronMultiplicity, &b_hltAK8PFCHSJets_chargedHadronMultiplicity);
   fChain->SetBranchAddress("hltAK8PFCHSJets_neutralHadronMultiplicity", &hltAK8PFCHSJets_neutralHadronMultiplicity, &b_hltAK8PFCHSJets_neutralHadronMultiplicity);
   fChain->SetBranchAddress("hltAK8PFCHSJets_electronMultiplicity", &hltAK8PFCHSJets_electronMultiplicity, &b_hltAK8PFCHSJets_electronMultiplicity);
   fChain->SetBranchAddress("hltAK8PFCHSJets_photonMultiplicity", &hltAK8PFCHSJets_photonMultiplicity, &b_hltAK8PFCHSJets_photonMultiplicity);
   fChain->SetBranchAddress("hltAK8PFCHSJets_muonMultiplicity", &hltAK8PFCHSJets_muonMultiplicity, &b_hltAK8PFCHSJets_muonMultiplicity);
   fChain->SetBranchAddress("hltAK8PFCHSJetsCorrected_energy", &hltAK8PFCHSJetsCorrected_energy, &b_hltAK8PFCHSJetsCorrected_energy);
   fChain->SetBranchAddress("hltAK8PFCHSJetsCorrected_pt", &hltAK8PFCHSJetsCorrected_pt, &b_hltAK8PFCHSJetsCorrected_pt);
   fChain->SetBranchAddress("hltAK8PFCHSJetsCorrected_eta", &hltAK8PFCHSJetsCorrected_eta, &b_hltAK8PFCHSJetsCorrected_eta);
   fChain->SetBranchAddress("hltAK8PFCHSJetsCorrected_phi", &hltAK8PFCHSJetsCorrected_phi, &b_hltAK8PFCHSJetsCorrected_phi);
   fChain->SetBranchAddress("hltAK8PFCHSJetsCorrected_mass", &hltAK8PFCHSJetsCorrected_mass, &b_hltAK8PFCHSJetsCorrected_mass);
   fChain->SetBranchAddress("hltAK8PFCHSJetsCorrected_jesc", &hltAK8PFCHSJetsCorrected_jesc, &b_hltAK8PFCHSJetsCorrected_jesc);
   fChain->SetBranchAddress("hltAK8PFCHSJetsCorrected_jetArea", &hltAK8PFCHSJetsCorrected_jetArea, &b_hltAK8PFCHSJetsCorrected_jetArea);
   fChain->SetBranchAddress("hltAK8PFCHSJetsCorrected_numberOfDaughters", &hltAK8PFCHSJetsCorrected_numberOfDaughters, &b_hltAK8PFCHSJetsCorrected_numberOfDaughters);
   fChain->SetBranchAddress("hltAK8PFCHSJetsCorrected_chargedHadronEnergyFraction", &hltAK8PFCHSJetsCorrected_chargedHadronEnergyFraction, &b_hltAK8PFCHSJetsCorrected_chargedHadronEnergyFraction);
   fChain->SetBranchAddress("hltAK8PFCHSJetsCorrected_neutralHadronEnergyFraction", &hltAK8PFCHSJetsCorrected_neutralHadronEnergyFraction, &b_hltAK8PFCHSJetsCorrected_neutralHadronEnergyFraction);
   fChain->SetBranchAddress("hltAK8PFCHSJetsCorrected_electronEnergyFraction", &hltAK8PFCHSJetsCorrected_electronEnergyFraction, &b_hltAK8PFCHSJetsCorrected_electronEnergyFraction);
   fChain->SetBranchAddress("hltAK8PFCHSJetsCorrected_photonEnergyFraction", &hltAK8PFCHSJetsCorrected_photonEnergyFraction, &b_hltAK8PFCHSJetsCorrected_photonEnergyFraction);
   fChain->SetBranchAddress("hltAK8PFCHSJetsCorrected_muonEnergyFraction", &hltAK8PFCHSJetsCorrected_muonEnergyFraction, &b_hltAK8PFCHSJetsCorrected_muonEnergyFraction);
   fChain->SetBranchAddress("hltAK8PFCHSJetsCorrected_chargedHadronMultiplicity", &hltAK8PFCHSJetsCorrected_chargedHadronMultiplicity, &b_hltAK8PFCHSJetsCorrected_chargedHadronMultiplicity);
   fChain->SetBranchAddress("hltAK8PFCHSJetsCorrected_neutralHadronMultiplicity", &hltAK8PFCHSJetsCorrected_neutralHadronMultiplicity, &b_hltAK8PFCHSJetsCorrected_neutralHadronMultiplicity);
   fChain->SetBranchAddress("hltAK8PFCHSJetsCorrected_electronMultiplicity", &hltAK8PFCHSJetsCorrected_electronMultiplicity, &b_hltAK8PFCHSJetsCorrected_electronMultiplicity);
   fChain->SetBranchAddress("hltAK8PFCHSJetsCorrected_photonMultiplicity", &hltAK8PFCHSJetsCorrected_photonMultiplicity, &b_hltAK8PFCHSJetsCorrected_photonMultiplicity);
   fChain->SetBranchAddress("hltAK8PFCHSJetsCorrected_muonMultiplicity", &hltAK8PFCHSJetsCorrected_muonMultiplicity, &b_hltAK8PFCHSJetsCorrected_muonMultiplicity);
   fChain->SetBranchAddress("hltAK8PFJets_energy", &hltAK8PFJets_energy, &b_hltAK8PFJets_energy);
   fChain->SetBranchAddress("hltAK8PFJets_pt", &hltAK8PFJets_pt, &b_hltAK8PFJets_pt);
   fChain->SetBranchAddress("hltAK8PFJets_eta", &hltAK8PFJets_eta, &b_hltAK8PFJets_eta);
   fChain->SetBranchAddress("hltAK8PFJets_phi", &hltAK8PFJets_phi, &b_hltAK8PFJets_phi);
   fChain->SetBranchAddress("hltAK8PFJets_mass", &hltAK8PFJets_mass, &b_hltAK8PFJets_mass);
   fChain->SetBranchAddress("hltAK8PFJets_jesc", &hltAK8PFJets_jesc, &b_hltAK8PFJets_jesc);
   fChain->SetBranchAddress("hltAK8PFJets_jetArea", &hltAK8PFJets_jetArea, &b_hltAK8PFJets_jetArea);
   fChain->SetBranchAddress("hltAK8PFJets_numberOfDaughters", &hltAK8PFJets_numberOfDaughters, &b_hltAK8PFJets_numberOfDaughters);
   fChain->SetBranchAddress("hltAK8PFJets_chargedHadronEnergyFraction", &hltAK8PFJets_chargedHadronEnergyFraction, &b_hltAK8PFJets_chargedHadronEnergyFraction);
   fChain->SetBranchAddress("hltAK8PFJets_neutralHadronEnergyFraction", &hltAK8PFJets_neutralHadronEnergyFraction, &b_hltAK8PFJets_neutralHadronEnergyFraction);
   fChain->SetBranchAddress("hltAK8PFJets_electronEnergyFraction", &hltAK8PFJets_electronEnergyFraction, &b_hltAK8PFJets_electronEnergyFraction);
   fChain->SetBranchAddress("hltAK8PFJets_photonEnergyFraction", &hltAK8PFJets_photonEnergyFraction, &b_hltAK8PFJets_photonEnergyFraction);
   fChain->SetBranchAddress("hltAK8PFJets_muonEnergyFraction", &hltAK8PFJets_muonEnergyFraction, &b_hltAK8PFJets_muonEnergyFraction);
   fChain->SetBranchAddress("hltAK8PFJets_chargedHadronMultiplicity", &hltAK8PFJets_chargedHadronMultiplicity, &b_hltAK8PFJets_chargedHadronMultiplicity);
   fChain->SetBranchAddress("hltAK8PFJets_neutralHadronMultiplicity", &hltAK8PFJets_neutralHadronMultiplicity, &b_hltAK8PFJets_neutralHadronMultiplicity);
   fChain->SetBranchAddress("hltAK8PFJets_electronMultiplicity", &hltAK8PFJets_electronMultiplicity, &b_hltAK8PFJets_electronMultiplicity);
   fChain->SetBranchAddress("hltAK8PFJets_photonMultiplicity", &hltAK8PFJets_photonMultiplicity, &b_hltAK8PFJets_photonMultiplicity);
   fChain->SetBranchAddress("hltAK8PFJets_muonMultiplicity", &hltAK8PFJets_muonMultiplicity, &b_hltAK8PFJets_muonMultiplicity);
   fChain->SetBranchAddress("hltAK8PFJetsCorrected_energy", &hltAK8PFJetsCorrected_energy, &b_hltAK8PFJetsCorrected_energy);
   fChain->SetBranchAddress("hltAK8PFJetsCorrected_pt", &hltAK8PFJetsCorrected_pt, &b_hltAK8PFJetsCorrected_pt);
   fChain->SetBranchAddress("hltAK8PFJetsCorrected_eta", &hltAK8PFJetsCorrected_eta, &b_hltAK8PFJetsCorrected_eta);
   fChain->SetBranchAddress("hltAK8PFJetsCorrected_phi", &hltAK8PFJetsCorrected_phi, &b_hltAK8PFJetsCorrected_phi);
   fChain->SetBranchAddress("hltAK8PFJetsCorrected_mass", &hltAK8PFJetsCorrected_mass, &b_hltAK8PFJetsCorrected_mass);
   fChain->SetBranchAddress("hltAK8PFJetsCorrected_jesc", &hltAK8PFJetsCorrected_jesc, &b_hltAK8PFJetsCorrected_jesc);
   fChain->SetBranchAddress("hltAK8PFJetsCorrected_jetArea", &hltAK8PFJetsCorrected_jetArea, &b_hltAK8PFJetsCorrected_jetArea);
   fChain->SetBranchAddress("hltAK8PFJetsCorrected_numberOfDaughters", &hltAK8PFJetsCorrected_numberOfDaughters, &b_hltAK8PFJetsCorrected_numberOfDaughters);
   fChain->SetBranchAddress("hltAK8PFJetsCorrected_chargedHadronEnergyFraction", &hltAK8PFJetsCorrected_chargedHadronEnergyFraction, &b_hltAK8PFJetsCorrected_chargedHadronEnergyFraction);
   fChain->SetBranchAddress("hltAK8PFJetsCorrected_neutralHadronEnergyFraction", &hltAK8PFJetsCorrected_neutralHadronEnergyFraction, &b_hltAK8PFJetsCorrected_neutralHadronEnergyFraction);
   fChain->SetBranchAddress("hltAK8PFJetsCorrected_electronEnergyFraction", &hltAK8PFJetsCorrected_electronEnergyFraction, &b_hltAK8PFJetsCorrected_electronEnergyFraction);
   fChain->SetBranchAddress("hltAK8PFJetsCorrected_photonEnergyFraction", &hltAK8PFJetsCorrected_photonEnergyFraction, &b_hltAK8PFJetsCorrected_photonEnergyFraction);
   fChain->SetBranchAddress("hltAK8PFJetsCorrected_muonEnergyFraction", &hltAK8PFJetsCorrected_muonEnergyFraction, &b_hltAK8PFJetsCorrected_muonEnergyFraction);
   fChain->SetBranchAddress("hltAK8PFJetsCorrected_chargedHadronMultiplicity", &hltAK8PFJetsCorrected_chargedHadronMultiplicity, &b_hltAK8PFJetsCorrected_chargedHadronMultiplicity);
   fChain->SetBranchAddress("hltAK8PFJetsCorrected_neutralHadronMultiplicity", &hltAK8PFJetsCorrected_neutralHadronMultiplicity, &b_hltAK8PFJetsCorrected_neutralHadronMultiplicity);
   fChain->SetBranchAddress("hltAK8PFJetsCorrected_electronMultiplicity", &hltAK8PFJetsCorrected_electronMultiplicity, &b_hltAK8PFJetsCorrected_electronMultiplicity);
   fChain->SetBranchAddress("hltAK8PFJetsCorrected_photonMultiplicity", &hltAK8PFJetsCorrected_photonMultiplicity, &b_hltAK8PFJetsCorrected_photonMultiplicity);
   fChain->SetBranchAddress("hltAK8PFJetsCorrected_muonMultiplicity", &hltAK8PFJetsCorrected_muonMultiplicity, &b_hltAK8PFJetsCorrected_muonMultiplicity);
   fChain->SetBranchAddress("hltAK8PFPuppiJets_energy", &hltAK8PFPuppiJets_energy, &b_hltAK8PFPuppiJets_energy);
   fChain->SetBranchAddress("hltAK8PFPuppiJets_pt", &hltAK8PFPuppiJets_pt, &b_hltAK8PFPuppiJets_pt);
   fChain->SetBranchAddress("hltAK8PFPuppiJets_eta", &hltAK8PFPuppiJets_eta, &b_hltAK8PFPuppiJets_eta);
   fChain->SetBranchAddress("hltAK8PFPuppiJets_phi", &hltAK8PFPuppiJets_phi, &b_hltAK8PFPuppiJets_phi);
   fChain->SetBranchAddress("hltAK8PFPuppiJets_mass", &hltAK8PFPuppiJets_mass, &b_hltAK8PFPuppiJets_mass);
   fChain->SetBranchAddress("hltAK8PFPuppiJets_jesc", &hltAK8PFPuppiJets_jesc, &b_hltAK8PFPuppiJets_jesc);
   fChain->SetBranchAddress("hltAK8PFPuppiJets_jetArea", &hltAK8PFPuppiJets_jetArea, &b_hltAK8PFPuppiJets_jetArea);
   fChain->SetBranchAddress("hltAK8PFPuppiJets_numberOfDaughters", &hltAK8PFPuppiJets_numberOfDaughters, &b_hltAK8PFPuppiJets_numberOfDaughters);
   fChain->SetBranchAddress("hltAK8PFPuppiJets_chargedHadronEnergyFraction", &hltAK8PFPuppiJets_chargedHadronEnergyFraction, &b_hltAK8PFPuppiJets_chargedHadronEnergyFraction);
   fChain->SetBranchAddress("hltAK8PFPuppiJets_neutralHadronEnergyFraction", &hltAK8PFPuppiJets_neutralHadronEnergyFraction, &b_hltAK8PFPuppiJets_neutralHadronEnergyFraction);
   fChain->SetBranchAddress("hltAK8PFPuppiJets_electronEnergyFraction", &hltAK8PFPuppiJets_electronEnergyFraction, &b_hltAK8PFPuppiJets_electronEnergyFraction);
   fChain->SetBranchAddress("hltAK8PFPuppiJets_photonEnergyFraction", &hltAK8PFPuppiJets_photonEnergyFraction, &b_hltAK8PFPuppiJets_photonEnergyFraction);
   fChain->SetBranchAddress("hltAK8PFPuppiJets_muonEnergyFraction", &hltAK8PFPuppiJets_muonEnergyFraction, &b_hltAK8PFPuppiJets_muonEnergyFraction);
   fChain->SetBranchAddress("hltAK8PFPuppiJets_chargedHadronMultiplicity", &hltAK8PFPuppiJets_chargedHadronMultiplicity, &b_hltAK8PFPuppiJets_chargedHadronMultiplicity);
   fChain->SetBranchAddress("hltAK8PFPuppiJets_neutralHadronMultiplicity", &hltAK8PFPuppiJets_neutralHadronMultiplicity, &b_hltAK8PFPuppiJets_neutralHadronMultiplicity);
   fChain->SetBranchAddress("hltAK8PFPuppiJets_electronMultiplicity", &hltAK8PFPuppiJets_electronMultiplicity, &b_hltAK8PFPuppiJets_electronMultiplicity);
   fChain->SetBranchAddress("hltAK8PFPuppiJets_photonMultiplicity", &hltAK8PFPuppiJets_photonMultiplicity, &b_hltAK8PFPuppiJets_photonMultiplicity);
   fChain->SetBranchAddress("hltAK8PFPuppiJets_muonMultiplicity", &hltAK8PFPuppiJets_muonMultiplicity, &b_hltAK8PFPuppiJets_muonMultiplicity);
   fChain->SetBranchAddress("hltAK8PFPuppiJetsCorrected_energy", &hltAK8PFPuppiJetsCorrected_energy, &b_hltAK8PFPuppiJetsCorrected_energy);
   fChain->SetBranchAddress("hltAK8PFPuppiJetsCorrected_pt", &hltAK8PFPuppiJetsCorrected_pt, &b_hltAK8PFPuppiJetsCorrected_pt);
   fChain->SetBranchAddress("hltAK8PFPuppiJetsCorrected_eta", &hltAK8PFPuppiJetsCorrected_eta, &b_hltAK8PFPuppiJetsCorrected_eta);
   fChain->SetBranchAddress("hltAK8PFPuppiJetsCorrected_phi", &hltAK8PFPuppiJetsCorrected_phi, &b_hltAK8PFPuppiJetsCorrected_phi);
   fChain->SetBranchAddress("hltAK8PFPuppiJetsCorrected_mass", &hltAK8PFPuppiJetsCorrected_mass, &b_hltAK8PFPuppiJetsCorrected_mass);
   fChain->SetBranchAddress("hltAK8PFPuppiJetsCorrected_jesc", &hltAK8PFPuppiJetsCorrected_jesc, &b_hltAK8PFPuppiJetsCorrected_jesc);
   fChain->SetBranchAddress("hltAK8PFPuppiJetsCorrected_jetArea", &hltAK8PFPuppiJetsCorrected_jetArea, &b_hltAK8PFPuppiJetsCorrected_jetArea);
   fChain->SetBranchAddress("hltAK8PFPuppiJetsCorrected_numberOfDaughters", &hltAK8PFPuppiJetsCorrected_numberOfDaughters, &b_hltAK8PFPuppiJetsCorrected_numberOfDaughters);
   fChain->SetBranchAddress("hltAK8PFPuppiJetsCorrected_chargedHadronEnergyFraction", &hltAK8PFPuppiJetsCorrected_chargedHadronEnergyFraction, &b_hltAK8PFPuppiJetsCorrected_chargedHadronEnergyFraction);
   fChain->SetBranchAddress("hltAK8PFPuppiJetsCorrected_neutralHadronEnergyFraction", &hltAK8PFPuppiJetsCorrected_neutralHadronEnergyFraction, &b_hltAK8PFPuppiJetsCorrected_neutralHadronEnergyFraction);
   fChain->SetBranchAddress("hltAK8PFPuppiJetsCorrected_electronEnergyFraction", &hltAK8PFPuppiJetsCorrected_electronEnergyFraction, &b_hltAK8PFPuppiJetsCorrected_electronEnergyFraction);
   fChain->SetBranchAddress("hltAK8PFPuppiJetsCorrected_photonEnergyFraction", &hltAK8PFPuppiJetsCorrected_photonEnergyFraction, &b_hltAK8PFPuppiJetsCorrected_photonEnergyFraction);
   fChain->SetBranchAddress("hltAK8PFPuppiJetsCorrected_muonEnergyFraction", &hltAK8PFPuppiJetsCorrected_muonEnergyFraction, &b_hltAK8PFPuppiJetsCorrected_muonEnergyFraction);
   fChain->SetBranchAddress("hltAK8PFPuppiJetsCorrected_chargedHadronMultiplicity", &hltAK8PFPuppiJetsCorrected_chargedHadronMultiplicity, &b_hltAK8PFPuppiJetsCorrected_chargedHadronMultiplicity);
   fChain->SetBranchAddress("hltAK8PFPuppiJetsCorrected_neutralHadronMultiplicity", &hltAK8PFPuppiJetsCorrected_neutralHadronMultiplicity, &b_hltAK8PFPuppiJetsCorrected_neutralHadronMultiplicity);
   fChain->SetBranchAddress("hltAK8PFPuppiJetsCorrected_electronMultiplicity", &hltAK8PFPuppiJetsCorrected_electronMultiplicity, &b_hltAK8PFPuppiJetsCorrected_electronMultiplicity);
   fChain->SetBranchAddress("hltAK8PFPuppiJetsCorrected_photonMultiplicity", &hltAK8PFPuppiJetsCorrected_photonMultiplicity, &b_hltAK8PFPuppiJetsCorrected_photonMultiplicity);
   fChain->SetBranchAddress("hltAK8PFPuppiJetsCorrected_muonMultiplicity", &hltAK8PFPuppiJetsCorrected_muonMultiplicity, &b_hltAK8PFPuppiJetsCorrected_muonMultiplicity);
   fChain->SetBranchAddress("hltAK8PFPuppiSoftDropSubJets_energy", &hltAK8PFPuppiSoftDropSubJets_energy, &b_hltAK8PFPuppiSoftDropSubJets_energy);
   fChain->SetBranchAddress("hltAK8PFPuppiSoftDropSubJets_pt", &hltAK8PFPuppiSoftDropSubJets_pt, &b_hltAK8PFPuppiSoftDropSubJets_pt);
   fChain->SetBranchAddress("hltAK8PFPuppiSoftDropSubJets_eta", &hltAK8PFPuppiSoftDropSubJets_eta, &b_hltAK8PFPuppiSoftDropSubJets_eta);
   fChain->SetBranchAddress("hltAK8PFPuppiSoftDropSubJets_phi", &hltAK8PFPuppiSoftDropSubJets_phi, &b_hltAK8PFPuppiSoftDropSubJets_phi);
   fChain->SetBranchAddress("hltAK8PFPuppiSoftDropSubJets_mass", &hltAK8PFPuppiSoftDropSubJets_mass, &b_hltAK8PFPuppiSoftDropSubJets_mass);
   fChain->SetBranchAddress("hltAK8PFPuppiSoftDropSubJets_jesc", &hltAK8PFPuppiSoftDropSubJets_jesc, &b_hltAK8PFPuppiSoftDropSubJets_jesc);
   fChain->SetBranchAddress("hltAK8PFPuppiSoftDropSubJets_jetArea", &hltAK8PFPuppiSoftDropSubJets_jetArea, &b_hltAK8PFPuppiSoftDropSubJets_jetArea);
   fChain->SetBranchAddress("hltAK8PFPuppiSoftDropSubJets_numberOfDaughters", &hltAK8PFPuppiSoftDropSubJets_numberOfDaughters, &b_hltAK8PFPuppiSoftDropSubJets_numberOfDaughters);
   fChain->SetBranchAddress("hltAK8PFPuppiSoftDropSubJets_chargedHadronEnergyFraction", &hltAK8PFPuppiSoftDropSubJets_chargedHadronEnergyFraction, &b_hltAK8PFPuppiSoftDropSubJets_chargedHadronEnergyFraction);
   fChain->SetBranchAddress("hltAK8PFPuppiSoftDropSubJets_neutralHadronEnergyFraction", &hltAK8PFPuppiSoftDropSubJets_neutralHadronEnergyFraction, &b_hltAK8PFPuppiSoftDropSubJets_neutralHadronEnergyFraction);
   fChain->SetBranchAddress("hltAK8PFPuppiSoftDropSubJets_electronEnergyFraction", &hltAK8PFPuppiSoftDropSubJets_electronEnergyFraction, &b_hltAK8PFPuppiSoftDropSubJets_electronEnergyFraction);
   fChain->SetBranchAddress("hltAK8PFPuppiSoftDropSubJets_photonEnergyFraction", &hltAK8PFPuppiSoftDropSubJets_photonEnergyFraction, &b_hltAK8PFPuppiSoftDropSubJets_photonEnergyFraction);
   fChain->SetBranchAddress("hltAK8PFPuppiSoftDropSubJets_muonEnergyFraction", &hltAK8PFPuppiSoftDropSubJets_muonEnergyFraction, &b_hltAK8PFPuppiSoftDropSubJets_muonEnergyFraction);
   fChain->SetBranchAddress("hltAK8PFPuppiSoftDropSubJets_chargedHadronMultiplicity", &hltAK8PFPuppiSoftDropSubJets_chargedHadronMultiplicity, &b_hltAK8PFPuppiSoftDropSubJets_chargedHadronMultiplicity);
   fChain->SetBranchAddress("hltAK8PFPuppiSoftDropSubJets_neutralHadronMultiplicity", &hltAK8PFPuppiSoftDropSubJets_neutralHadronMultiplicity, &b_hltAK8PFPuppiSoftDropSubJets_neutralHadronMultiplicity);
   fChain->SetBranchAddress("hltAK8PFPuppiSoftDropSubJets_electronMultiplicity", &hltAK8PFPuppiSoftDropSubJets_electronMultiplicity, &b_hltAK8PFPuppiSoftDropSubJets_electronMultiplicity);
   fChain->SetBranchAddress("hltAK8PFPuppiSoftDropSubJets_photonMultiplicity", &hltAK8PFPuppiSoftDropSubJets_photonMultiplicity, &b_hltAK8PFPuppiSoftDropSubJets_photonMultiplicity);
   fChain->SetBranchAddress("hltAK8PFPuppiSoftDropSubJets_muonMultiplicity", &hltAK8PFPuppiSoftDropSubJets_muonMultiplicity, &b_hltAK8PFPuppiSoftDropSubJets_muonMultiplicity);
   fChain->SetBranchAddress("genMETTrue_pt", &genMETTrue_pt, &b_genMETTrue_pt);
   fChain->SetBranchAddress("genMETTrue_phi", &genMETTrue_phi, &b_genMETTrue_phi);
   fChain->SetBranchAddress("genMETTrue_sumEt", &genMETTrue_sumEt, &b_genMETTrue_sumEt);
   fChain->SetBranchAddress("genMETTrue_NeutralEMEtFraction", &genMETTrue_NeutralEMEtFraction, &b_genMETTrue_NeutralEMEtFraction);
   fChain->SetBranchAddress("genMETTrue_NeutralHadEtFraction", &genMETTrue_NeutralHadEtFraction, &b_genMETTrue_NeutralHadEtFraction);
   fChain->SetBranchAddress("genMETTrue_ChargedEMEtFraction", &genMETTrue_ChargedEMEtFraction, &b_genMETTrue_ChargedEMEtFraction);
   fChain->SetBranchAddress("genMETTrue_ChargedHadEtFraction", &genMETTrue_ChargedHadEtFraction, &b_genMETTrue_ChargedHadEtFraction);
   fChain->SetBranchAddress("genMETTrue_MuonEtFraction", &genMETTrue_MuonEtFraction, &b_genMETTrue_MuonEtFraction);
   fChain->SetBranchAddress("genMETTrue_InvisibleEtFraction", &genMETTrue_InvisibleEtFraction, &b_genMETTrue_InvisibleEtFraction);
   fChain->SetBranchAddress("hltCaloMET_pt", &hltCaloMET_pt, &b_hltCaloMET_pt);
   fChain->SetBranchAddress("hltCaloMET_phi", &hltCaloMET_phi, &b_hltCaloMET_phi);
   fChain->SetBranchAddress("hltCaloMET_sumEt", &hltCaloMET_sumEt, &b_hltCaloMET_sumEt);
   fChain->SetBranchAddress("hltPFMET_pt", &hltPFMET_pt, &b_hltPFMET_pt);
   fChain->SetBranchAddress("hltPFMET_phi", &hltPFMET_phi, &b_hltPFMET_phi);
   fChain->SetBranchAddress("hltPFMET_sumEt", &hltPFMET_sumEt, &b_hltPFMET_sumEt);
   fChain->SetBranchAddress("hltPFMET_NeutralEMFraction", &hltPFMET_NeutralEMFraction, &b_hltPFMET_NeutralEMFraction);
   fChain->SetBranchAddress("hltPFMET_NeutralHadEtFraction", &hltPFMET_NeutralHadEtFraction, &b_hltPFMET_NeutralHadEtFraction);
   fChain->SetBranchAddress("hltPFMET_ChargedEMEtFraction", &hltPFMET_ChargedEMEtFraction, &b_hltPFMET_ChargedEMEtFraction);
   fChain->SetBranchAddress("hltPFMET_ChargedHadEtFraction", &hltPFMET_ChargedHadEtFraction, &b_hltPFMET_ChargedHadEtFraction);
   fChain->SetBranchAddress("hltPFMET_MuonEtFraction", &hltPFMET_MuonEtFraction, &b_hltPFMET_MuonEtFraction);
   fChain->SetBranchAddress("hltPFMET_Type6EtFraction", &hltPFMET_Type6EtFraction, &b_hltPFMET_Type6EtFraction);
   fChain->SetBranchAddress("hltPFMET_Type7EtFraction", &hltPFMET_Type7EtFraction, &b_hltPFMET_Type7EtFraction);
   fChain->SetBranchAddress("hltPFPuppiMET_pt", &hltPFPuppiMET_pt, &b_hltPFPuppiMET_pt);
   fChain->SetBranchAddress("hltPFPuppiMET_phi", &hltPFPuppiMET_phi, &b_hltPFPuppiMET_phi);
   fChain->SetBranchAddress("hltPFPuppiMET_sumEt", &hltPFPuppiMET_sumEt, &b_hltPFPuppiMET_sumEt);
   fChain->SetBranchAddress("hltPFPuppiMET_NeutralEMFraction", &hltPFPuppiMET_NeutralEMFraction, &b_hltPFPuppiMET_NeutralEMFraction);
   fChain->SetBranchAddress("hltPFPuppiMET_NeutralHadEtFraction", &hltPFPuppiMET_NeutralHadEtFraction, &b_hltPFPuppiMET_NeutralHadEtFraction);
   fChain->SetBranchAddress("hltPFPuppiMET_ChargedEMEtFraction", &hltPFPuppiMET_ChargedEMEtFraction, &b_hltPFPuppiMET_ChargedEMEtFraction);
   fChain->SetBranchAddress("hltPFPuppiMET_ChargedHadEtFraction", &hltPFPuppiMET_ChargedHadEtFraction, &b_hltPFPuppiMET_ChargedHadEtFraction);
   fChain->SetBranchAddress("hltPFPuppiMET_MuonEtFraction", &hltPFPuppiMET_MuonEtFraction, &b_hltPFPuppiMET_MuonEtFraction);
   fChain->SetBranchAddress("hltPFPuppiMET_Type6EtFraction", &hltPFPuppiMET_Type6EtFraction, &b_hltPFPuppiMET_Type6EtFraction);
   fChain->SetBranchAddress("hltPFPuppiMET_Type7EtFraction", &hltPFPuppiMET_Type7EtFraction, &b_hltPFPuppiMET_Type7EtFraction);
   fChain->SetBranchAddress("hltPFPuppiMETTypeOne_pt", &hltPFPuppiMETTypeOne_pt, &b_hltPFPuppiMETTypeOne_pt);
   fChain->SetBranchAddress("hltPFPuppiMETTypeOne_phi", &hltPFPuppiMETTypeOne_phi, &b_hltPFPuppiMETTypeOne_phi);
   fChain->SetBranchAddress("hltPFPuppiMETTypeOne_sumEt", &hltPFPuppiMETTypeOne_sumEt, &b_hltPFPuppiMETTypeOne_sumEt);
   fChain->SetBranchAddress("hltPFPuppiMETTypeOne_NeutralEMFraction", &hltPFPuppiMETTypeOne_NeutralEMFraction, &b_hltPFPuppiMETTypeOne_NeutralEMFraction);
   fChain->SetBranchAddress("hltPFPuppiMETTypeOne_NeutralHadEtFraction", &hltPFPuppiMETTypeOne_NeutralHadEtFraction, &b_hltPFPuppiMETTypeOne_NeutralHadEtFraction);
   fChain->SetBranchAddress("hltPFPuppiMETTypeOne_ChargedEMEtFraction", &hltPFPuppiMETTypeOne_ChargedEMEtFraction, &b_hltPFPuppiMETTypeOne_ChargedEMEtFraction);
   fChain->SetBranchAddress("hltPFPuppiMETTypeOne_ChargedHadEtFraction", &hltPFPuppiMETTypeOne_ChargedHadEtFraction, &b_hltPFPuppiMETTypeOne_ChargedHadEtFraction);
   fChain->SetBranchAddress("hltPFPuppiMETTypeOne_MuonEtFraction", &hltPFPuppiMETTypeOne_MuonEtFraction, &b_hltPFPuppiMETTypeOne_MuonEtFraction);
   fChain->SetBranchAddress("hltPFPuppiMETTypeOne_Type6EtFraction", &hltPFPuppiMETTypeOne_Type6EtFraction, &b_hltPFPuppiMETTypeOne_Type6EtFraction);
   fChain->SetBranchAddress("hltPFPuppiMETTypeOne_Type7EtFraction", &hltPFPuppiMETTypeOne_Type7EtFraction, &b_hltPFPuppiMETTypeOne_Type7EtFraction);
   Notify();
}

bool JMETree::Notify()
{
   // The Notify() function is called when a new file is opened. This
   // can be for a new TTree in a TChain. It is normally not necessary to make changes
   // to the generated code, but the routine can be extended by the
   // user if needed. The return value is currently not used.

   return true;
}

void JMETree::Show(Long64_t entry)
{
// Print contents of entry.
// If entry is not specified, print current entry
   if (!fChain) return;
   fChain->Show(entry);
}
Int_t JMETree::Cut(Long64_t entry)
{
// This function may be called from Loop.
// returns  1 if entry is accepted.
// returns -1 otherwise.
   return 1;
}
#endif // #ifdef JMETree_cxx
