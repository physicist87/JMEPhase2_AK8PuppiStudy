#include "GenParentFinder.h"

#include <TDirectory.h>

#include <algorithm>
#include <cstdlib>
#include <vector>

namespace {

// Sanitizes a label into a valid ROOT object name (same convention as
// GenDecayFinder's safeName() — handles things like "Gen Higgs" -> no
// spaces, and would handle an apostrophe like "Z'" if ever reused there).
std::string safeName(const std::string& s) {
    std::string out;
    out.reserve(s.size());
    for (char c : s) out += (std::isalnum((unsigned char)c) ? c : '_');
    return out;
}

// A handful of common PDG IDs get a readable name; anything else just
// shows its raw numeric id. Deliberately not exhaustive — the point of
// this class is to work even for pdgIds nobody anticipated.
std::string pdgName(int pdg) {
    switch (pdg) {
        case 25:      return "H (25)";
        case 35:      return "H0 (35)";
        case 36:      return "A0 (36)";
        case 37:      return "H+ (37)";
        case -37:     return "H- (-37)";
        case 39:      return "Radion (39)";
        case 45:      return "H0' (45)";
        case 46:      return "A0' (46)";
        case 5000039: return "Bulk G (5000039)";
        case 23:      return "Z (23)";
        case 24:      return "W+ (24)";
        case -24:     return "W- (-24)";
        case 21:      return "g (21)";
        case 6:       return "t (6)";
        case -6:      return "#bar{t} (-6)";
        case 0:       return "(no mother)";
        default:      return "id " + std::to_string(pdg);
    }
}

} // namespace

GenParentFinder::GenParentFinder(std::string daughterLabel, int daughterAbsPdgId)
    : daughterLabel_(std::move(daughterLabel)),
      daughterAbsPdgId_(daughterAbsPdgId),
      inventoryName_("genParentInventory_" + safeName(daughterLabel_)) {}

void GenParentFinder::fillEvent(const std::vector<int>&             pdgId,
                                const std::vector<unsigned int>&     statusFlags,
                                const std::vector<std::vector<int>>& motherIndices) {
    for (std::size_t i = 0; i < pdgId.size(); ++i) {
        if (std::abs(pdgId[i]) != daughterAbsPdgId_) continue;

        bool isFirstCopy = (statusFlags[i] >> 12) & 1u;
        if (!isFirstCopy) continue;

        // Walk up the mother chain, skipping any ancestor that's the same
        // species (self-radiation copies before the "real" production
        // vertex), until we find a genuinely different parent or run out
        // of history. Guarded against malformed/cyclic indices.
        int  cur       = (int)i;
        int  parentPdg = 0;  // 0 = "no mother found" (sentinel, not a real pdgId)
        for (int guard = 0; guard < 50; ++guard) {
            if (cur < 0 || (std::size_t)cur >= motherIndices.size()) break;
            const auto& moms = motherIndices[cur];
            if (moms.empty()) break;
            int m = moms[0];
            if (m < 0 || (std::size_t)m >= pdgId.size()) break;

            if (std::abs(pdgId[m]) == daughterAbsPdgId_) { cur = m; continue; }
            parentPdg = pdgId[m];
            break;
        }
        ++tally_[parentPdg];
    }
}

void GenParentFinder::writeHistos(TDirectory* topDir) {
    if (!topDir) return;

    // Sort by count descending so the dominant parent shows up first.
    std::vector<std::pair<int, Long64_t>> sorted(tally_.begin(), tally_.end());
    std::sort(sorted.begin(), sorted.end(),
              [](const auto& a, const auto& b) { return a.second > b.second; });

    int nBins = std::max<int>((int)sorted.size(), 1);
    inventoryHisto_ = new TH1F(inventoryName_.c_str(), ";;Count", nBins, 0., (double)nBins);
    inventoryHisto_->SetDirectory(nullptr);

    Long64_t total = 0;
    for (std::size_t b = 0; b < sorted.size(); ++b) {
        inventoryHisto_->GetXaxis()->SetBinLabel((int)b + 1, pdgName(sorted[b].first).c_str());
        inventoryHisto_->SetBinContent((int)b + 1, (double)sorted[b].second);
        total += sorted[b].second;
    }
    inventoryHisto_->SetEntries((double)total);

    topDir->cd();
    inventoryHisto_->Write();
}

bool GenParentFinder::readHistos(TDirectory* topDir) {
    if (!topDir) return false;
    inventoryHisto_ = dynamic_cast<TH1F*>(topDir->Get(inventoryName_.c_str()));
    if (!inventoryHisto_) return false;
    // Detach from the source TFile so the histogram survives fin->Close()
    // in AK8Plotter::loadFromFile() — otherwise ROOT deletes it along with
    // the file, leaving inventoryHisto_ dangling by the time run() reaches
    // its drawGenInventory() call. Same fix GenDecayFinder::readHistos()
    // already applies.
    inventoryHisto_->SetDirectory(nullptr);
    return true;
}
