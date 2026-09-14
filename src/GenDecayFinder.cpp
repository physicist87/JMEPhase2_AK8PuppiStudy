#include "GenDecayFinder.h"

#include <TLorentzVector.h>

#include <cmath>
#include <cctype>

namespace {
// Turns e.g. "Z'" into "Zprime_like" chars only — ROOT object names can't
// contain arbitrary punctuation safely (apostrophes especially cause
// trouble in some ROOT contexts), so keep alnum only, non-alnum -> "_".
std::string safeName(const std::string& s) {
    std::string out;
    for (char c : s) out += (std::isalnum((unsigned char)c) ? c : '_');
    return out;
}
}

GenDecayFinder::GenDecayFinder(const std::string&           parentLabel,
                               int                            parentAbsPdgId,
                               std::vector<DaughterCategory>  categories,
                               const std::string&             daughterCollLabel,
                               const std::string&             daughterCollPrefix,
                               int                             daughterAbsPdgId,
                               Color_t                         daughterColor)
    : parentLabel_(parentLabel),
      parentAbsPdgId_(parentAbsPdgId),
      categories_(std::move(categories)),
      inventoryName_("genDecayInventory_" + safeName(parentLabel)),
      daughterAbsPdgId_(daughterAbsPdgId),
      daughterCol_(daughterCollLabel, daughterCollPrefix, daughterColor, 1, /*isGen=*/true) {}

void GenDecayFinder::bookHistos(const std::vector<HistoDef>& daughterDefs) {
    // Bins: 1 padding + categories + 1 "Other" catch-all + 1 padding —
    // same padding convention as AK8Analyzer::bookGenInventory()'s
    // genParticleInventory histogram, so the bars don't butt up against
    // the axis edges.
    int nCat   = (int)categories_.size();
    int nBins  = nCat + 3;
    inventoryHisto_ = new TH1F(inventoryName_.c_str(), ";;Count", nBins, 0., (double)nBins);
    inventoryHisto_->SetDirectory(nullptr);
    inventoryHisto_->Sumw2();
    for (int c = 0; c < nCat; ++c)
        inventoryHisto_->GetXaxis()->SetBinLabel(2 + c, categories_[c].binLabel.c_str());
    inventoryHisto_->GetXaxis()->SetBinLabel(2 + nCat, "Other");

    daughterCol_.bookHistos(daughterDefs);
}

void GenDecayFinder::fillEvent(const std::vector<int>&              pdgId,
                               const std::vector<unsigned int>&      statusFlags,
                               const std::vector<std::vector<int>>&  daughterIndices,
                               const std::vector<float>&              pt,
                               const std::vector<float>&              eta,
                               const std::vector<float>&              phi,
                               const std::vector<float>&              mass) {
    if (!inventoryHisto_) return;  // bookHistos() not called

    for (std::size_t i = 0; i < pdgId.size(); ++i) {
        if (std::abs(pdgId[i]) != parentAbsPdgId_) continue;
        if (i >= statusFlags.size()) continue;
        bool isLastCopy = (statusFlags[i] >> 13) & 1u;
        if (!isLastCopy) continue;
        if (i >= daughterIndices.size()) continue;

        for (int d : daughterIndices[i]) {
            if (d < 0 || (std::size_t)d >= pdgId.size()) continue;
            int dpdg = pdgId[d];

            bool matched = false;
            for (std::size_t c = 0; c < categories_.size(); ++c) {
                if (categories_[c].pdgId == dpdg) {
                    inventoryHisto_->Fill(1.5 + (double)c);
                    matched = true;
                    break;
                }
            }
            if (!matched) inventoryHisto_->Fill(1.5 + (double)categories_.size());

            if (std::abs(dpdg) == daughterAbsPdgId_ &&
                (std::size_t)d < pt.size()   && (std::size_t)d < eta.size() &&
                (std::size_t)d < phi.size()  && (std::size_t)d < mass.size()) {
                TLorentzVector v;
                v.SetPtEtaPhiM(pt[d], eta[d], phi[d], mass[d]);
                daughterCol_.fill("pt",   v.Pt());
                daughterCol_.fill("y",    v.Rapidity());
                daughterCol_.fill("phi",  v.Phi());
                daughterCol_.fill("E",    v.E());
                daughterCol_.fill("mass", v.M());
            }
        }
    }
}

void GenDecayFinder::writeHistos(TDirectory* topDir, TDirectory* genTruthDir) {
    // Directory-based write first (JetCollection::writeHistos leaves the
    // current gDirectory pointed at genTruthDir when it's done), then
    // explicitly cd() back to topDir before the top-level Write() call —
    // same ordering AK8Analyzer::saveROOT already uses for
    // genInventoryHisto_/genInventoryAllHisto_.
    daughterCol_.writeHistos(genTruthDir);
    topDir->cd();
    if (inventoryHisto_) inventoryHisto_->Write();
}

bool GenDecayFinder::readHistos(TDirectory* topDir, TDirectory* genTruthDir,
                                const std::vector<HistoDef>& daughterDefs) {
    bool ok = true;
    if (auto* h = dynamic_cast<TH1F*>(topDir->Get(inventoryName_.c_str()))) {
        h->SetDirectory(nullptr);
        inventoryHisto_ = h;
    } else {
        ok = false;
    }
    ok = daughterCol_.readHistos(genTruthDir, daughterDefs) && ok;
    return ok;
}
