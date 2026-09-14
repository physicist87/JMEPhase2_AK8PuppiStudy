#include "JetCollection.h"

#include <TKey.h>
#include <TCollection.h>
#include <TList.h>

#include <algorithm>
#include <stdexcept>
#include <iostream>

JetCollection::JetCollection(const std::string& label,
                             const std::string& prefix,
                             Color_t            color,
                             Style_t            lineStyle,
                             bool               isGen)
    : label_(label), prefix_(prefix), color_(color),
      lineStyle_(lineStyle), isGen_(isGen) {}

void JetCollection::bookHistos(const std::vector<HistoDef>& defs) {
    for (const auto& d : defs) {
        std::string hname = prefix_ + "_" + d.name;
        auto* h = new TH1F(hname.c_str(),
                           (";" + d.title + ";Entries").c_str(),
                           d.nBins, d.xMin, d.xMax);
        h->SetLineColor(color_);
        h->SetLineStyle(lineStyle_);
        h->SetLineWidth(2);
        h->Sumw2();
        // Detach from the current gDirectory immediately. kinCols_/leadCols_/
        // subleadCols_ all use the same "<prefix>_<var>" names (same
        // collection list booked three times for inclusive/leading/
        // subleading), so without this ROOT's global name registry sees
        // repeated collisions ("Replacing existing TH1" warnings) even
        // though each JetCollection tracks its own histos_ correctly.
        // writeHistos() targets an explicit TDirectory via Write(), so this
        // has no effect on output — it just silences the false-positive
        // "memory leak" warning.
        h->SetDirectory(nullptr);
        histos_[d.name] = h;
    }
}

void JetCollection::fillWithCut(const EventSelector&       sel,
                                const std::vector<float>*  pt_v,
                                const std::vector<float>*  eta_v,
                                const std::vector<float>*  phi_v,
                                const std::vector<float>*  mass_v) {
    if (!pt_v) return;
    for (std::size_t i = 0; i < pt_v->size(); ++i) {
        bool pass = isGen_ ? sel.passGenJet(pt_v, i)
                           : sel.passHLTJet(pt_v, i);
        if (!pass) continue;
        fill("pt",   (*pt_v)[i]);
        fill("eta",  (*eta_v)[i]);
        fill("phi",  (*phi_v)[i]);
        fill("mass", (*mass_v)[i]);
    }
}

void JetCollection::fillRankedWithCut(const EventSelector&       sel,
                                      const std::vector<float>*  pt_v,
                                      const std::vector<float>*  eta_v,
                                      const std::vector<float>*  phi_v,
                                      const std::vector<float>*  mass_v,
                                      std::size_t                rank) {
    if (!pt_v) return;

    // Indices of jets passing the cut, ranked by pT descending.
    std::vector<std::size_t> passing;
    passing.reserve(pt_v->size());
    for (std::size_t i = 0; i < pt_v->size(); ++i) {
        bool pass = isGen_ ? sel.passGenJet(pt_v, i) : sel.passHLTJet(pt_v, i);
        if (pass) passing.push_back(i);
    }
    if (rank >= passing.size()) return;  // event doesn't have this many jets

    std::sort(passing.begin(), passing.end(),
              [&](std::size_t a, std::size_t b) { return (*pt_v)[a] > (*pt_v)[b]; });

    std::size_t idx = passing[rank];
    fill("pt",   (*pt_v)[idx]);
    fill("eta",  (*eta_v)[idx]);
    fill("phi",  (*phi_v)[idx]);
    fill("mass", (*mass_v)[idx]);
}

void JetCollection::fillMultiplicityWithCut(const EventSelector&       sel,
                                            const std::vector<float>*  pt_v) {
    if (!pt_v) return;
    int n = 0;
    for (std::size_t i = 0; i < pt_v->size(); ++i) {
        bool pass = isGen_ ? sel.passGenJet(pt_v, i) : sel.passHLTJet(pt_v, i);
        if (pass) ++n;
    }
    fill("njet", (double)n);
}

void JetCollection::fill(const std::string& key, double val) {
    auto it = histos_.find(key);
    if (it != histos_.end()) it->second->Fill(val);
}

TH1F* JetCollection::histo(const std::string& key) {
    auto it = histos_.find(key);
    if (it == histos_.end())
        throw std::runtime_error("TH1F not found in JetCollection: " + key);
    return it->second;
}

bool JetCollection::hasHisto(const std::string& key) const {
    return histos_.find(key) != histos_.end();
}

void JetCollection::writeHistos(TDirectory* dir) {
    TDirectory* sub = dir->mkdir(prefix_.c_str());
    sub->cd();
    for (auto& kv : histos_) kv.second->Write();
    dir->cd();
}

bool JetCollection::readHistos(TDirectory* dir, const std::vector<HistoDef>& /*defs*/) {
    TDirectory* sub = dir->GetDirectory(prefix_.c_str());
    if (!sub) {
        std::cerr << "[JetCollection] Warning: directory not found: "
                  << prefix_ << std::endl;
        return false;
    }

    // Auto-discover every TH1F under this subdirectory rather than looking
    // up a fixed `defs` list — this way any histogram booked directly via
    // bookHistos() (pt/eta/phi/mass, njet, ...) is read back automatically,
    // even ones the caller's `defs` list doesn't happen to mention.
    const std::string keyPrefix = prefix_ + "_";
    TIter next(sub->GetListOfKeys());
    TKey* key = nullptr;
    bool any = false;
    while ((key = static_cast<TKey*>(next()))) {
        TObject* obj = key->ReadObj();
        if (!obj) continue;
        std::string oname = obj->GetName();
        if (oname.compare(0, keyPrefix.size(), keyPrefix) != 0) continue;
        std::string shortKey = oname.substr(keyPrefix.size());

        if (auto* h = dynamic_cast<TH1F*>(obj)) {
            h->SetDirectory(nullptr);  // detach so it survives the file being closed
            histos_[shortKey] = h;
            any = true;
        }
    }

    if (!any) {
        std::cerr << "[JetCollection] Warning: no histograms found under "
                  << prefix_ << std::endl;
        return false;
    }
    return true;
}
