#include "MatchedJetHistos.h"
#include "Utils.h"

#include <TKey.h>
#include <TCollection.h>
#include <TList.h>

#include <stdexcept>
#include <iostream>

MatchedJetHistos::MatchedJetHistos(const std::string& label,
                                   const std::string& prefix,
                                   Color_t            color,
                                   Style_t            lineStyle,
                                   const std::string& refLabel,
                                   const std::string& refShort,
                                   const std::string& matchTag)
    : label_(label), prefix_(prefix), color_(color), lineStyle_(lineStyle),
      refLabel_(refLabel), refShort_(refShort), matchTag_(matchTag),
      dirTag_(matchTag.empty() ? prefix : (prefix + "_" + matchTag)) {}

void MatchedJetHistos::book() {
    // Helper lambdas to reduce repetition
    auto mk1 = [&](const std::string& key,
                   const std::string& xtitle,
                   int n, double lo, double hi) {
        std::string name = dirTag_ + "_match_" + key;
        auto* h = new TH1F(name.c_str(), (";" + xtitle + ";Entries").c_str(), n, lo, hi);
        h->SetLineColor(color_);
        h->SetLineStyle(lineStyle_);
        h->SetLineWidth(2);
        h->Sumw2();
        h->SetDirectory(nullptr);  // avoid gDirectory name collisions across
                                   // matchHistos_/topMatchHistos_/wMatchHistos_
        h1_[key] = h;
    };
    auto mk2 = [&](const std::string& key,
                   const std::string& xtitle, int nx, double xlo, double xhi,
                   const std::string& ytitle, int ny, double ylo, double yhi) {
        std::string name = dirTag_ + "_match_" + key;
        auto* h = new TH2F(name.c_str(),
                           (";" + xtitle + ";" + ytitle).c_str(),
                           nx, xlo, xhi, ny, ylo, yhi);
        h->SetDirectory(nullptr);
        h2_[key] = h;
    };

    // 1D
    mk1("dR_all",   "#DeltaR(HLT, closest " + refShort_ + ") [before cut]", 60, 0., 1.5);
    mk1("dR",       "#DeltaR(HLT, " + refShort_ + ") [after cut]",          60, 0., 1.5);
    mk1("hlt_pt",   "Matched HLT Jet p_{T} [GeV]", 100, 0., 2000.);
    mk1("hlt_mass", "Matched HLT Jet Mass [GeV]",  100, 0.,  500.);
    mk1("gen_pt",   "Matched " + refLabel_ + " p_{T} [GeV]", 100, 0., 2000.);
    mk1("gen_mass", "Matched " + refLabel_ + " Mass [GeV]",  100, 0.,  500.);
    mk1("n_matched", "Matched Jet Multiplicity", 15, -0.5, 14.5);

    // Cross-check vs gen AK8 jet (meaningful only for top/W/Z' matching —
    // see fillGenAK8CrossMatch() doc comment).
    mk1("dR_genAK8_all", "#DeltaR(HLT, closest Gen AK8 Jet) [before cut]", 60, 0., 1.5);
    mk1("dR_genAK8",     "#DeltaR(HLT, Gen AK8 Jet) [after cut]",          60, 0., 1.5);
    mk1("hlt_pt_genAK8matched",   "Matched HLT Jet p_{T} [GeV] (also Gen AK8-matched)", 100, 0., 2000.);
    mk1("hlt_mass_genAK8matched", "Matched HLT Jet Mass [GeV] (also Gen AK8-matched)",  100, 0.,  500.);

    // 2D
    mk2("hlt_mass_vs_hlt_pt",
        "Matched HLT Jet p_{T} [GeV]", 100, 0., 2000.,
        "Matched HLT Jet Mass [GeV]",  100, 0.,  500.);
    mk2("hlt_mass_vs_gen_pt",
        refLabel_ + " p_{T} [GeV]",    100, 0., 2000.,
        "HLT Jet Mass [GeV]",          100, 0.,  500.);
    mk2("pt_response_vs_gen_pt",
        refLabel_ + " p_{T} [GeV]",    100, 0., 2000.,
        "p_{T}^{HLT} / p_{T}^{" + refShort_ + "}",  100, 0.,    3.);
    mk2("mass_response_vs_gen_pt",
        refLabel_ + " p_{T} [GeV]",    100, 0., 2000.,
        "Mass^{HLT} / Mass^{" + refShort_ + "}",    100, 0.,    5.);
}

void MatchedJetHistos::fillPreMatch(double hlt_eta, double hlt_phi,
                                    double gen_eta, double gen_phi) {
    fill1("dR_all", deltaR(hlt_eta, hlt_phi, gen_eta, gen_phi));
}

void MatchedJetHistos::fillPair(double hlt_pt,  double hlt_eta,
                                double hlt_phi, double hlt_mass,
                                double gen_pt,  double gen_eta,
                                double gen_phi, double gen_mass) {
    double dr = deltaR(hlt_eta, hlt_phi, gen_eta, gen_phi);
    fill1("dR",       dr);
    fill1("hlt_pt",   hlt_pt);
    fill1("hlt_mass", hlt_mass);
    fill1("gen_pt",   gen_pt);
    fill1("gen_mass", gen_mass);

    fill2("hlt_mass_vs_hlt_pt",      hlt_pt,  hlt_mass);
    fill2("hlt_mass_vs_gen_pt",      gen_pt,  hlt_mass);
    fill2("pt_response_vs_gen_pt",   gen_pt,  (gen_pt   > 0.) ? hlt_pt   / gen_pt   : -1.);
    fill2("mass_response_vs_gen_pt", gen_pt,  (gen_mass > 0.) ? hlt_mass / gen_mass : -1.);
}

void MatchedJetHistos::fillMultiplicity(double n) {
    fill1("n_matched", n);
}

void MatchedJetHistos::fillGenAK8CrossMatch(double hlt_pt,  double hlt_mass,
                                            double hlt_eta, double hlt_phi,
                                            double genak8_eta, double genak8_phi,
                                            double genAK8DRcut) {
    double dr = deltaR(hlt_eta, hlt_phi, genak8_eta, genak8_phi);
    fill1("dR_genAK8_all", dr);
    if (dr < genAK8DRcut) {
        fill1("dR_genAK8", dr);
        fill1("hlt_pt_genAK8matched",   hlt_pt);
        fill1("hlt_mass_genAK8matched", hlt_mass);
    }
}

TH1F* MatchedJetHistos::h1(const std::string& key) {
    auto it = h1_.find(key);
    if (it == h1_.end()) throw std::runtime_error("TH1F not found: " + key);
    return it->second;
}

TH2F* MatchedJetHistos::h2(const std::string& key) {
    auto it = h2_.find(key);
    if (it == h2_.end()) throw std::runtime_error("TH2F not found: " + key);
    return it->second;
}

void MatchedJetHistos::writeHistos(TDirectory* dir) {
    TDirectory* sub = dir->mkdir((dirTag_ + "_matching").c_str());
    sub->cd();
    for (auto& kv : h1_) kv.second->Write();
    for (auto& kv : h2_) kv.second->Write();   // 2D histograms also written
    dir->cd();
}

bool MatchedJetHistos::readHistos(TDirectory* dir) {
    TDirectory* sub = dir->GetDirectory((dirTag_ + "_matching").c_str());
    if (!sub) {
        std::cerr << "[MatchedJetHistos] Warning: directory not found: "
                  << dirTag_ << "_matching" << std::endl;
        return false;
    }

    const std::string keyPrefix = dirTag_ + "_match_";
    TIter next(sub->GetListOfKeys());
    TKey* key = nullptr;
    while ((key = static_cast<TKey*>(next()))) {
        TObject* obj = key->ReadObj();
        if (!obj) continue;
        std::string oname = obj->GetName();
        if (oname.compare(0, keyPrefix.size(), keyPrefix) != 0) continue;
        std::string shortKey = oname.substr(keyPrefix.size());

        if (auto* h1 = dynamic_cast<TH1F*>(obj)) {
            h1->SetDirectory(nullptr);
            h1_[shortKey] = h1;
        } else if (auto* h2 = dynamic_cast<TH2F*>(obj)) {
            h2->SetDirectory(nullptr);
            h2_[shortKey] = h2;
        }
    }

    if (h1_.empty() && h2_.empty()) {
        std::cerr << "[MatchedJetHistos] Warning: no histograms found under "
                  << prefix_ << "_matching" << std::endl;
        return false;
    }
    return true;
}

void MatchedJetHistos::fill1(const std::string& k, double v) {
    auto it = h1_.find(k); if (it != h1_.end()) it->second->Fill(v);
}
void MatchedJetHistos::fill2(const std::string& k, double x, double y) {
    auto it = h2_.find(k); if (it != h2_.end()) it->second->Fill(x, y);
}
