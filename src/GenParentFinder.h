#ifndef GENPARENTFINDER_H
#define GENPARENTFINDER_H

#include <TH1F.h>

#include <map>
#include <string>
#include <vector>

class TDirectory;

// ============================================================
// GenParentFinder
//   Answers the reverse question from GenDecayFinder: "given a daughter
//   species I already know (e.g. the Higgs, pdgId=25), what actually
//   produces it in this sample?"
//
//   Written for XtoHH_MX500to1000: the resonance "X" decaying to HH could
//   be a radion, a heavy scalar/pseudoscalar, a bulk graviton, etc.
//   depending on the model card, so its pdgId (39? 35? 5000039?) isn't
//   known ahead of time the way Z'=32 was for the ZtoTT sample. Rather
//   than guessing and hardcoding it (and possibly getting it wrong),
//   this scans every first-copy occurrence of the known daughter (the
//   Higgs) and walks its motherIndices chain — skipping any intermediate
//   copies that are the SAME species (self-radiation before decay) — to
//   find the pdgId of the true production parent, tallying counts per
//   parent pdgId. Whichever bin dominates in the resulting bar chart is
//   the answer, discovered empirically rather than assumed.
//
//   Not tied to Higgs/X specifically — daughterLabel/daughterAbsPdgId are
//   the only required inputs, so this can be reused for any future
//   "what makes this particle" question.
//
//   Lifecycle mirrors GenDecayFinder: fillEvent() once per event during
//   the event loop, writeHistos()/readHistos() once each in
//   AK8Analyzer::saveROOT() / AK8Plotter::loadFromFile(). Unlike
//   GenDecayFinder's inventory histogram, this one's bins aren't known
//   until after the event loop has run (the discovered parent pdgIds
//   aren't declared up front), so the TH1F is only built at writeHistos()
//   time from the accumulated tally.
// ============================================================
class GenParentFinder {
public:
    GenParentFinder(std::string daughterLabel, int daughterAbsPdgId);

    // Scans genParticles for first-copy occurrences of the daughter
    // species and tallies each one's true production parent's pdgId.
    // statusFlags bit 12 = isFirstCopy (CMSSW GenStatusFlags convention,
    // same bitset used elsewhere in this codebase for isLastCopy=bit 13).
    void fillEvent(const std::vector<int>&              pdgId,
                   const std::vector<unsigned int>&      statusFlags,
                   const std::vector<std::vector<int>>&  motherIndices);

    // Builds the "genParentInventory_<daughterLabel>" TH1F from the
    // accumulated tally (bins sorted by count, descending) and writes it
    // to topDir. Call once, after the event loop — the bin layout isn't
    // known until all events have been scanned.
    void writeHistos(TDirectory* topDir);

    // Reads the histogram back by name. Returns true if found.
    bool readHistos(TDirectory* topDir);

    TH1F*              inventoryHisto() const { return inventoryHisto_; }
    const std::string& daughterLabel()  const { return daughterLabel_; }

private:
    std::string daughterLabel_;
    int         daughterAbsPdgId_;

    // parent pdgId -> count, accumulated across fillEvent() calls. Not
    // written to disk directly — writeHistos() converts it into
    // inventoryHisto_ once, at the end of the run.
    std::map<int, Long64_t> tally_;

    TH1F*       inventoryHisto_ = nullptr;
    std::string inventoryName_;
};

#endif // GENPARENTFINDER_H
