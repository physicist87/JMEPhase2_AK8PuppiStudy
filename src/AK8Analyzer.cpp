#include "AK8Analyzer.h"
#include "Utils.h"

#include <TFile.h>
#include <TParameter.h>
#include <TLorentzVector.h>

#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <stdexcept>

AK8Analyzer::AK8Analyzer(TTree* tree, double dRcut, double topWDRcut)
    : JMETree(tree), dRcut_(dRcut), topWDRcut_(topWDRcut) {}

void AK8Analyzer::run(const std::string&   rootOut,
                      const EventSelector& sel) {
    bookKinematics();
    bookRankedKinematics();
    bookMultiplicity();
    bookMatching();
    bookRankedMatching();
    bookTopWMatching();
    bookTopWMatching02();
    bookZpMatching();
    bookHiggsMatching();
    bookGenInventory();
    bookGenTruthKinematics();
    bookZpDecayFinder();
    bookHiggsDecayFinder();
    bookTopDecayFinder();

    eventLoop(sel);
    saveROOT(rootOut, sel);

    std::cout << "[AK8Analyzer] Done. ROOT -> " << rootOut << std::endl;
}

namespace {
// Shared collection list for kinCols_/leadCols_/subleadCols_ — they all
// compare the same set of jet collections, just with a different jet
// selected per event (all passing jets / leading / subleading).
// Must stay in sync with AK8Plotter's copy of this list.
std::vector<JetCollection> makeKinCollections() {
    std::vector<JetCollection> cols;
    // label, prefix, color, lineStyle, isGen
    cols.emplace_back("Gen AK8",         "ak8GenJetsNoNu",             kBlack,    2, true );
    cols.emplace_back("PF",              "hltAK8PFJets",               kRed+1,    1, false);
    cols.emplace_back("PUPPI",           "hltAK8PFPuppiJets",          kBlue+1,   1, false);
    cols.emplace_back("PUPPI Corrected", "hltAK8PFPuppiJetsCorrected", kGreen+2,  1, false);
    cols.emplace_back("CHS",             "hltAK8PFCHSJets",            kOrange+1, 1, false);
    cols.emplace_back("CHS Corrected",   "hltAK8PFCHSJetsCorrected",   kMagenta+1,1, false);
    cols.emplace_back("SoftDrop",        "hltAK8PFPuppiSoftDropJets",    kCyan+1,  1, false);
    cols.emplace_back("SoftDrop SubJets","hltAK8PFPuppiSoftDropSubJets", kSpring+9,1, false);
    return cols;
}
}

// ----------------------------------------------------------
void AK8Analyzer::bookKinematics() {
    kinDefs_ = defaultKinDefs();
    kinCols_ = makeKinCollections();
    for (auto& col : kinCols_) col.bookHistos(kinDefs_);
}

// ----------------------------------------------------------
void AK8Analyzer::bookRankedKinematics() {
    leadCols_    = makeKinCollections();
    subleadCols_ = makeKinCollections();
    for (auto& col : leadCols_)    col.bookHistos(kinDefs_);
    for (auto& col : subleadCols_) col.bookHistos(kinDefs_);
}

// ----------------------------------------------------------
void AK8Analyzer::bookMultiplicity() {
    multDefs_ = { { "njet", "AK8 Jet Multiplicity", 15, -0.5, 14.5 } };
    for (auto& col : kinCols_) col.bookHistos(multDefs_);
}

// ----------------------------------------------------------
void AK8Analyzer::bookMatching() {
    // Matching: HLT collections only (no Gen entry — Gen is the reference)
    matchHistos_.emplace_back("PF",              "hltAK8PFJets",               kRed+1    );
    matchHistos_.emplace_back("PUPPI",           "hltAK8PFPuppiJets",          kBlue+1   );
    matchHistos_.emplace_back("PUPPI Corrected", "hltAK8PFPuppiJetsCorrected", kGreen+2  );
    matchHistos_.emplace_back("CHS",              "hltAK8PFCHSJets",           kOrange+1 );
    matchHistos_.emplace_back("CHS Corrected",    "hltAK8PFCHSJetsCorrected",  kMagenta+1);
    matchHistos_.emplace_back("SoftDrop",         "hltAK8PFPuppiSoftDropJets",    kCyan+1,  1);
    matchHistos_.emplace_back("SoftDrop SubJets", "hltAK8PFPuppiSoftDropSubJets", kSpring+9,1);
    for (auto& mh : matchHistos_) mh.book();
}

// ----------------------------------------------------------
void AK8Analyzer::bookRankedMatching() {
    // Same 7 HLT collections/colors as bookMatching(), matched against the
    // gen AK8 jet (default refLabel/refShort), but restricted to the
    // leading (rank 0) / subleading (rank 1) HLT jet per event via
    // matchTag "lead"/"sublead". Must stay in sync with AK8Plotter's copy
    // of this list (defineRankedMatching()).
    leadMatchHistos_.emplace_back("PF",              "hltAK8PFJets",               kRed+1,    1, "Gen Jet", "Gen", "lead");
    leadMatchHistos_.emplace_back("PUPPI",           "hltAK8PFPuppiJets",          kBlue+1,   1, "Gen Jet", "Gen", "lead");
    leadMatchHistos_.emplace_back("PUPPI Corrected", "hltAK8PFPuppiJetsCorrected", kGreen+2,  1, "Gen Jet", "Gen", "lead");
    leadMatchHistos_.emplace_back("CHS",             "hltAK8PFCHSJets",            kOrange+1, 1, "Gen Jet", "Gen", "lead");
    leadMatchHistos_.emplace_back("CHS Corrected",   "hltAK8PFCHSJetsCorrected",   kMagenta+1,1, "Gen Jet", "Gen", "lead");
    leadMatchHistos_.emplace_back("SoftDrop",        "hltAK8PFPuppiSoftDropJets",    kCyan+1,  1, "Gen Jet", "Gen", "lead");
    leadMatchHistos_.emplace_back("SoftDrop SubJets","hltAK8PFPuppiSoftDropSubJets", kSpring+9,1, "Gen Jet", "Gen", "lead");
    for (auto& mh : leadMatchHistos_) mh.book();

    subleadMatchHistos_.emplace_back("PF",              "hltAK8PFJets",               kRed+1,    1, "Gen Jet", "Gen", "sublead");
    subleadMatchHistos_.emplace_back("PUPPI",           "hltAK8PFPuppiJets",          kBlue+1,   1, "Gen Jet", "Gen", "sublead");
    subleadMatchHistos_.emplace_back("PUPPI Corrected", "hltAK8PFPuppiJetsCorrected", kGreen+2,  1, "Gen Jet", "Gen", "sublead");
    subleadMatchHistos_.emplace_back("CHS",             "hltAK8PFCHSJets",            kOrange+1, 1, "Gen Jet", "Gen", "sublead");
    subleadMatchHistos_.emplace_back("CHS Corrected",   "hltAK8PFCHSJetsCorrected",   kMagenta+1,1, "Gen Jet", "Gen", "sublead");
    subleadMatchHistos_.emplace_back("SoftDrop",        "hltAK8PFPuppiSoftDropJets",    kCyan+1,  1, "Gen Jet", "Gen", "sublead");
    subleadMatchHistos_.emplace_back("SoftDrop SubJets","hltAK8PFPuppiSoftDropSubJets", kSpring+9,1, "Gen Jet", "Gen", "sublead");
    for (auto& mh : subleadMatchHistos_) mh.book();
}

// ----------------------------------------------------------
void AK8Analyzer::bookTopWMatching() {
    // Same 7 HLT collections/colors as bookMatching(), just matched
    // against gen top/tbar (topMatchHistos_) or gen W+/W- (wMatchHistos_)
    // instead of the gen AK8 jet. Must stay in sync with AK8Plotter's copy
    // of this list (src/AK8Plotter.cpp, defineTopWMatching()).
    topMatchHistos_.emplace_back("PF",              "hltAK8PFJets",               kRed+1,    1, "Gen Top", "Top", "top");
    topMatchHistos_.emplace_back("PUPPI",           "hltAK8PFPuppiJets",          kBlue+1,   1, "Gen Top", "Top", "top");
    topMatchHistos_.emplace_back("PUPPI Corrected", "hltAK8PFPuppiJetsCorrected", kGreen+2,  1, "Gen Top", "Top", "top");
    topMatchHistos_.emplace_back("CHS",             "hltAK8PFCHSJets",            kOrange+1, 1, "Gen Top", "Top", "top");
    topMatchHistos_.emplace_back("CHS Corrected",   "hltAK8PFCHSJetsCorrected",   kMagenta+1,1, "Gen Top", "Top", "top");
    topMatchHistos_.emplace_back("SoftDrop",        "hltAK8PFPuppiSoftDropJets",    kCyan+1,  1, "Gen Top", "Top", "top");
    topMatchHistos_.emplace_back("SoftDrop SubJets","hltAK8PFPuppiSoftDropSubJets", kSpring+9,1, "Gen Top", "Top", "top");
    for (auto& mh : topMatchHistos_) mh.book();

    wMatchHistos_.emplace_back("PF",              "hltAK8PFJets",               kRed+1,    1, "Gen W", "W", "w");
    wMatchHistos_.emplace_back("PUPPI",           "hltAK8PFPuppiJets",          kBlue+1,   1, "Gen W", "W", "w");
    wMatchHistos_.emplace_back("PUPPI Corrected", "hltAK8PFPuppiJetsCorrected", kGreen+2,  1, "Gen W", "W", "w");
    wMatchHistos_.emplace_back("CHS",             "hltAK8PFCHSJets",            kOrange+1, 1, "Gen W", "W", "w");
    wMatchHistos_.emplace_back("CHS Corrected",   "hltAK8PFCHSJetsCorrected",   kMagenta+1,1, "Gen W", "W", "w");
    wMatchHistos_.emplace_back("SoftDrop",        "hltAK8PFPuppiSoftDropJets",    kCyan+1,  1, "Gen W", "W", "w");
    wMatchHistos_.emplace_back("SoftDrop SubJets","hltAK8PFPuppiSoftDropSubJets", kSpring+9,1, "Gen W", "W", "w");
    for (auto& mh : wMatchHistos_) mh.book();
}

// ----------------------------------------------------------
void AK8Analyzer::bookTopWMatching02() {
    // Same 7 HLT collections/colors as bookTopWMatching(), just matched
    // with ΔR < dRcut_ (0.2) instead of topWDRcut_ (0.8). matchTag
    // "top02"/"w02" keeps the ROOT directories distinct. Must stay in sync
    // with AK8Plotter's copy (defineTopWMatching02()).
    topMatchHistos02_.emplace_back("PF",              "hltAK8PFJets",               kRed+1,    1, "Gen Top", "Top", "top02");
    topMatchHistos02_.emplace_back("PUPPI",           "hltAK8PFPuppiJets",          kBlue+1,   1, "Gen Top", "Top", "top02");
    topMatchHistos02_.emplace_back("PUPPI Corrected", "hltAK8PFPuppiJetsCorrected", kGreen+2,  1, "Gen Top", "Top", "top02");
    topMatchHistos02_.emplace_back("CHS",             "hltAK8PFCHSJets",            kOrange+1, 1, "Gen Top", "Top", "top02");
    topMatchHistos02_.emplace_back("CHS Corrected",   "hltAK8PFCHSJetsCorrected",   kMagenta+1,1, "Gen Top", "Top", "top02");
    topMatchHistos02_.emplace_back("SoftDrop",        "hltAK8PFPuppiSoftDropJets",    kCyan+1,  1, "Gen Top", "Top", "top02");
    topMatchHistos02_.emplace_back("SoftDrop SubJets","hltAK8PFPuppiSoftDropSubJets", kSpring+9,1, "Gen Top", "Top", "top02");
    for (auto& mh : topMatchHistos02_) mh.book();

    wMatchHistos02_.emplace_back("PF",              "hltAK8PFJets",               kRed+1,    1, "Gen W", "W", "w02");
    wMatchHistos02_.emplace_back("PUPPI",           "hltAK8PFPuppiJets",          kBlue+1,   1, "Gen W", "W", "w02");
    wMatchHistos02_.emplace_back("PUPPI Corrected", "hltAK8PFPuppiJetsCorrected", kGreen+2,  1, "Gen W", "W", "w02");
    wMatchHistos02_.emplace_back("CHS",             "hltAK8PFCHSJets",            kOrange+1, 1, "Gen W", "W", "w02");
    wMatchHistos02_.emplace_back("CHS Corrected",   "hltAK8PFCHSJetsCorrected",   kMagenta+1,1, "Gen W", "W", "w02");
    wMatchHistos02_.emplace_back("SoftDrop",        "hltAK8PFPuppiSoftDropJets",    kCyan+1,  1, "Gen W", "W", "w02");
    wMatchHistos02_.emplace_back("SoftDrop SubJets","hltAK8PFPuppiSoftDropSubJets", kSpring+9,1, "Gen W", "W", "w02");
    for (auto& mh : wMatchHistos02_) mh.book();
}

// ----------------------------------------------------------
void AK8Analyzer::bookZpMatching() {
    // Same 7 HLT collections/colors as bookMatching()/bookTopWMatching().
    // Must stay in sync with AK8Plotter's copy (defineZpMatching()).
    zpMatchHistos_.emplace_back("PF",              "hltAK8PFJets",               kRed+1,    1, "Gen Z'", "Z'", "zp");
    zpMatchHistos_.emplace_back("PUPPI",           "hltAK8PFPuppiJets",          kBlue+1,   1, "Gen Z'", "Z'", "zp");
    zpMatchHistos_.emplace_back("PUPPI Corrected", "hltAK8PFPuppiJetsCorrected", kGreen+2,  1, "Gen Z'", "Z'", "zp");
    zpMatchHistos_.emplace_back("CHS",             "hltAK8PFCHSJets",            kOrange+1, 1, "Gen Z'", "Z'", "zp");
    zpMatchHistos_.emplace_back("CHS Corrected",   "hltAK8PFCHSJetsCorrected",   kMagenta+1,1, "Gen Z'", "Z'", "zp");
    zpMatchHistos_.emplace_back("SoftDrop",        "hltAK8PFPuppiSoftDropJets",    kCyan+1,  1, "Gen Z'", "Z'", "zp");
    zpMatchHistos_.emplace_back("SoftDrop SubJets","hltAK8PFPuppiSoftDropSubJets", kSpring+9,1, "Gen Z'", "Z'", "zp");
    for (auto& mh : zpMatchHistos_) mh.book();
}

// ----------------------------------------------------------
void AK8Analyzer::bookHiggsMatching() {
    // Same 7 HLT collections/colors as bookMatching()/bookTopWMatching(),
    // matched against gen Higgs (pdgId=25) instead. Must stay in sync with
    // AK8Plotter's copy (defineHiggsMatching()).
    higgsMatchHistos_.emplace_back("PF",              "hltAK8PFJets",               kRed+1,    1, "Gen Higgs", "Higgs", "higgs");
    higgsMatchHistos_.emplace_back("PUPPI",           "hltAK8PFPuppiJets",          kBlue+1,   1, "Gen Higgs", "Higgs", "higgs");
    higgsMatchHistos_.emplace_back("PUPPI Corrected", "hltAK8PFPuppiJetsCorrected", kGreen+2,  1, "Gen Higgs", "Higgs", "higgs");
    higgsMatchHistos_.emplace_back("CHS",             "hltAK8PFCHSJets",            kOrange+1, 1, "Gen Higgs", "Higgs", "higgs");
    higgsMatchHistos_.emplace_back("CHS Corrected",   "hltAK8PFCHSJetsCorrected",   kMagenta+1,1, "Gen Higgs", "Higgs", "higgs");
    higgsMatchHistos_.emplace_back("SoftDrop",        "hltAK8PFPuppiSoftDropJets",    kCyan+1,  1, "Gen Higgs", "Higgs", "higgs");
    higgsMatchHistos_.emplace_back("SoftDrop SubJets","hltAK8PFPuppiSoftDropSubJets", kSpring+9,1, "Gen Higgs", "Higgs", "higgs");
    for (auto& mh : higgsMatchHistos_) mh.book();
}

// ----------------------------------------------------------
void AK8Analyzer::bookGenInventory() {
    // 8 bins: an empty padding bin on each side (1 and 8) so the bars
    // don't butt up against the axis edges, with the 6 real categories
    // in bins 2-7. Bin centers used by the Fill() calls in eventLoop()
    // must match: t=1.5, tbar=2.5, W+=3.5, W-=4.5, Z'=5.5, H=6.5.
    genInventoryHisto_ = new TH1F("genParticleInventory", ";;Count", 8, 0., 8.);
    genInventoryHisto_->SetDirectory(nullptr);
    genInventoryHisto_->Sumw2();
    genInventoryHisto_->GetXaxis()->SetBinLabel(2, "#splitline{t}{(6)}");
    genInventoryHisto_->GetXaxis()->SetBinLabel(3, "#splitline{#bar{t}}{(-6)}");
    genInventoryHisto_->GetXaxis()->SetBinLabel(4, "#splitline{W^{+}}{(24)}");
    genInventoryHisto_->GetXaxis()->SetBinLabel(5, "#splitline{W^{-}}{(-24)}");
    genInventoryHisto_->GetXaxis()->SetBinLabel(6, "#splitline{Z'}{(32)}");
    genInventoryHisto_->GetXaxis()->SetBinLabel(7, "#splitline{H}{(25)}");

    genInventoryAllHisto_ = new TH1F("genParticleInventoryAllStatus", ";;Count", 8, 0., 8.);
    genInventoryAllHisto_->SetDirectory(nullptr);
    genInventoryAllHisto_->Sumw2();
    genInventoryAllHisto_->GetXaxis()->SetBinLabel(2, "#splitline{t}{(6)}");
    genInventoryAllHisto_->GetXaxis()->SetBinLabel(3, "#splitline{#bar{t}}{(-6)}");
    genInventoryAllHisto_->GetXaxis()->SetBinLabel(4, "#splitline{W^{+}}{(24)}");
    genInventoryAllHisto_->GetXaxis()->SetBinLabel(5, "#splitline{W^{-}}{(-24)}");
    genInventoryAllHisto_->GetXaxis()->SetBinLabel(6, "#splitline{Z'}{(32)}");
    genInventoryAllHisto_->GetXaxis()->SetBinLabel(7, "#splitline{H}{(25)}");
}

// ----------------------------------------------------------
void AK8Analyzer::bookGenTruthKinematics() {
    // Separate ranges per particle since mass/energy scales differ wildly
    // (top ~172 GeV, W ~80 GeV, Z' potentially O(TeV)). Must stay in sync
    // with AK8Plotter's copy of these lists (defineGenTruthKinematics()).
    genTopDefs_ = {
        { "pt",   "p_{T} [GeV]",   100,    0., 2000. },
        { "y",    "Rapidity y",     60,   -6.,    6. },
        { "phi",  "#phi [rad]",     64,  -3.2,   3.2 },
        { "E",    "Energy [GeV]",  100,    0., 3000. },
        { "mass", "Mass [GeV]",    100,  150.,  200. },
    };
    genWDefs_ = {
        { "pt",   "p_{T} [GeV]",   100,    0., 2000. },
        { "y",    "Rapidity y",     60,   -6.,    6. },
        { "phi",  "#phi [rad]",     64,  -3.2,   3.2 },
        { "E",    "Energy [GeV]",  100,    0., 2000. },
        { "mass", "Mass [GeV]",    100,   60.,  100. },
    };
    genZpDefs_ = {
        { "pt",   "p_{T} [GeV]",   100,    0., 2000. },
        { "y",    "Rapidity y",     60,   -6.,    6. },
        { "phi",  "#phi [rad]",     64,  -3.2,   3.2 },
        { "E",    "Energy [GeV]",  100,    0., 4000. },
        { "mass", "Mass [GeV]",    100,    0., 3000. },
    };
    genTopCol_.bookHistos(genTopDefs_);
    genWCol_.bookHistos(genWDefs_);
    genZpCol_.bookHistos(genZpDefs_);

    // NOTE: this sample (XtoHH_MX*_MH-20to250_...) scans the generated Higgs
    // mass over M_H = 20-250 GeV rather than a single ~125 GeV resonance, so
    // the mass range must be wide enough to show that full scan rather than
    // clipping it into over/underflow (previously hardcoded to 100-150 GeV,
    // which only showed a flat slice with no resonance and a misleadingly
    // narrow Std Dev).
    genHiggsDefs_ = {
        { "pt",   "p_{T} [GeV]",   100,    0., 2000. },
        { "y",    "Rapidity y",     60,   -6.,    6. },
        { "phi",  "#phi [rad]",     64,  -3.2,   3.2 },
        { "E",    "Energy [GeV]",  100,    0., 2000. },
        { "mass", "Mass [GeV]",    100,    0.,  300. },
    };
    genHiggsCol_.bookHistos(genHiggsDefs_);
}

// ----------------------------------------------------------
void AK8Analyzer::bookZpDecayFinder() {
    // Tau mass ~1.78 GeV, but the "mass" here is the gen-particle's
    // recorded mass (~PDG tau mass regardless of momentum), so the range
    // just needs to comfortably bracket that — kept wide/round rather than
    // fine-binned since it's not the interesting variable here.
    genTauDefs_ = {
        { "pt",   "p_{T} [GeV]",   100,   0., 1000. },
        { "y",    "Rapidity y",     60,  -6.,    6. },
        { "phi",  "#phi [rad]",     64, -3.2,   3.2 },
        { "E",    "Energy [GeV]",  100,   0., 1500. },
        { "mass", "Mass [GeV]",    100,   0.,    5. },
    };
    zpDecayFinder_.bookHistos(genTauDefs_);
}

// ----------------------------------------------------------
void AK8Analyzer::bookHiggsDecayFinder() {
    // b-quark mass is ~4.18 GeV regardless of momentum (same fixed-mass
    // convention as genTauDefs_ for tau) -- range just needs to bracket
    // that comfortably, kept round since mass isn't the interesting
    // variable here.
    genBfromHiggsDefs_ = {
        { "pt",   "p_{T} [GeV]",   100,   0., 1000. },
        { "y",    "Rapidity y",     60,  -6.,    6. },
        { "phi",  "#phi [rad]",     64, -3.2,   3.2 },
        { "E",    "Energy [GeV]",  100,   0., 1500. },
        { "mass", "Mass [GeV]",    100,   0.,   10. },
    };
    higgsDecayFinder_.bookHistos(genBfromHiggsDefs_);
}

// ----------------------------------------------------------
void AK8Analyzer::bookTopDecayFinder() {
    // Same W mass range as genWDefs_ (60-100 GeV) -- it's the same
    // physical W boson regardless of whether it came from a top or was
    // matched directly via genInventoryHisto_.
    genWfromTopDefs_ = {
        { "pt",   "p_{T} [GeV]",   100,    0., 2000. },
        { "y",    "Rapidity y",     60,   -6.,    6. },
        { "phi",  "#phi [rad]",     64,  -3.2,   3.2 },
        { "E",    "Energy [GeV]",  100,    0., 2000. },
        { "mass", "Mass [GeV]",    100,   60.,  100. },
    };
    topDecayFinder_.bookHistos(genWfromTopDefs_);
}

// ----------------------------------------------------------
AK8Analyzer::JetBranches AK8Analyzer::getBranches(const std::string& pfx) const {
    JetBranches b;
    if      (pfx == "ak8GenJetsNoNu")             { b.pt = ak8GenJetsNoNu_pt;             b.eta = ak8GenJetsNoNu_eta;             b.phi = ak8GenJetsNoNu_phi;             b.mass = ak8GenJetsNoNu_mass; }
    else if (pfx == "hltAK8PFJets")               { b.pt = hltAK8PFJets_pt;               b.eta = hltAK8PFJets_eta;               b.phi = hltAK8PFJets_phi;               b.mass = hltAK8PFJets_mass; }
    else if (pfx == "hltAK8PFPuppiJets")          { b.pt = hltAK8PFPuppiJets_pt;          b.eta = hltAK8PFPuppiJets_eta;          b.phi = hltAK8PFPuppiJets_phi;          b.mass = hltAK8PFPuppiJets_mass; }
    else if (pfx == "hltAK8PFPuppiJetsCorrected") { b.pt = hltAK8PFPuppiJetsCorrected_pt; b.eta = hltAK8PFPuppiJetsCorrected_eta; b.phi = hltAK8PFPuppiJetsCorrected_phi; b.mass = hltAK8PFPuppiJetsCorrected_mass; }
    else if (pfx == "hltAK8PFCHSJets")            { b.pt = hltAK8PFCHSJets_pt;            b.eta = hltAK8PFCHSJets_eta;            b.phi = hltAK8PFCHSJets_phi;            b.mass = hltAK8PFCHSJets_mass; }
    else if (pfx == "hltAK8PFCHSJetsCorrected")   { b.pt = hltAK8PFCHSJetsCorrected_pt;   b.eta = hltAK8PFCHSJetsCorrected_eta;   b.phi = hltAK8PFCHSJetsCorrected_phi;   b.mass = hltAK8PFCHSJetsCorrected_mass; }
    else if (pfx == "hltAK8PFPuppiSoftDropJets")     { b.pt = hltAK8PFPuppiSoftDropJets_pt;    b.eta = hltAK8PFPuppiSoftDropJets_eta;    b.phi = hltAK8PFPuppiSoftDropJets_phi;    b.mass = hltAK8PFPuppiSoftDropJets_mass; }
    else if (pfx == "hltAK8PFPuppiSoftDropSubJets")  { b.pt = hltAK8PFPuppiSoftDropSubJets_pt; b.eta = hltAK8PFPuppiSoftDropSubJets_eta; b.phi = hltAK8PFPuppiSoftDropSubJets_phi; b.mass = hltAK8PFPuppiSoftDropSubJets_mass; }
    return b;
}

// ----------------------------------------------------------
int AK8Analyzer::closestGenJet(double hlt_eta, double hlt_phi) const {
    if (!ak8GenJetsNoNu_eta || ak8GenJetsNoNu_eta->empty()) return -1;
    int    best  = -1;
    double drMin = std::numeric_limits<double>::max();
    for (std::size_t g = 0; g < ak8GenJetsNoNu_eta->size(); ++g) {
        double dr = deltaR(hlt_eta, hlt_phi,
                           (*ak8GenJetsNoNu_eta)[g],
                           (*ak8GenJetsNoNu_phi)[g]);
        if (dr < drMin) { drMin = dr; best = (int)g; }
    }
    return best;
}

// ----------------------------------------------------------
int AK8Analyzer::rankedJetIndex(const EventSelector& sel,
                                const std::vector<float>* pt_v,
                                std::size_t rank) const {
    if (!pt_v) return -1;
    std::vector<std::size_t> passing;
    passing.reserve(pt_v->size());
    for (std::size_t i = 0; i < pt_v->size(); ++i) {
        if (sel.passHLTJet(pt_v, i)) passing.push_back(i);
    }
    if (rank >= passing.size()) return -1;
    std::sort(passing.begin(), passing.end(),
              [&](std::size_t a, std::size_t b) { return (*pt_v)[a] > (*pt_v)[b]; });
    return (int)passing[rank];
}

// ----------------------------------------------------------
int AK8Analyzer::closestGenParticle(const std::vector<int>& candIdx,
                                    double eta, double phi) const {
    int    best  = -1;
    double drMin = std::numeric_limits<double>::max();
    for (int idx : candIdx) {
        double dr = deltaR(eta, phi,
                           (*genParticles_eta)[idx],
                           (*genParticles_phi)[idx]);
        if (dr < drMin) { drMin = dr; best = idx; }
    }
    return best;
}

// ----------------------------------------------------------
void AK8Analyzer::eventLoop(const EventSelector& sel) {
    if (!fChain) return;
    Long64_t nentries = fChain->GetEntriesFast();
    std::cout << "[AK8Analyzer] " << nentries << " entries"
              << "  HLT pT > " << sel.hltJetPtMin() << " GeV"
              << "  Gen pT > " << sel.genJetPtMin() << " GeV"
              << "  dRcut = "  << dRcut_ << std::endl;

    Long64_t nPassed = 0;
    for (Long64_t jentry = 0; jentry < nentries; ++jentry) {
        if (LoadTree(jentry) < 0) break;
        fChain->GetEntry(jentry);

        if (!sel.passEvent(this)) continue;
        ++nPassed;

        // --- kinematics (inclusive: every jet passing the cut) ---
        for (auto& col : kinCols_) {
            JetBranches b = getBranches(col.prefix());
            col.fillWithCut(sel, b.pt, b.eta, b.phi, b.mass);
        }

        // --- jet multiplicity (count of jets passing the cut, once per
        //     event per collection) ---
        for (auto& col : kinCols_) {
            JetBranches b = getBranches(col.prefix());
            col.fillMultiplicityWithCut(sel, b.pt);
        }

        // --- kinematics (leading / subleading jet only, ranked by pT
        //     among jets passing the cut) ---
        for (auto& col : leadCols_) {
            JetBranches b = getBranches(col.prefix());
            col.fillRankedWithCut(sel, b.pt, b.eta, b.phi, b.mass, 0);
        }
        for (auto& col : subleadCols_) {
            JetBranches b = getBranches(col.prefix());
            col.fillRankedWithCut(sel, b.pt, b.eta, b.phi, b.mass, 1);
        }

        // --- gen-matching (HLT -> Gen direction) ---
        // For each HLT jet passing the pT cut, find the closest gen jet by ΔR.
        // If the closest gen jet also passes the gen pT cut and ΔR < dRcut_,
        // the pair is considered matched.
        for (auto& mh : matchHistos_) {
            JetBranches hlt = getBranches(mh.prefix());
            if (!hlt.valid()) continue;

            int nMatched = 0;  // jets in this collection matched this event
            for (std::size_t i = 0; i < hlt.pt->size(); ++i) {
                if (!sel.passHLTJet(hlt.pt, i)) continue;

                int g = closestGenJet((*hlt.eta)[i], (*hlt.phi)[i]);
                if (g < 0) continue;

                // Apply gen pT cut on the matched gen jet candidate
                if (!sel.passGenJet(ak8GenJetsNoNu_pt, (std::size_t)g)) continue;

                // Fill dR_all (before dRcut)
                mh.fillPreMatch((*hlt.eta)[i], (*hlt.phi)[i],
                                (*ak8GenJetsNoNu_eta)[g], (*ak8GenJetsNoNu_phi)[g]);

                // Apply dRcut
                double dr = deltaR((*hlt.eta)[i], (*hlt.phi)[i],
                                   (*ak8GenJetsNoNu_eta)[g], (*ak8GenJetsNoNu_phi)[g]);
                if (dr >= dRcut_) continue;

                mh.fillPair((*hlt.pt)[i],   (*hlt.eta)[i],
                            (*hlt.phi)[i],  (*hlt.mass)[i],
                            (*ak8GenJetsNoNu_pt)[g],   (*ak8GenJetsNoNu_eta)[g],
                            (*ak8GenJetsNoNu_phi)[g],  (*ak8GenJetsNoNu_mass)[g]);
                ++nMatched;
            }
            // Gen-matched jet multiplicity for this collection, once per
            // event (filled even when 0, so the "no matched jet" bin shows
            // up too — same convention as JetCollection::fillMultiplicityWithCut).
            mh.fillMultiplicity(nMatched);
        }

        // --- gen-matching, restricted to the leading / subleading HLT jet
        //     of the event (same pT-rank definition as leadCols_/
        //     subleadCols_), instead of every jet passing the cut. Answers
        //     "is the leading/subleading jet itself gen-matched", as
        //     opposed to matchHistos_ above which pools every matched jet
        //     together regardless of rank. ---
        auto fillRankedMatch = [&](std::vector<MatchedJetHistos>& histos, std::size_t rank) {
            for (auto& mh : histos) {
                JetBranches hlt = getBranches(mh.prefix());
                if (!hlt.valid()) continue;

                int i = rankedJetIndex(sel, hlt.pt, rank);
                if (i < 0) continue;

                int g = closestGenJet((*hlt.eta)[i], (*hlt.phi)[i]);
                if (g < 0) continue;
                if (!sel.passGenJet(ak8GenJetsNoNu_pt, (std::size_t)g)) continue;

                mh.fillPreMatch((*hlt.eta)[i], (*hlt.phi)[i],
                                (*ak8GenJetsNoNu_eta)[g], (*ak8GenJetsNoNu_phi)[g]);

                double dr = deltaR((*hlt.eta)[i], (*hlt.phi)[i],
                                   (*ak8GenJetsNoNu_eta)[g], (*ak8GenJetsNoNu_phi)[g]);
                if (dr >= dRcut_) continue;

                mh.fillPair((*hlt.pt)[i],   (*hlt.eta)[i],
                            (*hlt.phi)[i],  (*hlt.mass)[i],
                            (*ak8GenJetsNoNu_pt)[g],   (*ak8GenJetsNoNu_eta)[g],
                            (*ak8GenJetsNoNu_phi)[g],  (*ak8GenJetsNoNu_mass)[g]);
            }
        };
        fillRankedMatch(leadMatchHistos_,    0);
        fillRankedMatch(subleadMatchHistos_, 1);

        // --- gen top/W finding (once per event) + inventory + matching ---
        // isLastCopy = bit 13 of GenStatusFlags (CMSSW std::bitset<15>).
        // We use isLastCopy rather than a specific `status` value because,
        // as confirmed on a TTbar validation event, the final top copy and
        // the final W copy don't share a common status code (top: 62,
        // W: 52 in that event) — isLastCopy is the flag actually designed
        // to mean "last copy of this particle in the generator history",
        // regardless of particle species.
        bool hasGenParticles = genParticles_pdgId && genParticles_statusFlags &&
                               genParticles_pt && genParticles_eta &&
                               genParticles_phi && genParticles_mass &&
                               genParticles_daughterIndices;
        if (hasGenParticles) {
            std::vector<int> topIdx, wIdx, zpIdx, higgsIdx;  // final t/tbar, W+/W-, Z', H (charge-agnostic)
            for (std::size_t i = 0; i < genParticles_pdgId->size(); ++i) {
                int          pdg   = (*genParticles_pdgId)[i];
                unsigned int flags = (*genParticles_statusFlags)[i];
                bool isLastCopy = (flags >> 13) & 1u;

                int apdg = std::abs(pdg);
                // Status-agnostic count: every copy of t/tbar/W+/W-/Z'/H in
                // genParticles, regardless of isLastCopy — simple sanity
                // check that these particles show up in the collection at
                // all (will naturally be higher than the last-copy count
                // below, since particles typically appear multiple times
                // through the shower history).
                if (apdg == 6)      genInventoryAllHisto_->Fill(pdg > 0 ? 1.5 : 2.5);
                else if (apdg == 24) genInventoryAllHisto_->Fill(pdg > 0 ? 3.5 : 4.5);
                else if (apdg == 32) genInventoryAllHisto_->Fill(5.5);
                else if (apdg == 25) genInventoryAllHisto_->Fill(6.5);

                if (!isLastCopy) continue;

                if (apdg == 6) {
                    topIdx.push_back((int)i);
                    genInventoryHisto_->Fill(pdg > 0 ? 1.5 : 2.5);       // t : tbar
                } else if (apdg == 24) {
                    wIdx.push_back((int)i);
                    genInventoryHisto_->Fill(pdg > 0 ? 3.5 : 4.5);       // W+ : W-
                } else if (apdg == 32) {
                    zpIdx.push_back((int)i);
                    genInventoryHisto_->Fill(5.5);                       // Z'
                } else if (apdg == 25) {
                    higgsIdx.push_back((int)i);
                    genInventoryHisto_->Fill(6.5);                       // H
                }
            }

            // Discovers what actually produces the Higgs (e.g. "X" in
            // XtoHH samples) by walking each first-copy Higgs's mother
            // chain — see src/GenParentFinder.h. Independent of
            // topIdx/wIdx/zpIdx/higgsIdx above (uses isFirstCopy, not
            // isLastCopy, and needs motherIndices rather than daughterIndices).
            if (genParticles_motherIndices) {
                higgsParentFinder_.fillEvent(*genParticles_pdgId, *genParticles_statusFlags,
                                             *genParticles_motherIndices);
            }

            // Truth kinematics (pt, rapidity, phi, Energy, mass) for every
            // final-copy top/tbar, W+/W-, Z' found — independent of any
            // AK8 jet, matching, or cut. TLorentzVector::SetPtEtaPhiM
            // correctly derives pz/E from (pt,eta,phi,mass) regardless of
            // mass (eta depends only on direction), so Rapidity()/E() come
            // out right even though the branch is pseudorapidity (eta),
            // not rapidity.
            auto fillGenTruth = [&](JetCollection& col, const std::vector<int>& idxs) {
                for (int g : idxs) {
                    TLorentzVector v;
                    v.SetPtEtaPhiM((*genParticles_pt)[g], (*genParticles_eta)[g],
                                   (*genParticles_phi)[g], (*genParticles_mass)[g]);
                    col.fill("pt",   v.Pt());
                    col.fill("y",    v.Rapidity());
                    col.fill("phi",  v.Phi());
                    col.fill("E",    v.E());
                    col.fill("mass", v.M());
                }
            };
            fillGenTruth(genTopCol_,   topIdx);
            fillGenTruth(genWCol_,     wIdx);
            fillGenTruth(genZpCol_,    zpIdx);
            fillGenTruth(genHiggsCol_, higgsIdx);

            // Z' decay-product inventory + Gen Tau kinematics (see
            // src/GenDecayFinder.h — confirms/records what the Z' decays
            // to, rather than assuming it from the sample name).
            zpDecayFinder_.fillEvent(*genParticles_pdgId, *genParticles_statusFlags,
                                     *genParticles_daughterIndices,
                                     *genParticles_pt, *genParticles_eta,
                                     *genParticles_phi, *genParticles_mass);

            // Higgs decay-product inventory + Gen b-from-H kinematics --
            // same pattern as zpDecayFinder_ above (see
            // src/AK8Analyzer.h's higgsDecayFinder_ comment for the
            // empirical decay-channel breakdown this was built to record).
            higgsDecayFinder_.fillEvent(*genParticles_pdgId, *genParticles_statusFlags,
                                        *genParticles_daughterIndices,
                                        *genParticles_pt, *genParticles_eta,
                                        *genParticles_phi, *genParticles_mass);

            // Top decay-product inventory + Gen W-from-t kinematics --
            // expected to land ~100% in the W+b / W-b-bar bins.
            topDecayFinder_.fillEvent(*genParticles_pdgId, *genParticles_statusFlags,
                                      *genParticles_daughterIndices,
                                      *genParticles_pt, *genParticles_eta,
                                      *genParticles_phi, *genParticles_mass);

            // Parton matching: HLT jet -> closest gen top/W/Z' (charge-
            // agnostic), for a given (histos, candidate indices, ΔR cut).
            // Shared by the topWDRcut_ (0.8, AK8 cone) working point and
            // the top02_/w02_ (dRcut_ = 0.2, same cone as gen-AK8-jet
            // matching) working point, so both can be compared. After a
            // match, also cross-checks whether the same HLT jet is ALSO
            // gen-AK8-jet matched (ΔR < dRcut_) — fills dR_genAK8_all/
            // dR_genAK8 plus, for the subset that's both matched,
            // hlt_pt_genAK8matched/hlt_mass_genAK8matched.
            auto doPartonMatching = [&](std::vector<MatchedJetHistos>& histos,
                                        const std::vector<int>&        candIdx,
                                        double                          matchDRcut) {
                if (candIdx.empty()) return;
                for (auto& mh : histos) {
                    JetBranches hlt = getBranches(mh.prefix());
                    if (!hlt.valid()) continue;
                    for (std::size_t i = 0; i < hlt.pt->size(); ++i) {
                        if (!sel.passHLTJet(hlt.pt, i)) continue;
                        int g = closestGenParticle(candIdx, (*hlt.eta)[i], (*hlt.phi)[i]);
                        if (g < 0) continue;

                        mh.fillPreMatch((*hlt.eta)[i], (*hlt.phi)[i],
                                        (*genParticles_eta)[g], (*genParticles_phi)[g]);

                        double dr = deltaR((*hlt.eta)[i], (*hlt.phi)[i],
                                           (*genParticles_eta)[g], (*genParticles_phi)[g]);
                        if (dr >= matchDRcut) continue;

                        mh.fillPair((*hlt.pt)[i],   (*hlt.eta)[i],
                                    (*hlt.phi)[i],  (*hlt.mass)[i],
                                    (*genParticles_pt)[g],   (*genParticles_eta)[g],
                                    (*genParticles_phi)[g],  (*genParticles_mass)[g]);

                        int gj = closestGenJet((*hlt.eta)[i], (*hlt.phi)[i]);
                        if (gj >= 0 && sel.passGenJet(ak8GenJetsNoNu_pt, (std::size_t)gj)) {
                            mh.fillGenAK8CrossMatch((*hlt.pt)[i],  (*hlt.mass)[i],
                                                    (*hlt.eta)[i], (*hlt.phi)[i],
                                                    (*ak8GenJetsNoNu_eta)[gj], (*ak8GenJetsNoNu_phi)[gj],
                                                    dRcut_);
                        }
                    }
                }
            };

            doPartonMatching(topMatchHistos_,   topIdx, topWDRcut_);  // 0.8 (AK8 cone)
            doPartonMatching(wMatchHistos_,     wIdx,   topWDRcut_);
            // Z' matching is exploratory — for a ZtoTT sample that's
            // actually Z'->tautau, a single AK8 jet isn't expected to
            // contain the whole Z' the way a boosted top/W would, so
            // don't assume this produces a clean peak.
            doPartonMatching(zpMatchHistos_,    zpIdx,  topWDRcut_);
            doPartonMatching(topMatchHistos02_, topIdx, dRcut_);       // 0.2 (gen-AK8 cone)
            doPartonMatching(wMatchHistos02_,   wIdx,   dRcut_);
            doPartonMatching(higgsMatchHistos_, higgsIdx, topWDRcut_); // 0.8 (AK8 cone)
        }
    }
    nEventsPassed_ = nPassed;
    std::cout << "[AK8Analyzer] Events passed: " << nPassed << " / " << nentries << std::endl;
}

// ----------------------------------------------------------
void AK8Analyzer::saveROOT(const std::string& rootOut, const EventSelector& sel) {
    TFile* fout = TFile::Open(rootOut.c_str(), "RECREATE");
    if (!fout || fout->IsZombie()) {
        std::cerr << "[AK8Analyzer] Cannot create ROOT file: " << rootOut << std::endl;
        return;
    }
    // kinematics/: 1D histos per collection, inclusive (every jet passing cut)
    TDirectory* dKin      = fout->mkdir("kinematics");
    // leadingKinematics/, subleadingKinematics/: same collections, but only
    // the leading / subleading (pT rank 0 / 1) jet per event
    TDirectory* dLead     = fout->mkdir("leadingKinematics");
    TDirectory* dSublead  = fout->mkdir("subleadingKinematics");
    // genMatching/: 1D and 2D histos per HLT collection
    TDirectory* dMatch    = fout->mkdir("genMatching");
    // leadMatching/, subleadMatching/: gen-AK8-jet matching restricted to
    // the leading / subleading HLT jet per event
    TDirectory* dLeadMatch    = fout->mkdir("leadMatching");
    TDirectory* dSubleadMatch = fout->mkdir("subleadMatching");
    // topMatching/, wMatching/, zpMatching/: gen top/W/Z' truth-matching
    // histos per HLT collection
    TDirectory* dTopMatch = fout->mkdir("topMatching");
    TDirectory* dWMatch   = fout->mkdir("wMatching");
    TDirectory* dZpMatch  = fout->mkdir("zpMatching");
    // topMatching02/, wMatching02/: same top/W matching, ΔR < dRcut_ (0.2)
    // instead of topWDRcut_ (0.8)
    TDirectory* dTopMatch02 = fout->mkdir("topMatching02");
    TDirectory* dWMatch02   = fout->mkdir("wMatching02");
    // higgsMatching/: gen Higgs (pdgId=25) truth-matching histos per HLT
    // collection, ΔR < topWDRcut_ (0.8) — same working point as top/W.
    TDirectory* dHiggsMatch = fout->mkdir("higgsMatching");

    for (auto& col : kinCols_)      col.writeHistos(dKin);       // includes njet
    for (auto& col : leadCols_)     col.writeHistos(dLead);
    for (auto& col : subleadCols_)  col.writeHistos(dSublead);
    for (auto& mh  : matchHistos_)        mh.writeHistos(dMatch);        // includes TH2F
    for (auto& mh  : leadMatchHistos_)    mh.writeHistos(dLeadMatch);
    for (auto& mh  : subleadMatchHistos_) mh.writeHistos(dSubleadMatch);
    for (auto& mh  : topMatchHistos_)  mh.writeHistos(dTopMatch);
    for (auto& mh  : wMatchHistos_)    mh.writeHistos(dWMatch);
    for (auto& mh  : zpMatchHistos_)   mh.writeHistos(dZpMatch);
    for (auto& mh  : topMatchHistos02_) mh.writeHistos(dTopMatch02);
    for (auto& mh  : wMatchHistos02_)   mh.writeHistos(dWMatch02);
    for (auto& mh  : higgsMatchHistos_) mh.writeHistos(dHiggsMatch);

    // Gen truth kinematics (pt/y/phi/E/mass for top/W/Z'/Higgs)
    TDirectory* dGenTruth = fout->mkdir("genTruth");
    genTopCol_.writeHistos(dGenTruth);
    genWCol_.writeHistos(dGenTruth);
    genZpCol_.writeHistos(dGenTruth);
    genHiggsCol_.writeHistos(dGenTruth);
    // Z' daughter inventory (top-level TH1F) + Gen Tau kinematics (into
    // the same genTruth/ directory as genTopCol_/genWCol_/genZpCol_).
    zpDecayFinder_.writeHistos(fout, dGenTruth);
    // Higgs daughter inventory (top-level TH1F) + Gen b-from-H kinematics.
    higgsDecayFinder_.writeHistos(fout, dGenTruth);
    // Top daughter inventory (top-level TH1F) + Gen W-from-t kinematics.
    topDecayFinder_.writeHistos(fout, dGenTruth);

    // Gen particle inventory (top-level, not per-collection)
    fout->cd();
    if (genInventoryHisto_)    genInventoryHisto_->Write();
    if (genInventoryAllHisto_) genInventoryAllHisto_->Write();
    // Discovers what actually produces the Higgs (top-level TH1F, e.g.
    // reveals "X"'s pdgId in an XtoHH sample) — see src/GenParentFinder.h.
    higgsParentFinder_.writeHistos(fout);

    // Run metadata, so AK8Plotter can label plots correctly without the
    // caller having to pass the cuts back in.
    TParameter<double>("hltJetPtMin",   sel.hltJetPtMin()).Write("hltJetPtMin");
    TParameter<double>("genJetPtMin",   sel.genJetPtMin()).Write("genJetPtMin");
    TParameter<double>("dRcut",         dRcut_).Write("dRcut");
    TParameter<double>("topWDRcut",     topWDRcut_).Write("topWDRcut");
    TParameter<double>("nEventsPassed", (double)nEventsPassed_).Write("nEventsPassed");

    fout->Close();
    std::cout << "[AK8Analyzer] Histograms written to: " << rootOut << std::endl;
}
