#ifndef GENDECAYFINDER_H
#define GENDECAYFINDER_H

#include "HistoDefs.h"
#include "JetCollection.h"

#include <TH1F.h>
#include <TDirectory.h>
#include <Rtypes.h>

#include <string>
#include <vector>

// ============================================================
// GenDecayFinder
//   Finds the direct decay products of a specific final-copy
//   (isLastCopy) gen particle species (identified by |pdgId|) within one
//   event, and provides:
//     - a categorized "daughter inventory" bar histogram: which daughter
//       species showed up, and how often (with an "other" catch-all bin
//       for anything not in the configured category list — a built-in
//       sanity check that the category list is actually exhaustive)
//     - full truth kinematics (pt, rapidity y, phi, Energy, mass, via
//       JetCollection — same pattern as AK8Analyzer's genTopCol_/genWCol_/
//       genZpCol_) for ONE specific daughter species of interest
//
//   Written to pin down what the "ZtoTT" sample's Z' actually decays to
//   (2026-08-14 investigation via a standalone Python/uproot script:
//   every last-copy Z' in that sample — 8850/8850 events — decays to
//   exactly one tau+ and one tau-, no other channel). This class turns
//   that one-off check into a reusable, always-on part of the analysis
//   so it doesn't have to be re-verified by hand again, and generalizes
//   beyond Z'/tau to any parent-species -> daughter-species question.
//
//   Self-contained: fillEvent() takes the raw genParticles_* branches
//   directly (dereferenced vectors) and does its own isLastCopy check +
//   TLorentzVector kinematics conversion — callers don't need to
//   replicate any of that logic.
// ============================================================
class GenDecayFinder {
public:
    // One named bin on the daughter-inventory histogram's x-axis.
    struct DaughterCategory {
        std::string binLabel;  // e.g. "#splitline{#tau^{-}}{(15)}"
        int         pdgId;     // signed pdgId, matched exactly (not abs)
    };

    // parentLabel:          e.g. "Z'" — used in histogram names/titles.
    // parentAbsPdgId:       e.g. 32 — |pdgId| identifying the parent.
    // categories:           expected daughter species, each drawn as its
    //                       own named bin; anything not listed here falls
    //                       into a generic "Other" bin instead of being
    //                       silently dropped.
    // daughterCollLabel/daughterCollPrefix: label/prefix for the
    //                       JetCollection that gets full kinematics
    //                       (e.g. "Gen Tau"/"genTau").
    // daughterAbsPdgId:     |pdgId| of the ONE daughter species that gets
    //                       full kinematics (e.g. 15 for tau+/tau-,
    //                       filled from both signs together).
    GenDecayFinder(const std::string&              parentLabel,
                   int                              parentAbsPdgId,
                   std::vector<DaughterCategory>    categories,
                   const std::string&               daughterCollLabel,
                   const std::string&               daughterCollPrefix,
                   int                              daughterAbsPdgId,
                   Color_t                          daughterColor = kViolet + 2);

    // Books the inventory histogram and the daughter JetCollection (with
    // the given kinematics HistoDefs — pt/y/phi/E/mass ranges are
    // species-dependent, so the caller supplies them, same convention as
    // AK8Analyzer::bookGenTruthKinematics()).
    void bookHistos(const std::vector<HistoDef>& daughterDefs);

    // Call once per event with the full genParticles_* branches
    // (dereferenced — pass *genParticles_pdgId, not the pointer). Finds
    // last-copy parents (|pdgId| == parentAbsPdgId_), walks each one's
    // direct daughterIndices, fills the inventory bar for every daughter,
    // and fills the daughter JetCollection's kinematics for the ones
    // matching daughterAbsPdgId_.
    void fillEvent(const std::vector<int>&              pdgId,
                   const std::vector<unsigned int>&      statusFlags,
                   const std::vector<std::vector<int>>&  daughterIndices,
                   const std::vector<float>&              pt,
                   const std::vector<float>&              eta,
                   const std::vector<float>&              phi,
                   const std::vector<float>&              mass);

    // Writes the inventory histogram at the top level of `topDir` (same
    // convention as AK8Analyzer's genParticleInventory) and the daughter
    // kinematics into `genTruthDir` (intended to be the same "genTruth"
    // TDirectory genTopCol_/genWCol_/genZpCol_ already write into).
    void writeHistos(TDirectory* topDir, TDirectory* genTruthDir);

    // Inverse of writeHistos(). Returns false if either piece is missing.
    bool readHistos(TDirectory* topDir, TDirectory* genTruthDir,
                    const std::vector<HistoDef>& daughterDefs);

    TH1F*          inventoryHisto()       { return inventoryHisto_; }
    JetCollection& daughterKinematics()   { return daughterCol_; }
    const std::string& parentLabel() const { return parentLabel_; }

private:
    std::string parentLabel_;
    int         parentAbsPdgId_;
    std::vector<DaughterCategory> categories_;

    TH1F* inventoryHisto_ = nullptr;
    std::string inventoryName_;  // e.g. "genDecayInventory_Zprime"

    int           daughterAbsPdgId_;
    JetCollection daughterCol_;
};

#endif // GENDECAYFINDER_H
