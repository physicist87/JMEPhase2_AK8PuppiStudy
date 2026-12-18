#ifndef AK8ANALYZER_H
#define AK8ANALYZER_H

#include "EventSelector.h"
#include "GenDecayFinder.h"
#include "GenParentFinder.h"
#include "HistoDefs.h"
#include "JetCollection.h"
#include "MatchedJetHistos.h"

#include "../JMETree.h"
// JMETree.cpp is compiled separately — do not #include "JMETree.C" here

#include <string>
#include <vector>

// ============================================================
// AK8Analyzer
//   Inherits JMETree (MakeClass). Owns the event loop and
//   histogram FILLING only:
//     - Single event loop filling both kinematic and matching histos
//     - ROOT file output (all histos, 1D and 2D)
//
//   Does NOT draw anything. For PDFs, run AK8Plotter separately on
//   the ROOT file this class writes out (see src/AK8Plotter.h).
//
// Matching direction: HLT -> Gen (for each HLT jet, find closest
//   gen jet by ΔR; this is NOT Gen -> HLT direction)
// ============================================================
class AK8Analyzer : public JMETree {
public:
    explicit AK8Analyzer(TTree* tree = nullptr, double dRcut = 0.2, double topWDRcut = 0.8);

    // Books histograms, runs the event loop, writes the ROOT file.
    void run(const std::string&   rootOut,
             const EventSelector& sel);

private:
    double dRcut_;
    double topWDRcut_;     // ΔR(AK8 jet, gen top/W) matching cone (AK8 radius)
    Long64_t nEventsPassed_ = 0;

    std::vector<HistoDef>         kinDefs_;
    std::vector<HistoDef>         multDefs_;        // just "njet"
    std::vector<JetCollection>    kinCols_;        // inclusive: every jet passing the cut
    std::vector<JetCollection>    leadCols_;        // only the leading (rank 0) jet per event
    std::vector<JetCollection>    subleadCols_;     // only the subleading (rank 1) jet per event
    std::vector<MatchedJetHistos> matchHistos_;

    // Gen-AK8-jet matching restricted to the event's leading / subleading
    // HLT jet (same pT-rank definition as leadCols_/subleadCols_), instead
    // of every jet passing the cut. Answers "is the leading/subleading jet
    // itself well gen-matched", as opposed to matchHistos_ which pools
    // every matched jet in the event together regardless of rank.
    std::vector<MatchedJetHistos> leadMatchHistos_;
    std::vector<MatchedJetHistos> subleadMatchHistos_;

    // Gen top/W/Z' truth matching: one MatchedJetHistos per HLT jet
    // collection, matched against the closest final-copy (isLastCopy) gen
    // top/tbar, gen W+/W-, or gen Z' by ΔR < topWDRcut_. Independent of
    // matchHistos_ (Gen AK8 jet matching) — a jet can be gen-AK8-matched,
    // top-matched, W-matched, and/or Z'-matched simultaneously.
    // zpMatchHistos_ is included for completeness/exploration — for a
    // ZtoTT sample that's actually Z'->tautau (see earlier gen-particle
    // validation), a single AK8 jet is not expected to contain the whole
    // Z' the way a boosted top/W would, so don't assume this will show a
    // clean peak the way top/W might.
    std::vector<MatchedJetHistos> topMatchHistos_;
    std::vector<MatchedJetHistos> wMatchHistos_;
    std::vector<MatchedJetHistos> zpMatchHistos_;

    // Gen Higgs (H, pdgId=25) truth matching — added for the
    // XtoHH_MX500to1000 sample (X->HH). Same 0.8 (AK8-cone) working point
    // as topMatchHistos_/wMatchHistos_; no "02" tight variant for now
    // (add bookHiggsMatching02() the same way bookTopWMatching02() was
    // added, if that comparison is wanted later).
    std::vector<MatchedJetHistos> higgsMatchHistos_;

    // Same top/W matching, but with ΔR < dRcut_ (0.2, the same cone used
    // for gen-AK8-jet matching) instead of topWDRcut_ (0.8, the AK8 jet
    // radius) — lets the two working points be compared directly. No Z'
    // "tight" version (not requested).
    std::vector<MatchedJetHistos> topMatchHistos02_;
    std::vector<MatchedJetHistos> wMatchHistos02_;

    // Gen particle "inventory": how many final-copy t/tbar/W+/W-/Z' were
    // found per event, summed over the whole sample. x-axis = category.
    TH1F* genInventoryHisto_ = nullptr;

    // Same categories/binning as genInventoryHisto_, but counts EVERY
    // occurrence of t/tbar/W+/W-/Z' in genParticles regardless of the
    // isLastCopy status flag (i.e. every copy through the shower history,
    // not just the final one) — a simple sanity check that top/W actually
    // show up in the collection at all, independent of the status-flag
    // logic used elsewhere.
    TH1F* genInventoryAllHisto_ = nullptr;

    // Gen truth kinematics (pt, rapidity y, phi, Energy, mass) for every
    // final-copy top/tbar, W+/W-, Z' found — filled directly via
    // TLorentzVector::SetPtEtaPhiM(pt,eta,phi,mass), not through
    // EventSelector cuts (these are truth objects, not reconstructed
    // jets). Uses rapidity rather than pseudorapidity since these are
    // massive particles. Reuses JetCollection purely as a generic
    // book/fill/write histogram container (fillWithCut/fillRankedWithCut
    // are not used here). Each has its own HistoDef set since mass/energy
    // scales differ wildly (top ~172 GeV, W ~80 GeV, Z' potentially ~TeV).
    std::vector<HistoDef> genTopDefs_;
    std::vector<HistoDef> genWDefs_;
    std::vector<HistoDef> genZpDefs_;
    std::vector<HistoDef> genHiggsDefs_;
    JetCollection genTopCol_  {"Gen Top",   "genTop",      kAzure+2,  1, true};
    JetCollection genWCol_    {"Gen W",     "genW",        kOrange+7,1, true};
    JetCollection genZpCol_   {"Gen Z'",    "genZprime",   kViolet+1,1, true};
    JetCollection genHiggsCol_{"Gen Higgs", "genHiggs",    kTeal+2,  1, true};

    // Z' decay-product finder: confirms/records what the last-copy Z'
    // actually decays to (2026-08-14 investigation: 8850/8850 events in
    // the ZtoTT sample decay to exactly tau+ tau-, no other channel).
    // Books a categorized daughter-inventory bar chart (tau+/tau-/Other)
    // plus full pt/y/phi/E/mass kinematics for the tau daughters
    // (|pdgId|==15), reusing the same JetCollection machinery as
    // genTopCol_/genWCol_/genZpCol_ above. See src/GenDecayFinder.h.
    GenDecayFinder zpDecayFinder_{
        "Z'", 32,
        { {"#splitline{#tau^{-}}{(15)}", 15}, {"#splitline{#tau^{+}}{(-15)}", -15} },
        "Gen Tau", "genTau", 15, kViolet+2
    };
    std::vector<HistoDef> genTauDefs_;

    // Higgs decay-product finder: confirms/records what the last-copy
    // Higgs actually decays to, same pattern as zpDecayFinder_ above.
    // Empirically checked directly on the raw XtoHH_MX500to1000 ntuple
    // (2026-09-18, 60 files / 18,063 events / 36,126 Higgs) BEFORE wiring
    // this up: the decay is a quasi-democratic mix — tau tau/gg/ee/cc/bb/
    // mumu each ~14%, dd/uu/ss each ~5%, and NO WW/ZZ/gamma-gamma channel
    // observed at all. This is NOT the realistic SM Higgs branching ratio
    // (which is dominated by bb ~58%) — this benchmark sample appears to
    // spread the Higgs decay across many trigger-relevant final states on
    // purpose. Full daughter kinematics are tracked for the b quark
    // (|pdgId|==5), the flagship channel for AK8 substructure/tagging.
    GenDecayFinder higgsDecayFinder_{
        "Higgs", 25,
        { {"#splitline{b}{(5)}",        5},  {"#splitline{#bar{b}}{(-5)}",  -5},
          {"#splitline{c}{(4)}",        4},  {"#splitline{#bar{c}}{(-4)}",  -4},
          {"#splitline{s}{(3)}",        3},  {"#splitline{#bar{s}}{(-3)}",  -3},
          {"#splitline{u}{(2)}",        2},  {"#splitline{#bar{u}}{(-2)}",  -2},
          {"#splitline{d}{(1)}",        1},  {"#splitline{#bar{d}}{(-1)}",  -1},
          {"#splitline{#tau^{-}}{(15)}",15}, {"#splitline{#tau^{+}}{(-15)}",-15},
          {"#splitline{#mu^{-}}{(13)}", 13}, {"#splitline{#mu^{+}}{(-13)}", -13},
          {"#splitline{e^{-}}{(11)}",   11}, {"#splitline{e^{+}}{(-11)}",   -11},
          {"#splitline{g}{(21)}",       21} },
        "Gen b (from H)", "genBfromHiggs", 5, kSpring+2
    };
    std::vector<HistoDef> genBfromHiggsDefs_;

    // Top decay-product finder: confirms t/tbar -> W b (near-100% SM
    // branching ratio via V_tb =~ 1). Not needed to "discover" anything
    // the way the Higgs one was, but wired up the same way so the TTbar
    // sample gets the same validated-decay-channel treatment (and so any
    // future non-SM top-like sample would show up as a deviation here).
    // Full daughter kinematics are tracked for the W boson (|pdgId|==24).
    GenDecayFinder topDecayFinder_{
        "Top", 6,
        { {"#splitline{W^{+}}{(24)}", 24}, {"#splitline{W^{-}}{(-24)}", -24},
          {"#splitline{b}{(5)}",       5}, {"#splitline{#bar{b}}{(-5)}", -5} },
        "Gen W (from t)", "genWfromTop", 24, kOrange+3
    };
    std::vector<HistoDef> genWfromTopDefs_;

    // Finds the true production parent of the gen Higgs (see
    // src/GenParentFinder.h) — for XtoHH_MX500to1000, "X"'s pdgId isn't
    // known ahead of time the way Z'=32 was, so rather than guessing this
    // discovers it empirically: whichever pdgId dominates the resulting
    // "genParentInventory_Higgs" bar chart IS X. No book() step needed —
    // its histogram bins aren't known until after the event loop.
    GenParentFinder higgsParentFinder_{"Higgs", 25};

    // Branch pointer bundle used by both loops
    struct JetBranches {
        const std::vector<float>* pt   = nullptr;
        const std::vector<float>* eta  = nullptr;
        const std::vector<float>* phi  = nullptr;
        const std::vector<float>* mass = nullptr;
        bool valid() const { return pt && eta && phi && mass; }
    };

    void bookKinematics();
    // Books leadCols_/subleadCols_ with the same collection list as
    // bookKinematics() (must be called after it, so kinDefs_ is set).
    void bookRankedKinematics();
    // Books the "njet" multiplicity histogram on each of kinCols_ (not
    // leadCols_/subleadCols_ — multiplicity is trivially 0/1 there).
    void bookMultiplicity();
    void bookMatching();
    // Books leadMatchHistos_/subleadMatchHistos_ — same 7 HLT collections/
    // colors as bookMatching(), matched against gen AK8 jet, but only for
    // the leading (rank 0) / subleading (rank 1) HLT jet of each event.
    void bookRankedMatching();
    // Books topMatchHistos_/wMatchHistos_ — same 7 HLT collections/colors
    // as bookMatching(), just matched against gen top/W instead of gen AK8.
    void bookTopWMatching();
    // Books topMatchHistos02_/wMatchHistos02_ — same 7 HLT collections/
    // colors as bookTopWMatching(), just matched with ΔR < dRcut_ (0.2)
    // instead of topWDRcut_ (0.8).
    void bookTopWMatching02();
    // Books zpMatchHistos_ — same 7 HLT collections/colors, matched
    // against gen Z' instead.
    void bookZpMatching();
    // Books higgsMatchHistos_ — same 7 HLT collections/colors, matched
    // against gen Higgs (pdgId=25) instead. ΔR < topWDRcut_ (0.8).
    void bookHiggsMatching();
    // Books genInventoryHisto_ and genInventoryAllHisto_ (t/tbar/W+/W-/Z'
    // counting histograms — last-copy-only and status-agnostic).
    void bookGenInventory();
    // Books genTopCol_/genWCol_/genZpCol_ (pt/y/phi/E/mass truth kinematics).
    void bookGenTruthKinematics();
    // Books zpDecayFinder_ (Z' daughter inventory + Gen Tau kinematics).
    void bookZpDecayFinder();
    // Books higgsDecayFinder_ (Higgs daughter inventory + Gen b-from-H
    // kinematics).
    void bookHiggsDecayFinder();
    // Books topDecayFinder_ (top daughter inventory + Gen W-from-t
    // kinematics).
    void bookTopDecayFinder();

    // Returns branch pointers for a given collection prefix.
    // Add new collections here if the input tree grows.
    JetBranches getBranches(const std::string& prefix) const;

    // Finds the index of the gen jet with smallest ΔR to (hlt_eta, hlt_phi).
    // Returns -1 if gen jet collection is empty.
    int closestGenJet(double hlt_eta, double hlt_phi) const;

    // Returns the index (into pt_v/eta_v/...) of the rank-th (0 = leading,
    // 1 = subleading, ...) jet passing sel.passHLTJet, ranked by pT
    // descending. Returns -1 if the event doesn't have that many jets
    // passing the cut. Mirrors the ranking logic in
    // JetCollection::fillRankedWithCut(), but returns the index instead of
    // filling kinematics directly, so the caller can run it through the
    // gen-matching logic too.
    int rankedJetIndex(const EventSelector& sel,
                       const std::vector<float>* pt_v,
                       std::size_t rank) const;

    // Finds the index (into the genParticles_* branches) with smallest
    // ΔR to (eta, phi) among the given candidate indices. Returns -1 if
    // candIdx is empty.
    int closestGenParticle(const std::vector<int>& candIdx,
                           double eta, double phi) const;

    // Single event loop: fills kinematic histos AND matching histos.
    void eventLoop(const EventSelector& sel);

    // Save all histograms (1D and 2D) to ROOT file, plus a small block
    // of run metadata (hltJetPtMin, genJetPtMin, dRcut, topWDRcut,
    // nEventsPassed) written as TParameter<double> at the top level.
    // AK8Plotter reads these back so cut values show up correctly in
    // legends/labels without the caller having to pass them in again.
    // Structure: kinematics/<prefix>/ (includes njet), leadingKinematics/<prefix>/,
    //            subleadingKinematics/<prefix>/, genMatching/<prefix>_matching/,
    //            leadMatching/<prefix>_lead_matching/,
    //            subleadMatching/<prefix>_sublead_matching/,
    //            topMatching/<prefix>_top_matching/, wMatching/<prefix>_w_matching/,
    //            topMatching02/<prefix>_top02_matching/, wMatching02/<prefix>_w02_matching/,
    //            zpMatching/<prefix>_zp_matching/,
    //            genParticleInventory (top-level TH1F),
    //            higgsMatching/<prefix>_higgs_matching/,
    //            genTruth/genTop/, genTruth/genW/, genTruth/genZprime/,
    //            genTruth/genHiggs/, genTruth/genTau/ (Z' decay products),
    //            genDecayInventory_Zprime (top-level TH1F, Z' daughter breakdown),
    //            genDecayInventory_Higgs (top-level TH1F, Higgs daughter
    //            breakdown), genTruth/genBfromHiggs/ (b-quark kinematics
    //            from Higgs decay), genDecayInventory_Top (top-level TH1F,
    //            top daughter breakdown -- expected to be ~100% W+b),
    //            genTruth/genWfromTop/ (W-boson kinematics from top decay),
    //            genParentInventory_Higgs (top-level TH1F, discovers what
    //            actually produces the Higgs -- e.g. "X" in XtoHH samples)
    void saveROOT(const std::string& rootOut, const EventSelector& sel);
};

#endif // AK8ANALYZER_H
