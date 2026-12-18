#include "AK8Plotter.h"
#include "Utils.h"

#include <TFile.h>
#include <TDirectory.h>
#include <TParameter.h>
#include <TStyle.h>
#include <TCanvas.h>
#include <TLegend.h>
#include <TLine.h>
#include <TPaveStats.h>
#include <TSystem.h>

#include <iostream>
#include <algorithm>

namespace {
// Creates `path` (and any missing parent directories) if it doesn't
// already exist. Returns the same path, so it can be used inline:
//   drawKinOverlay(def, ensureDir(outDir + "/kinematics/overlay"), ...);
std::string ensureDir(const std::string& path) {
    std::string cur;
    for (std::size_t i = 0; i <= path.size(); ++i) {
        if (i == path.size() || path[i] == '/') {
            if (!cur.empty() && gSystem->AccessPathName(cur.c_str()))
                gSystem->MakeDirectory(cur.c_str());
        }
        if (i < path.size()) cur += path[i];
    }
    return path;
}
}

bool AK8Plotter::run(const std::string& rootIn, const std::string& outDir) {
    setupStyle();
    defineKinematics();
    defineRankedKinematics();
    defineMultiplicity();
    defineMatching();
    defineRankedMatching();
    defineTopWMatching();
    defineTopWMatching02();
    defineZpMatching();
    defineHiggsMatching();
    defineGenTruthKinematics();
    defineZpDecayFinder();
    defineHiggsDecayFinder();
    defineTopDecayFinder();

    if (!loadFromFile(rootIn)) {
        std::cerr << "[AK8Plotter] Failed to load histograms from: " << rootIn << std::endl;
        return false;
    }

    // Category subdirectories, so hundreds of PDFs don't all land in one
    // flat folder. See README/summary for what's in each.
    const std::string dKinOverlay = ensureDir(outDir + "/kinematics/overlay");
    const std::string dKinSingles = ensureDir(outDir + "/kinematics/singles");
    const std::string dKinRanked  = ensureDir(outDir + "/kinematics/leading_subleading");
    const std::string dKinMult    = ensureDir(outDir + "/kinematics/multiplicity");
    const std::string dGenInv     = ensureDir(outDir + "/genParticles/inventory");
    const std::string dGenTop     = ensureDir(outDir + "/genParticles/truth/genTop");
    const std::string dGenW       = ensureDir(outDir + "/genParticles/truth/genW");
    const std::string dGenZp      = ensureDir(outDir + "/genParticles/truth/genZprime");
    const std::string dGenTau     = ensureDir(outDir + "/genParticles/truth/genTau");
    const std::string dGenBfromHiggs = ensureDir(outDir + "/genParticles/truth/genBfromHiggs");
    const std::string dGenWfromTop   = ensureDir(outDir + "/genParticles/truth/genWfromTop");
    const std::string dMatchGenAK8 = ensureDir(outDir + "/matching/genAK8");
    const std::string dMatchLead    = ensureDir(outDir + "/matching/genAK8_leading");
    const std::string dMatchSublead = ensureDir(outDir + "/matching/genAK8_subleading");
    const std::string dMatchTop    = ensureDir(outDir + "/matching/top");
    const std::string dMatchW      = ensureDir(outDir + "/matching/w");
    const std::string dMatchTop02  = ensureDir(outDir + "/matching/top02");
    const std::string dMatchW02    = ensureDir(outDir + "/matching/w02");
    const std::string dMatchZp     = ensureDir(outDir + "/matching/zp");
    const std::string dMatchHiggs  = ensureDir(outDir + "/matching/higgs");
    const std::string dGenHiggs    = ensureDir(outDir + "/genParticles/truth/genHiggs");

    // PDF: kinematics (inclusive)
    for (const auto& def : kinDefs_)
        drawKinOverlay(def, dKinOverlay, kinCols_, "", "AK8 Jets");
    for (auto& col : kinCols_)
        for (const auto& def : kinDefs_)
            drawKinSingle(def, col, dKinSingles);

    // PDF: kinematics (leading / subleading jet only)
    if (hasRankedKinematics_) {
        for (const auto& def : kinDefs_) {
            drawKinOverlay(def, dKinRanked, leadCols_,    "leading",    "AK8 Jets (Leading)");
            drawKinOverlay(def, dKinRanked, subleadCols_, "subleading", "AK8 Jets (Subleading)");
        }
    }

    // PDF: jet multiplicity
    if (hasMultiplicity_) {
        for (const auto& def : multDefs_)
            drawKinOverlay(def, dKinMult, kinCols_, "multiplicity", "AK8 Jet Multiplicity");
    }

    // PDF: gen particle inventory (t/tbar/W+/W-/Z' counts)
    if (hasGenInventory_)
        drawGenInventory(genInventoryHisto_, dGenInv, "genParticleInventory", "Truth Particle Yield");
    // PDF: same categories, but every copy regardless of isLastCopy status
    // flag — simple sanity check that top/W/Z' show up in genParticles at
    // all, independent of the status-flag logic used for the plot above.
    if (hasGenInventoryAll_)
        drawGenInventory(genInventoryAllHisto_, dGenInv, "genParticleInventoryAllStatus",
                         "Truth Particle Count (All Status)");
    // PDF: Z' daughter breakdown — which species the Z' actually decays
    // to, and how often (with an "Other" catch-all as a sanity check).
    if (hasZpDecay_)
        drawGenInventory(zpDecayFinder_.inventoryHisto(), dGenInv, "genDecayInventory_Zprime",
                         "Z' Decay Products");
    // PDF: Higgs daughter breakdown (see src/AK8Analyzer.h's
    // higgsDecayFinder_ comment — a quasi-democratic mix of quark/lepton/
    // gluon pairs, not the realistic SM branching ratio).
    if (hasHiggsDecay_)
        drawGenInventory(higgsDecayFinder_.inventoryHisto(), dGenInv, "genDecayInventory_Higgs",
                         "Higgs Decay Products");
    // PDF: Top daughter breakdown — expected to land ~100% in W+b/W-bbar.
    if (hasTopDecay_)
        drawGenInventory(topDecayFinder_.inventoryHisto(), dGenInv, "genDecayInventory_Top",
                         "Top Decay Products");
    // PDF: what actually produces the Higgs (e.g. reveals "X"'s pdgId in
    // an XtoHH sample) — see src/GenParentFinder.h. Bin labels are
    // whatever pdgIds were discovered at run time, not declared up front.
    if (hasHiggsParentInventory_)
        drawGenInventory(higgsParentFinder_.inventoryHisto(), dGenInv, "genParentInventory_Higgs",
                         "Higgs Production Parent");

    // PDF: gen truth kinematics (pt/y/phi/E/mass for top/W/Z'), before any
    // AK8 jet matching — these are truth-level distributions on their own.
    if (hasGenTruth_) {
        for (const auto& def : genTopDefs_) drawKinSingle(def, genTopCol_, dGenTop, "");
        for (const auto& def : genWDefs_)   drawKinSingle(def, genWCol_,   dGenW,   "");
        for (const auto& def : genZpDefs_)  drawKinSingle(def, genZpCol_,  dGenZp,  "");
        for (const auto& def : genHiggsDefs_) drawKinSingle(def, genHiggsCol_, dGenHiggs, "");
    }
    // PDF: Gen Tau kinematics (Z' decay products) — pt/y/phi/E/mass for
    // the tau daughters found by zpDecayFinder_.
    if (hasZpDecay_)
        for (const auto& def : genTauDefs_)
            drawKinSingle(def, zpDecayFinder_.daughterKinematics(), dGenTau, "");
    // PDF: Gen b-from-Higgs kinematics (Higgs decay products, |pdgId|==5).
    if (hasHiggsDecay_)
        for (const auto& def : genBfromHiggsDefs_)
            drawKinSingle(def, higgsDecayFinder_.daughterKinematics(), dGenBfromHiggs, "");
    // PDF: Gen W-from-top kinematics (top decay products, |pdgId|==24).
    if (hasTopDecay_)
        for (const auto& def : genWfromTopDefs_)
            drawKinSingle(def, topDecayFinder_.daughterKinematics(), dGenWfromTop, "");

    // PDF: gen-AK8-jet matching (original)
    drawDRPlots(matchHistos_, dMatchGenAK8, dRcut_, "", "");
    for (const std::string& key : {"hlt_pt", "hlt_mass", "gen_pt", "gen_mass"}) {
        draw1DMatchOverlay(key, matchHistos_, dMatchGenAK8, "", "Gen-matched AK8 Jets");
        for (auto& mh : matchHistos_) drawMatchSingle(key, mh, dMatchGenAK8, "", " (Gen-matched)");
    }
    // Gen-matched jet multiplicity: how many jets per collection ended up
    // gen-matched in the event (as opposed to kinematics/multiplicity's
    // "njet", which counts every jet passing the pT cut regardless of
    // matching).
    draw1DMatchOverlay("n_matched", matchHistos_, dMatchGenAK8, "", "Gen-matched Jet Multiplicity");
    for (auto& mh : matchHistos_)
        drawMatchSingle("n_matched", mh, dMatchGenAK8, "", " (Gen-matched Multiplicity)");
    for (auto& mh : matchHistos_)
        for (const std::string& key : {"hlt_mass_vs_hlt_pt",
                                       "hlt_mass_vs_gen_pt",
                                       "pt_response_vs_gen_pt",
                                       "mass_response_vs_gen_pt"})
            draw2D(key, mh, dMatchGenAK8, "", "gen-matched");

    // PDF: gen-AK8-jet matching, restricted to the leading / subleading
    // HLT jet of each event (as opposed to matchHistos_ above, which pools
    // every matched jet in the event together regardless of rank).
    if (hasRankedMatching_) {
        drawDRPlots(leadMatchHistos_,    dMatchLead,    dRcut_, "lead",    " (Leading, gen-matched)");
        drawDRPlots(subleadMatchHistos_, dMatchSublead, dRcut_, "sublead", " (Subleading, gen-matched)");
        for (const std::string& key : {"hlt_pt", "hlt_mass", "gen_pt", "gen_mass"}) {
            draw1DMatchOverlay(key, leadMatchHistos_,    dMatchLead,    "lead",    "Gen-matched Leading AK8 Jets");
            draw1DMatchOverlay(key, subleadMatchHistos_, dMatchSublead, "sublead", "Gen-matched Subleading AK8 Jets");
            for (auto& mh : leadMatchHistos_)    drawMatchSingle(key, mh, dMatchLead,    "lead",    " (Leading, gen-matched)");
            for (auto& mh : subleadMatchHistos_) drawMatchSingle(key, mh, dMatchSublead, "sublead", " (Subleading, gen-matched)");
        }
        for (auto& mh : leadMatchHistos_)
            for (const std::string& key : {"hlt_mass_vs_hlt_pt",
                                           "hlt_mass_vs_gen_pt",
                                           "pt_response_vs_gen_pt",
                                           "mass_response_vs_gen_pt"})
                draw2D(key, mh, dMatchLead, "lead", "leading, gen-matched");
        for (auto& mh : subleadMatchHistos_)
            for (const std::string& key : {"hlt_mass_vs_hlt_pt",
                                           "hlt_mass_vs_gen_pt",
                                           "pt_response_vs_gen_pt",
                                           "mass_response_vs_gen_pt"})
                draw2D(key, mh, dMatchSublead, "sublead", "subleading, gen-matched");
    }

    // PDF: gen top/W truth matching
    if (hasTopWMatching_) {
        drawDRPlots(topMatchHistos_, dMatchTop, topWDRcut_, "top", " (Top-matched)");
        drawDRPlots(wMatchHistos_,   dMatchW,   topWDRcut_, "w",   " (W-matched)");
        // Cross-check: of the jets matched to gen top/W, how many are ALSO
        // gen-AK8-jet matched?
        drawDRPlots(topMatchHistos_, dMatchTop, dRcut_, "top", " (Top-matched, vs Gen AK8)",
                   "dR_genAK8_all", "dR_genAK8", "genAK8dR");
        drawDRPlots(wMatchHistos_,   dMatchW,   dRcut_, "w",   " (W-matched, vs Gen AK8)",
                   "dR_genAK8_all", "dR_genAK8", "genAK8dR");
        for (const std::string& key : {"hlt_pt", "hlt_mass", "gen_pt", "gen_mass"}) {
            draw1DMatchOverlay(key, topMatchHistos_, dMatchTop, "top", "Top-matched AK8 Jets");
            draw1DMatchOverlay(key, wMatchHistos_,   dMatchW,   "w",   "W-matched AK8 Jets");
            for (auto& mh : topMatchHistos_) drawMatchSingle(key, mh, dMatchTop, "top", " (Top-matched)");
            for (auto& mh : wMatchHistos_)   drawMatchSingle(key, mh, dMatchW,   "w",   " (W-matched)");
        }
        // Kinematics of the subset that's both top/W-matched AND also
        // gen-AK8-jet matched (not just the ΔR/fraction check above).
        for (const std::string& key : {"hlt_pt_genAK8matched", "hlt_mass_genAK8matched"}) {
            draw1DMatchOverlay(key, topMatchHistos_, dMatchTop, "top", "Top-matched, also Gen AK8-matched");
            draw1DMatchOverlay(key, wMatchHistos_,   dMatchW,   "w",   "W-matched, also Gen AK8-matched");
            for (auto& mh : topMatchHistos_) drawMatchSingle(key, mh, dMatchTop, "top", " (Top-matched, also Gen AK8-matched)");
            for (auto& mh : wMatchHistos_)   drawMatchSingle(key, mh, dMatchW,   "w",   " (W-matched, also Gen AK8-matched)");
        }
        for (auto& mh : topMatchHistos_)
            for (const std::string& key : {"hlt_mass_vs_hlt_pt",
                                           "hlt_mass_vs_gen_pt",
                                           "pt_response_vs_gen_pt",
                                           "mass_response_vs_gen_pt"})
                draw2D(key, mh, dMatchTop, "top", "top-matched");
        for (auto& mh : wMatchHistos_)
            for (const std::string& key : {"hlt_mass_vs_hlt_pt",
                                           "hlt_mass_vs_gen_pt",
                                           "pt_response_vs_gen_pt",
                                           "mass_response_vs_gen_pt"})
                draw2D(key, mh, dMatchW, "w", "W-matched");
    }

    // PDF: gen top/W truth matching, ΔR < dRcut_ (0.2) working point —
    // same content as the topWDRcut_ (0.8) block above, for comparison.
    if (hasTopWMatching02_) {
        drawDRPlots(topMatchHistos02_, dMatchTop02, dRcut_, "top02", " (Top-matched, #DeltaR<0.2)");
        drawDRPlots(wMatchHistos02_,   dMatchW02,   dRcut_, "w02",   " (W-matched, #DeltaR<0.2)");
        drawDRPlots(topMatchHistos02_, dMatchTop02, dRcut_, "top02", " (Top-matched, vs Gen AK8)",
                   "dR_genAK8_all", "dR_genAK8", "genAK8dR");
        drawDRPlots(wMatchHistos02_,   dMatchW02,   dRcut_, "w02",   " (W-matched, vs Gen AK8)",
                   "dR_genAK8_all", "dR_genAK8", "genAK8dR");
        for (const std::string& key : {"hlt_pt", "hlt_mass", "gen_pt", "gen_mass"}) {
            draw1DMatchOverlay(key, topMatchHistos02_, dMatchTop02, "top02", "Top-matched AK8 Jets (#DeltaR<0.2)");
            draw1DMatchOverlay(key, wMatchHistos02_,   dMatchW02,   "w02",   "W-matched AK8 Jets (#DeltaR<0.2)");
            for (auto& mh : topMatchHistos02_) drawMatchSingle(key, mh, dMatchTop02, "top02", " (Top-matched, #DeltaR<0.2)");
            for (auto& mh : wMatchHistos02_)   drawMatchSingle(key, mh, dMatchW02,   "w02",   " (W-matched, #DeltaR<0.2)");
        }
        for (const std::string& key : {"hlt_pt_genAK8matched", "hlt_mass_genAK8matched"}) {
            draw1DMatchOverlay(key, topMatchHistos02_, dMatchTop02, "top02", "Top-matched (#DeltaR<0.2), also Gen AK8-matched");
            draw1DMatchOverlay(key, wMatchHistos02_,   dMatchW02,   "w02",   "W-matched (#DeltaR<0.2), also Gen AK8-matched");
            for (auto& mh : topMatchHistos02_) drawMatchSingle(key, mh, dMatchTop02, "top02", " (Top-matched, #DeltaR<0.2, also Gen AK8-matched)");
            for (auto& mh : wMatchHistos02_)   drawMatchSingle(key, mh, dMatchW02,   "w02",   " (W-matched, #DeltaR<0.2, also Gen AK8-matched)");
        }
        for (auto& mh : topMatchHistos02_)
            for (const std::string& key : {"hlt_mass_vs_hlt_pt",
                                           "hlt_mass_vs_gen_pt",
                                           "pt_response_vs_gen_pt",
                                           "mass_response_vs_gen_pt"})
                draw2D(key, mh, dMatchTop02, "top02", "top-matched, #DeltaR<0.2");
        for (auto& mh : wMatchHistos02_)
            for (const std::string& key : {"hlt_mass_vs_hlt_pt",
                                           "hlt_mass_vs_gen_pt",
                                           "pt_response_vs_gen_pt",
                                           "mass_response_vs_gen_pt"})
                draw2D(key, mh, dMatchW02, "w02", "W-matched, #DeltaR<0.2");
    }

    // PDF: gen Z' truth matching (exploratory — see zpMatchHistos_ comment
    // in AK8Analyzer.h for why this may not show a clean peak)
    if (hasZpMatching_) {
        drawDRPlots(zpMatchHistos_, dMatchZp, topWDRcut_, "zp", " (Z'-matched)");
        drawDRPlots(zpMatchHistos_, dMatchZp, dRcut_, "zp", " (Z'-matched, vs Gen AK8)",
                   "dR_genAK8_all", "dR_genAK8", "genAK8dR");
        for (const std::string& key : {"hlt_pt", "hlt_mass", "gen_pt", "gen_mass"}) {
            draw1DMatchOverlay(key, zpMatchHistos_, dMatchZp, "zp", "Z'-matched AK8 Jets");
            for (auto& mh : zpMatchHistos_) drawMatchSingle(key, mh, dMatchZp, "zp", " (Z'-matched)");
        }
        for (const std::string& key : {"hlt_pt_genAK8matched", "hlt_mass_genAK8matched"}) {
            draw1DMatchOverlay(key, zpMatchHistos_, dMatchZp, "zp", "Z'-matched, also Gen AK8-matched");
            for (auto& mh : zpMatchHistos_) drawMatchSingle(key, mh, dMatchZp, "zp", " (Z'-matched, also Gen AK8-matched)");
        }
        for (auto& mh : zpMatchHistos_)
            for (const std::string& key : {"hlt_mass_vs_hlt_pt",
                                           "hlt_mass_vs_gen_pt",
                                           "pt_response_vs_gen_pt",
                                           "mass_response_vs_gen_pt"})
                draw2D(key, mh, dMatchZp, "zp", "Z'-matched");
    }

    // PDF: gen Higgs truth matching (added for XtoHH_MX500to1000 -- see
    // src/GenParentFinder.h for what actually produces the Higgs there)
    if (hasHiggsMatching_) {
        drawDRPlots(higgsMatchHistos_, dMatchHiggs, topWDRcut_, "higgs", " (Higgs-matched)");
        // Cross-check: of the jets matched to gen Higgs, how many are ALSO
        // gen-AK8-jet matched?
        drawDRPlots(higgsMatchHistos_, dMatchHiggs, dRcut_, "higgs", " (Higgs-matched, vs Gen AK8)",
                   "dR_genAK8_all", "dR_genAK8", "genAK8dR");
        for (const std::string& key : {"hlt_pt", "hlt_mass", "gen_pt", "gen_mass"}) {
            draw1DMatchOverlay(key, higgsMatchHistos_, dMatchHiggs, "higgs", "Higgs-matched AK8 Jets");
            for (auto& mh : higgsMatchHistos_) drawMatchSingle(key, mh, dMatchHiggs, "higgs", " (Higgs-matched)");
        }
        for (const std::string& key : {"hlt_pt_genAK8matched", "hlt_mass_genAK8matched"}) {
            draw1DMatchOverlay(key, higgsMatchHistos_, dMatchHiggs, "higgs", "Higgs-matched, also Gen AK8-matched");
            for (auto& mh : higgsMatchHistos_) drawMatchSingle(key, mh, dMatchHiggs, "higgs", " (Higgs-matched, also Gen AK8-matched)");
        }
        for (auto& mh : higgsMatchHistos_)
            for (const std::string& key : {"hlt_mass_vs_hlt_pt",
                                           "hlt_mass_vs_gen_pt",
                                           "pt_response_vs_gen_pt",
                                           "mass_response_vs_gen_pt"})
                draw2D(key, mh, dMatchHiggs, "higgs", "Higgs-matched");
    }

    std::cout << "[AK8Plotter] Done. Input <- " << rootIn
              << "  PDFs -> " << outDir << std::endl;
    return true;
}

// ----------------------------------------------------------
void AK8Plotter::setupStyle() {
    gStyle->SetOptStat(0);
    gStyle->SetOptTitle(0);
    gStyle->SetPadTickX(1);
    gStyle->SetPadTickY(1);
    gStyle->SetPalette(kBird);
}

// ----------------------------------------------------------
void AK8Plotter::placeStatsBox(TCanvas& c, TH1* h,
                               double x1, double y1, double x2, double y2) {
    c.Update();  // forces Paint(), which is what actually creates/attaches
                 // the TPaveStats to h's function list
    if (auto* st = dynamic_cast<TPaveStats*>(h->FindObject("stats"))) {
        st->SetX1NDC(x1); st->SetX2NDC(x2);
        st->SetY1NDC(y1); st->SetY2NDC(y2);
    }
}

namespace {
// Must stay in sync with AK8Analyzer's copy of this list
// (src/AK8Analyzer.cpp, makeKinCollections()).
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
void AK8Plotter::defineKinematics() {
    kinDefs_ = defaultKinDefs();
    kinCols_ = makeKinCollections();
}

// ----------------------------------------------------------
void AK8Plotter::defineRankedKinematics() {
    leadCols_    = makeKinCollections();
    subleadCols_ = makeKinCollections();
}

// ----------------------------------------------------------
void AK8Plotter::defineMultiplicity() {
    multDefs_ = { { "njet", "AK8 Jet Multiplicity", 15, -0.5, 14.5 } };
}

// ----------------------------------------------------------
void AK8Plotter::defineMatching() {
    // Must match the collections AK8Analyzer::bookMatching() writes.
    matchHistos_.emplace_back("PF",              "hltAK8PFJets",               kRed+1    );
    matchHistos_.emplace_back("PUPPI",           "hltAK8PFPuppiJets",          kBlue+1   );
    matchHistos_.emplace_back("PUPPI Corrected", "hltAK8PFPuppiJetsCorrected", kGreen+2  );
    matchHistos_.emplace_back("CHS",              "hltAK8PFCHSJets",           kOrange+1 );
    matchHistos_.emplace_back("CHS Corrected",    "hltAK8PFCHSJetsCorrected",  kMagenta+1);
    matchHistos_.emplace_back("SoftDrop",         "hltAK8PFPuppiSoftDropJets",    kCyan+1,  1);
    matchHistos_.emplace_back("SoftDrop SubJets", "hltAK8PFPuppiSoftDropSubJets", kSpring+9,1);
}

// ----------------------------------------------------------
void AK8Plotter::defineRankedMatching() {
    // Must stay in sync with AK8Analyzer::bookRankedMatching().
    leadMatchHistos_.emplace_back("PF",              "hltAK8PFJets",               kRed+1,    1, "Gen Jet", "Gen", "lead");
    leadMatchHistos_.emplace_back("PUPPI",           "hltAK8PFPuppiJets",          kBlue+1,   1, "Gen Jet", "Gen", "lead");
    leadMatchHistos_.emplace_back("PUPPI Corrected", "hltAK8PFPuppiJetsCorrected", kGreen+2,  1, "Gen Jet", "Gen", "lead");
    leadMatchHistos_.emplace_back("CHS",             "hltAK8PFCHSJets",            kOrange+1, 1, "Gen Jet", "Gen", "lead");
    leadMatchHistos_.emplace_back("CHS Corrected",   "hltAK8PFCHSJetsCorrected",   kMagenta+1,1, "Gen Jet", "Gen", "lead");
    leadMatchHistos_.emplace_back("SoftDrop",        "hltAK8PFPuppiSoftDropJets",    kCyan+1,  1, "Gen Jet", "Gen", "lead");
    leadMatchHistos_.emplace_back("SoftDrop SubJets","hltAK8PFPuppiSoftDropSubJets", kSpring+9,1, "Gen Jet", "Gen", "lead");

    subleadMatchHistos_.emplace_back("PF",              "hltAK8PFJets",               kRed+1,    1, "Gen Jet", "Gen", "sublead");
    subleadMatchHistos_.emplace_back("PUPPI",           "hltAK8PFPuppiJets",          kBlue+1,   1, "Gen Jet", "Gen", "sublead");
    subleadMatchHistos_.emplace_back("PUPPI Corrected", "hltAK8PFPuppiJetsCorrected", kGreen+2,  1, "Gen Jet", "Gen", "sublead");
    subleadMatchHistos_.emplace_back("CHS",             "hltAK8PFCHSJets",            kOrange+1, 1, "Gen Jet", "Gen", "sublead");
    subleadMatchHistos_.emplace_back("CHS Corrected",   "hltAK8PFCHSJetsCorrected",   kMagenta+1,1, "Gen Jet", "Gen", "sublead");
    subleadMatchHistos_.emplace_back("SoftDrop",        "hltAK8PFPuppiSoftDropJets",    kCyan+1,  1, "Gen Jet", "Gen", "sublead");
    subleadMatchHistos_.emplace_back("SoftDrop SubJets","hltAK8PFPuppiSoftDropSubJets", kSpring+9,1, "Gen Jet", "Gen", "sublead");
}

// ----------------------------------------------------------
void AK8Plotter::defineTopWMatching() {
    // Must stay in sync with AK8Analyzer::bookTopWMatching().
    topMatchHistos_.emplace_back("PF",              "hltAK8PFJets",               kRed+1,    1, "Gen Top", "Top", "top");
    topMatchHistos_.emplace_back("PUPPI",           "hltAK8PFPuppiJets",          kBlue+1,   1, "Gen Top", "Top", "top");
    topMatchHistos_.emplace_back("PUPPI Corrected", "hltAK8PFPuppiJetsCorrected", kGreen+2,  1, "Gen Top", "Top", "top");
    topMatchHistos_.emplace_back("CHS",             "hltAK8PFCHSJets",            kOrange+1, 1, "Gen Top", "Top", "top");
    topMatchHistos_.emplace_back("CHS Corrected",   "hltAK8PFCHSJetsCorrected",   kMagenta+1,1, "Gen Top", "Top", "top");
    topMatchHistos_.emplace_back("SoftDrop",        "hltAK8PFPuppiSoftDropJets",    kCyan+1,  1, "Gen Top", "Top", "top");
    topMatchHistos_.emplace_back("SoftDrop SubJets","hltAK8PFPuppiSoftDropSubJets", kSpring+9,1, "Gen Top", "Top", "top");

    wMatchHistos_.emplace_back("PF",              "hltAK8PFJets",               kRed+1,    1, "Gen W", "W", "w");
    wMatchHistos_.emplace_back("PUPPI",           "hltAK8PFPuppiJets",          kBlue+1,   1, "Gen W", "W", "w");
    wMatchHistos_.emplace_back("PUPPI Corrected", "hltAK8PFPuppiJetsCorrected", kGreen+2,  1, "Gen W", "W", "w");
    wMatchHistos_.emplace_back("CHS",             "hltAK8PFCHSJets",            kOrange+1, 1, "Gen W", "W", "w");
    wMatchHistos_.emplace_back("CHS Corrected",   "hltAK8PFCHSJetsCorrected",   kMagenta+1,1, "Gen W", "W", "w");
    wMatchHistos_.emplace_back("SoftDrop",        "hltAK8PFPuppiSoftDropJets",    kCyan+1,  1, "Gen W", "W", "w");
    wMatchHistos_.emplace_back("SoftDrop SubJets","hltAK8PFPuppiSoftDropSubJets", kSpring+9,1, "Gen W", "W", "w");
}

// ----------------------------------------------------------
void AK8Plotter::defineTopWMatching02() {
    // Must stay in sync with AK8Analyzer::bookTopWMatching02().
    topMatchHistos02_.emplace_back("PF",              "hltAK8PFJets",               kRed+1,    1, "Gen Top", "Top", "top02");
    topMatchHistos02_.emplace_back("PUPPI",           "hltAK8PFPuppiJets",          kBlue+1,   1, "Gen Top", "Top", "top02");
    topMatchHistos02_.emplace_back("PUPPI Corrected", "hltAK8PFPuppiJetsCorrected", kGreen+2,  1, "Gen Top", "Top", "top02");
    topMatchHistos02_.emplace_back("CHS",             "hltAK8PFCHSJets",            kOrange+1, 1, "Gen Top", "Top", "top02");
    topMatchHistos02_.emplace_back("CHS Corrected",   "hltAK8PFCHSJetsCorrected",   kMagenta+1,1, "Gen Top", "Top", "top02");
    topMatchHistos02_.emplace_back("SoftDrop",        "hltAK8PFPuppiSoftDropJets",    kCyan+1,  1, "Gen Top", "Top", "top02");
    topMatchHistos02_.emplace_back("SoftDrop SubJets","hltAK8PFPuppiSoftDropSubJets", kSpring+9,1, "Gen Top", "Top", "top02");

    wMatchHistos02_.emplace_back("PF",              "hltAK8PFJets",               kRed+1,    1, "Gen W", "W", "w02");
    wMatchHistos02_.emplace_back("PUPPI",           "hltAK8PFPuppiJets",          kBlue+1,   1, "Gen W", "W", "w02");
    wMatchHistos02_.emplace_back("PUPPI Corrected", "hltAK8PFPuppiJetsCorrected", kGreen+2,  1, "Gen W", "W", "w02");
    wMatchHistos02_.emplace_back("CHS",             "hltAK8PFCHSJets",            kOrange+1, 1, "Gen W", "W", "w02");
    wMatchHistos02_.emplace_back("CHS Corrected",   "hltAK8PFCHSJetsCorrected",   kMagenta+1,1, "Gen W", "W", "w02");
    wMatchHistos02_.emplace_back("SoftDrop",        "hltAK8PFPuppiSoftDropJets",    kCyan+1,  1, "Gen W", "W", "w02");
    wMatchHistos02_.emplace_back("SoftDrop SubJets","hltAK8PFPuppiSoftDropSubJets", kSpring+9,1, "Gen W", "W", "w02");
}

// ----------------------------------------------------------
void AK8Plotter::defineZpMatching() {
    // Must stay in sync with AK8Analyzer::bookZpMatching().
    zpMatchHistos_.emplace_back("PF",              "hltAK8PFJets",               kRed+1,    1, "Gen Z'", "Z'", "zp");
    zpMatchHistos_.emplace_back("PUPPI",           "hltAK8PFPuppiJets",          kBlue+1,   1, "Gen Z'", "Z'", "zp");
    zpMatchHistos_.emplace_back("PUPPI Corrected", "hltAK8PFPuppiJetsCorrected", kGreen+2,  1, "Gen Z'", "Z'", "zp");
    zpMatchHistos_.emplace_back("CHS",             "hltAK8PFCHSJets",            kOrange+1, 1, "Gen Z'", "Z'", "zp");
    zpMatchHistos_.emplace_back("CHS Corrected",   "hltAK8PFCHSJetsCorrected",   kMagenta+1,1, "Gen Z'", "Z'", "zp");
    zpMatchHistos_.emplace_back("SoftDrop",        "hltAK8PFPuppiSoftDropJets",    kCyan+1,  1, "Gen Z'", "Z'", "zp");
    zpMatchHistos_.emplace_back("SoftDrop SubJets","hltAK8PFPuppiSoftDropSubJets", kSpring+9,1, "Gen Z'", "Z'", "zp");
}

// ----------------------------------------------------------
void AK8Plotter::defineHiggsMatching() {
    // Must stay in sync with AK8Analyzer::bookHiggsMatching().
    higgsMatchHistos_.emplace_back("PF",              "hltAK8PFJets",               kRed+1,    1, "Gen Higgs", "Higgs", "higgs");
    higgsMatchHistos_.emplace_back("PUPPI",           "hltAK8PFPuppiJets",          kBlue+1,   1, "Gen Higgs", "Higgs", "higgs");
    higgsMatchHistos_.emplace_back("PUPPI Corrected", "hltAK8PFPuppiJetsCorrected", kGreen+2,  1, "Gen Higgs", "Higgs", "higgs");
    higgsMatchHistos_.emplace_back("CHS",             "hltAK8PFCHSJets",            kOrange+1, 1, "Gen Higgs", "Higgs", "higgs");
    higgsMatchHistos_.emplace_back("CHS Corrected",   "hltAK8PFCHSJetsCorrected",   kMagenta+1,1, "Gen Higgs", "Higgs", "higgs");
    higgsMatchHistos_.emplace_back("SoftDrop",        "hltAK8PFPuppiSoftDropJets",    kCyan+1,  1, "Gen Higgs", "Higgs", "higgs");
    higgsMatchHistos_.emplace_back("SoftDrop SubJets","hltAK8PFPuppiSoftDropSubJets", kSpring+9,1, "Gen Higgs", "Higgs", "higgs");
}

// ----------------------------------------------------------
void AK8Plotter::defineGenTruthKinematics() {
    // Must stay in sync with AK8Analyzer::bookGenTruthKinematics().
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
    // Must stay in sync with AK8Analyzer.cpp's genHiggsDefs_ (0-300 GeV to
    // show the full M_H = 20-250 GeV scan for this sample, not a single
    // ~125 GeV resonance).
    genHiggsDefs_ = {
        { "pt",   "p_{T} [GeV]",   100,    0., 2000. },
        { "y",    "Rapidity y",     60,   -6.,    6. },
        { "phi",  "#phi [rad]",     64,  -3.2,   3.2 },
        { "E",    "Energy [GeV]",  100,    0., 2000. },
        { "mass", "Mass [GeV]",    100,    0.,  300. },
    };
}

// ----------------------------------------------------------
void AK8Plotter::defineZpDecayFinder() {
    // Must stay in sync with AK8Analyzer::bookZpDecayFinder().
    genTauDefs_ = {
        { "pt",   "p_{T} [GeV]",   100,   0., 1000. },
        { "y",    "Rapidity y",     60,  -6.,    6. },
        { "phi",  "#phi [rad]",     64, -3.2,   3.2 },
        { "E",    "Energy [GeV]",  100,   0., 1500. },
        { "mass", "Mass [GeV]",    100,   0.,    5. },
    };
}

// ----------------------------------------------------------
void AK8Plotter::defineHiggsDecayFinder() {
    // Must stay in sync with AK8Analyzer::bookHiggsDecayFinder().
    genBfromHiggsDefs_ = {
        { "pt",   "p_{T} [GeV]",   100,   0., 1000. },
        { "y",    "Rapidity y",     60,  -6.,    6. },
        { "phi",  "#phi [rad]",     64, -3.2,   3.2 },
        { "E",    "Energy [GeV]",  100,   0., 1500. },
        { "mass", "Mass [GeV]",    100,   0.,   10. },
    };
}

// ----------------------------------------------------------
void AK8Plotter::defineTopDecayFinder() {
    // Must stay in sync with AK8Analyzer::bookTopDecayFinder().
    genWfromTopDefs_ = {
        { "pt",   "p_{T} [GeV]",   100,    0., 2000. },
        { "y",    "Rapidity y",     60,   -6.,    6. },
        { "phi",  "#phi [rad]",     64,  -3.2,   3.2 },
        { "E",    "Energy [GeV]",  100,    0., 2000. },
        { "mass", "Mass [GeV]",    100,   60.,  100. },
    };
}

// ----------------------------------------------------------
bool AK8Plotter::loadFromFile(const std::string& rootIn) {
    TFile* fin = TFile::Open(rootIn.c_str(), "READ");
    if (!fin || fin->IsZombie()) {
        std::cerr << "[AK8Plotter] Cannot open ROOT file: " << rootIn << std::endl;
        return false;
    }

    // Run metadata (optional — falls back to member defaults if a ROOT
    // file predates AK8Analyzer writing these out).
    if (auto* p = dynamic_cast<TParameter<double>*>(fin->Get("hltJetPtMin")))
        hltJetPtMin_ = p->GetVal();
    if (auto* p = dynamic_cast<TParameter<double>*>(fin->Get("genJetPtMin")))
        genJetPtMin_ = p->GetVal();
    if (auto* p = dynamic_cast<TParameter<double>*>(fin->Get("dRcut")))
        dRcut_ = p->GetVal();
    if (auto* p = dynamic_cast<TParameter<double>*>(fin->Get("topWDRcut")))
        topWDRcut_ = p->GetVal();
    if (auto* p = dynamic_cast<TParameter<double>*>(fin->Get("nEventsPassed")))
        nEventsPassed_ = p->GetVal();

    TDirectory* dKin      = fin->GetDirectory("kinematics");
    TDirectory* dLead     = fin->GetDirectory("leadingKinematics");
    TDirectory* dSublead  = fin->GetDirectory("subleadingKinematics");
    TDirectory* dMatch    = fin->GetDirectory("genMatching");
    TDirectory* dLeadMatch    = fin->GetDirectory("leadMatching");
    TDirectory* dSubleadMatch = fin->GetDirectory("subleadMatching");
    TDirectory* dTopMatch = fin->GetDirectory("topMatching");
    TDirectory* dWMatch   = fin->GetDirectory("wMatching");
    TDirectory* dTopMatch02 = fin->GetDirectory("topMatching02");
    TDirectory* dWMatch02   = fin->GetDirectory("wMatching02");
    TDirectory* dZpMatch  = fin->GetDirectory("zpMatching");
    TDirectory* dHiggsMatch = fin->GetDirectory("higgsMatching");
    TDirectory* dGenTruth = fin->GetDirectory("genTruth");
    if (!dKin || !dMatch) {
        std::cerr << "[AK8Plotter] Missing kinematics/ or genMatching/ in: "
                  << rootIn << std::endl;
        fin->Close();
        return false;
    }
    // leadingKinematics/subleadingKinematics, topMatching/wMatching, and
    // genParticleInventory are all optional so older ROOT files (from
    // before these features existed) still load — just without those PDFs.
    hasRankedKinematics_ = (dLead && dSublead);
    if (!hasRankedKinematics_) {
        std::cerr << "[AK8Plotter] No leadingKinematics/subleadingKinematics in: "
                  << rootIn << " (re-run AK8Analyze to get leading/subleading plots)"
                  << std::endl;
    }
    hasRankedMatching_ = (dLeadMatch && dSubleadMatch);
    if (!hasRankedMatching_) {
        std::cerr << "[AK8Plotter] No leadMatching/subleadMatching in: "
                  << rootIn << " (re-run AK8Analyze to get leading/subleading gen-matched plots)"
                  << std::endl;
    }
    hasTopWMatching_ = (dTopMatch && dWMatch);
    if (!hasTopWMatching_) {
        std::cerr << "[AK8Plotter] No topMatching/wMatching in: "
                  << rootIn << " (re-run AK8Analyze to get top/W matching plots)"
                  << std::endl;
    }
    hasTopWMatching02_ = (dTopMatch02 && dWMatch02);
    if (!hasTopWMatching02_) {
        std::cerr << "[AK8Plotter] No topMatching02/wMatching02 in: "
                  << rootIn << " (re-run AK8Analyze to get the 0.2 top/W matching plots)"
                  << std::endl;
    }
    hasZpMatching_ = (dZpMatch != nullptr);
    if (!hasZpMatching_) {
        std::cerr << "[AK8Plotter] No zpMatching in: "
                  << rootIn << " (re-run AK8Analyze to get Z' matching plots)"
                  << std::endl;
    }
    hasHiggsMatching_ = (dHiggsMatch != nullptr);
    if (!hasHiggsMatching_) {
        std::cerr << "[AK8Plotter] No higgsMatching in: "
                  << rootIn << " (re-run AK8Analyze to get Higgs matching plots)"
                  << std::endl;
    }

    bool ok = true;
    for (auto& col : kinCols_)     ok = col.readHistos(dKin, kinDefs_) && ok;
    if (hasRankedKinematics_) {
        for (auto& col : leadCols_)    col.readHistos(dLead,    kinDefs_);
        for (auto& col : subleadCols_) col.readHistos(dSublead, kinDefs_);
    }
    for (auto& mh  : matchHistos_) ok = mh.readHistos(dMatch) && ok;
    if (hasRankedMatching_) {
        for (auto& mh : leadMatchHistos_)    mh.readHistos(dLeadMatch);
        for (auto& mh : subleadMatchHistos_) mh.readHistos(dSubleadMatch);
    }
    if (hasTopWMatching_) {
        for (auto& mh : topMatchHistos_) mh.readHistos(dTopMatch);
        for (auto& mh : wMatchHistos_)   mh.readHistos(dWMatch);
    }
    if (hasTopWMatching02_) {
        for (auto& mh : topMatchHistos02_) mh.readHistos(dTopMatch02);
        for (auto& mh : wMatchHistos02_)   mh.readHistos(dWMatch02);
    }
    if (hasZpMatching_) {
        for (auto& mh : zpMatchHistos_) mh.readHistos(dZpMatch);
    }
    if (hasHiggsMatching_) {
        for (auto& mh : higgsMatchHistos_) mh.readHistos(dHiggsMatch);
    }

    // Gen truth kinematics (pt/y/phi/E/mass for top/W/Z')
    hasGenTruth_ = (dGenTruth != nullptr);
    if (hasGenTruth_) {
        genTopCol_.readHistos(dGenTruth, genTopDefs_);
        genWCol_.readHistos(dGenTruth, genWDefs_);
        genZpCol_.readHistos(dGenTruth, genZpDefs_);
        genHiggsCol_.readHistos(dGenTruth, genHiggsDefs_);
        hasZpDecay_ = zpDecayFinder_.readHistos(fin, dGenTruth, genTauDefs_);
        if (!hasZpDecay_) {
            std::cerr << "[AK8Plotter] No Z' decay-product inventory/Gen Tau in: "
                      << rootIn << " (re-run AK8Analyze to get Z' decay plots)"
                      << std::endl;
        }
        hasHiggsDecay_ = higgsDecayFinder_.readHistos(fin, dGenTruth, genBfromHiggsDefs_);
        if (!hasHiggsDecay_) {
            std::cerr << "[AK8Plotter] No Higgs decay-product inventory/Gen b-from-H in: "
                      << rootIn << " (re-run AK8Analyze to get Higgs decay plots)"
                      << std::endl;
        }
        hasTopDecay_ = topDecayFinder_.readHistos(fin, dGenTruth, genWfromTopDefs_);
        if (!hasTopDecay_) {
            std::cerr << "[AK8Plotter] No top decay-product inventory/Gen W-from-t in: "
                      << rootIn << " (re-run AK8Analyze to get top decay plots)"
                      << std::endl;
        }
    } else {
        std::cerr << "[AK8Plotter] No genTruth/ in: " << rootIn
                  << " (re-run AK8Analyze to get gen top/W/Z' kinematics plots)"
                  << std::endl;
    }

    // Jet multiplicity ("njet") lives inside each kinCols_ entry's own
    // subdirectory — readHistos() auto-discovers it, so just check whether
    // it actually showed up (older ROOT files won't have it).
    hasMultiplicity_ = !kinCols_.empty() && kinCols_.front().hasHisto("njet");

    // Gen particle inventory (top-level TH1F, not per-collection)
    if (auto* h = dynamic_cast<TH1F*>(fin->Get("genParticleInventory"))) {
        h->SetDirectory(nullptr);
        genInventoryHisto_ = h;
        hasGenInventory_   = true;
    }
    if (auto* h = dynamic_cast<TH1F*>(fin->Get("genParticleInventoryAllStatus"))) {
        h->SetDirectory(nullptr);
        genInventoryAllHisto_ = h;
        hasGenInventoryAll_   = true;
    }
    // What actually produces the Higgs (top-level TH1F) — see
    // src/GenParentFinder.h.
    hasHiggsParentInventory_ = higgsParentFinder_.readHistos(fin);

    fin->Close();
    return ok;
}

// ----------------------------------------------------------
void AK8Plotter::drawCMSLabel(TLatex& latex, const std::string& extra) const {
    latex.SetNDC();
    latex.SetTextFont(62); latex.SetTextSize(0.045);
    latex.DrawLatex(0.12, 0.92, "CMS");
    latex.SetTextFont(52); latex.SetTextSize(0.035);
    latex.DrawLatex(0.20, 0.92, "Phase-2 Simulation");
    if (!extra.empty()) {
        latex.SetTextFont(42);
        latex.DrawLatex(0.62, 0.92, extra.c_str());
    }
}

// ----------------------------------------------------------
void AK8Plotter::drawKinOverlay(const HistoDef&              def,
                                const std::string&           outDir,
                                std::vector<JetCollection>&  cols,
                                const std::string&           fileTag,
                                const std::string&           titleExtra) {
    std::string cname = "c_kin_overlay_" + (fileTag.empty() ? "" : fileTag + "_") + def.name;
    TCanvas c(cname.c_str(), def.name.c_str(), 900, 700);
    c.SetLeftMargin(0.12); c.SetBottomMargin(0.12); c.SetLogy();

    double ymax = 0.;
    for (auto& col : cols) {
        double m = col.histo(def.name)->GetMaximum();
        if (m > ymax) ymax = m;
    }

    bool first = true;
    for (auto& col : cols) {
        TH1F* h = col.histo(def.name);
        h->GetYaxis()->SetRangeUser(0.5, ymax * 50.);
        h->GetXaxis()->SetTitleSize(0.045); h->GetXaxis()->SetTitleOffset(1.1);
        h->GetYaxis()->SetTitleSize(0.045);
        h->Draw(first ? "HIST" : "HIST SAME");
        first = false;
    }

    // Box height/text size scale with the number of collections so entries
    // don't overlap as more collections (e.g. SoftDrop) get added.
    TLegend leg(0.58, 0.88 - 0.033 * (cols.size() + 1), 0.90, 0.88);
    leg.SetBorderSize(0); leg.SetFillStyle(0); leg.SetTextSize(0.030);
    leg.SetHeader(Form("HLT p_{T} > %.0f GeV", hltJetPtMin_), "C");
    for (auto& col : cols)
        leg.AddEntry(col.histo(def.name), col.label().c_str(), "l");
    leg.Draw();

    TLatex latex; drawCMSLabel(latex, titleExtra);
    std::string out = outDir + "/AK8_kin_" + (fileTag.empty() ? "" : fileTag + "_") + def.name + "_overlay.pdf";
    c.SaveAs(out.c_str());
    std::cout << "  Saved: " << out << std::endl;
}

// ----------------------------------------------------------
void AK8Plotter::drawKinSingle(const HistoDef&    def,
                               JetCollection&     col,
                               const std::string& outDir,
                               const std::string& labelPrefix) {
    std::string sl = safeStr(col.label());
    TCanvas c(("c_kin_" + sl + "_" + def.name).c_str(), "", 900, 700);
    c.SetLeftMargin(0.12); c.SetBottomMargin(0.12); c.SetLogy();

    TH1F* h = col.histo(def.name);
    h->GetYaxis()->SetRangeUser(0.5, h->GetMaximum() * 50.);
    h->GetXaxis()->SetTitleSize(0.045); h->GetXaxis()->SetTitleOffset(1.1);
    h->GetYaxis()->SetTitleSize(0.045);

    // Single-collection plot (not an overlay) — bring the stats box back.
    // NOTE: the actual Paint() (which builds the TPaveStats) happens
    // inside SaveAs(), not at Draw() time, so gStyle->SetOptStat(0) must
    // not be restored until after SaveAs() — restoring it right after
    // Draw() silently drops the box again.
    gStyle->SetOptStat(1111);
    h->SetStats(kTRUE);
    h->Draw("HIST");
    placeStatsBox(c, h, 0.65, 0.75, 0.90, 0.87);  // top-right, below the CMS label row

    TLatex latex; drawCMSLabel(latex, labelPrefix + col.label());
    std::string out = outDir + "/AK8_kin_" + sl + "_" + def.name + ".pdf";
    c.SaveAs(out.c_str());
    gStyle->SetOptStat(0);
    std::cout << "  Saved: " << out << std::endl;
}

// ----------------------------------------------------------
void AK8Plotter::drawGenInventory(TH1F* histo, const std::string& outDir,
                                  const std::string& fileName,
                                  const std::string& titleExtra) {
    if (!histo) return;

    TCanvas c(("c_" + fileName).c_str(), "", 900, 700);
    c.SetLeftMargin(0.12); c.SetBottomMargin(0.16);

    histo->SetFillColor(kAzure+1);
    histo->SetLineColor(kBlack);
    histo->SetBarWidth(0.7);
    histo->SetBarOffset(0.15);
    histo->GetXaxis()->SetLabelSize(0.05);
    histo->GetYaxis()->SetTitleSize(0.045);
    histo->GetYaxis()->SetTitleOffset(1.2);

    double ymax = histo->GetMaximum();
    if (ymax > 0.) histo->SetMaximum(ymax * 1.2);

    // Overlay plots turn the stats box off globally (setupStyle()) since
    // one box per curve would be unreadable, but this is a single
    // histogram — bring it back just for this canvas. Restore only after
    // SaveAs(), since that's when Paint()/PaintStat() actually runs.
    gStyle->SetOptStat(1111);
    histo->SetStats(kTRUE);
    histo->Draw("HIST BAR TEXT0");
    placeStatsBox(c, histo, 0.68, 0.76, 0.90, 0.88);  // top-right, below the CMS label row

    if (nEventsPassed_ > 0.) {
        TLatex annot;
        annot.SetNDC(); annot.SetTextFont(42); annot.SetTextSize(0.035);
        annot.DrawLatex(0.15, 0.83, Form("N_{events} = %.0f", nEventsPassed_));
    }

    TLatex latex; drawCMSLabel(latex, titleExtra);
    std::string out = outDir + "/AK8_" + fileName + ".pdf";
    c.SaveAs(out.c_str());
    gStyle->SetOptStat(0);
    std::cout << "  Saved: " << out << std::endl;
}

// ----------------------------------------------------------
void AK8Plotter::drawDRPlots(std::vector<MatchedJetHistos>& histos,
                             const std::string&              outDir,
                             double                           drCutVal,
                             const std::string&               fileTag,
                             const std::string&               labelSuffix,
                             const std::string&               keyAll,
                             const std::string&               keyCut,
                             const std::string&               namePart) {
    for (auto& mh : histos) {
        std::string cname = "cDR_" + (fileTag.empty() ? "" : fileTag + "_") + namePart + "_" + safeStr(mh.label());
        TCanvas c(cname.c_str(), "", 900, 700);
        c.SetLeftMargin(0.12); c.SetBottomMargin(0.12); c.SetLogy();

        TH1F* hAll = mh.h1(keyAll);
        TH1F* hCut = mh.h1(keyCut);
        double ymax = std::max(hAll->GetMaximum(), hCut->GetMaximum());

        hAll->GetYaxis()->SetRangeUser(0.5, ymax * 50.);
        hAll->GetXaxis()->SetTitleSize(0.045); hAll->GetXaxis()->SetTitleOffset(1.1);
        hAll->GetYaxis()->SetTitleSize(0.045);
        // kBlack, not kGray, so this reference line never matches a
        // collection's own color (SoftDrop now uses kGray+2).
        hAll->SetLineColor(kBlack); hAll->SetLineStyle(2); hAll->SetLineWidth(2);

        // Single-collection plot (two curves for the same collection, not
        // an overlay across collections) — bring the stats box back, for
        // the "after cut" histogram since that's the one the legend/
        // annotation actually characterizes. Restore only after SaveAs()
        // below, since that's when Paint()/PaintStat() actually runs.
        gStyle->SetOptStat(1111);
        hCut->SetStats(kTRUE);
        hAll->Draw("HIST");

        hCut->SetLineColor(mh.color()); hCut->SetLineStyle(1); hCut->SetLineWidth(2);
        hCut->Draw("HIST SAME");
        // Top-right is already the legend (x 0.50-0.88) — put the stats
        // box top-left instead, below the CMS label row.
        placeStatsBox(c, hCut, 0.15, 0.68, 0.42, 0.87);

        TLine* line = new TLine(drCutVal, 0.5, drCutVal, ymax * 50.);
        line->SetLineColor(kRed); line->SetLineStyle(2); line->SetLineWidth(2);
        line->Draw();

        double nAll     = hAll->Integral(0, hAll->GetNbinsX()+1);
        double nMatched = hCut->Integral(0, hCut->GetNbinsX()+1);
        double frac     = (nAll > 0.) ? 100. * nMatched / nAll : 0.;

        TLegend leg(0.50, 0.72, 0.88, 0.88);
        leg.SetBorderSize(0); leg.SetFillStyle(0); leg.SetTextSize(0.033);
        leg.AddEntry(hAll, "Before cut (closest gen)", "l");
        leg.AddEntry(hCut, Form("After cut (#DeltaR < %.1f)", drCutVal), "l");
        leg.AddEntry(line, Form("#DeltaR cut = %.1f", drCutVal), "l");
        leg.Draw();

        TLatex annot;
        annot.SetNDC(); annot.SetTextFont(42); annot.SetTextSize(0.038);
        annot.SetTextColor(mh.color());
        annot.DrawLatex(0.50, 0.65,
            Form("Matched fraction (#DeltaR < %.1f): %.1f%%", drCutVal, frac));

        TLatex latex; drawCMSLabel(latex, ("AK8 " + mh.label() + labelSuffix).c_str());
        std::string out = outDir + "/AK8Match" + (fileTag.empty() ? "" : "_" + fileTag)
                         + "_" + safeStr(mh.label()) + "_" + namePart + ".pdf";
        c.SaveAs(out.c_str());
        gStyle->SetOptStat(0);
        std::cout << "  Saved: " << out << std::endl;
    }
}

// ----------------------------------------------------------
void AK8Plotter::draw1DMatchOverlay(const std::string&              key,
                                    std::vector<MatchedJetHistos>&  histos,
                                    const std::string&               outDir,
                                    const std::string&               fileTag,
                                    const std::string&               titleExtra) {
    std::string cname = "co_match_" + (fileTag.empty() ? "" : fileTag + "_") + key;
    TCanvas c(cname.c_str(), key.c_str(), 900, 700);
    c.SetLeftMargin(0.12); c.SetBottomMargin(0.12); c.SetLogy();

    double ymax = 0.;
    for (auto& mh : histos)
        ymax = std::max(ymax, (double)mh.h1(key)->GetMaximum());

    bool first = true;
    for (auto& mh : histos) {
        TH1F* h = mh.h1(key);
        h->GetYaxis()->SetRangeUser(0.5, ymax * 50.);
        h->GetXaxis()->SetTitleSize(0.045); h->GetXaxis()->SetTitleOffset(1.1);
        h->GetYaxis()->SetTitleSize(0.045);
        h->Draw(first ? "HIST" : "HIST SAME");
        first = false;
    }

    // Box height scales with the number of collections so entries don't
    // overlap as more collections (e.g. SoftDrop) get added.
    TLegend leg(0.55, 0.88 - 0.033 * histos.size(), 0.90, 0.88);
    leg.SetBorderSize(0); leg.SetFillStyle(0); leg.SetTextSize(0.030);
    for (auto& mh : histos)
        leg.AddEntry(mh.h1(key), mh.label().c_str(), "l");
    leg.Draw();

    TLatex latex; drawCMSLabel(latex, titleExtra);
    std::string out = outDir + "/AK8Match" + (fileTag.empty() ? "" : "_" + fileTag)
                     + "_" + key + "_overlay.pdf";
    c.SaveAs(out.c_str());
    std::cout << "  Saved: " << out << std::endl;
}

// ----------------------------------------------------------
void AK8Plotter::drawMatchSingle(const std::string& key, MatchedJetHistos& mh,
                                 const std::string& outDir,
                                 const std::string& fileTag,
                                 const std::string& labelSuffix) {
    std::string sl = safeStr(mh.label());
    std::string cname = "c_match_" + (fileTag.empty() ? "" : fileTag + "_") + sl + "_" + key;
    TCanvas c(cname.c_str(), "", 900, 700);
    c.SetLeftMargin(0.12); c.SetBottomMargin(0.12); c.SetLogy();

    TH1F* h = mh.h1(key);
    h->GetYaxis()->SetRangeUser(0.5, h->GetMaximum() * 50.);
    h->GetXaxis()->SetTitleSize(0.045); h->GetXaxis()->SetTitleOffset(1.1);
    h->GetYaxis()->SetTitleSize(0.045);

    // Single-collection plot (not an overlay) — bring the stats box back,
    // same timing caveat as drawKinSingle/drawDRPlots/draw2D: Paint()
    // (which builds the TPaveStats) happens inside SaveAs(), so
    // gStyle->SetOptStat(0) must not be restored until after that.
    gStyle->SetOptStat(1111);
    h->SetStats(kTRUE);
    h->Draw("HIST");
    placeStatsBox(c, h, 0.65, 0.75, 0.90, 0.87);  // top-right, below the CMS label row

    TLatex latex; drawCMSLabel(latex, ("AK8 " + mh.label() + labelSuffix).c_str());
    std::string out = outDir + "/AK8Match" + (fileTag.empty() ? "" : "_" + fileTag)
                     + "_" + sl + "_" + key + ".pdf";
    c.SaveAs(out.c_str());
    gStyle->SetOptStat(0);
    std::cout << "  Saved: " << out << std::endl;
}

// ----------------------------------------------------------
void AK8Plotter::draw2D(const std::string& key,
                        MatchedJetHistos&  mh,
                        const std::string& outDir,
                        const std::string& fileTag,
                        const std::string& labelSuffix) {
    std::string cname = "c2_" + (fileTag.empty() ? "" : fileTag + "_") + safeStr(mh.label()) + "_" + key;
    TCanvas c(cname.c_str(), cname.c_str(), 950, 750);
    c.SetLeftMargin(0.12); c.SetBottomMargin(0.12); c.SetRightMargin(0.15);

    TH2F* h = mh.h2(key);
    h->GetXaxis()->SetTitleSize(0.045); h->GetXaxis()->SetTitleOffset(1.1);
    h->GetYaxis()->SetTitleSize(0.045); h->GetYaxis()->SetTitleOffset(1.2);

    // Single-collection plot (not an overlay) — bring the stats box back.
    // Restore only after SaveAs(), since that's when Paint()/PaintStat()
    // actually runs.
    gStyle->SetOptStat(1111);
    h->SetStats(kTRUE);
    h->Draw("COLZ");
    // 2D stats box has 2 extra rows (mean/RMS in both x and y) and the
    // color palette occupies the right margin, so keep it narrower and
    // clear of both the palette and the CMS label row.
    placeStatsBox(c, h, 0.60, 0.62, 0.83, 0.87);

    TLatex latex; drawCMSLabel(latex, ("AK8 " + mh.label() + " (" + labelSuffix + ")").c_str());
    std::string out = outDir + "/AK8Match" + (fileTag.empty() ? "" : "_" + fileTag)
                     + "_" + safeStr(mh.label()) + "_" + key + ".pdf";
    c.SaveAs(out.c_str());
    gStyle->SetOptStat(0);
    std::cout << "  Saved: " << out << std::endl;
}
