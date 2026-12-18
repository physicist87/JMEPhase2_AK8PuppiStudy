// puppiSoftDropOverlayPlotter.C
// Overlay Higgs-matched HLT jet mass of ungroomed PUPPI vs PUPPI SoftDrop for a
// single sample. Same style/conventions as topWOverlayPlotter.C and AK8Plotter.cpp
// (drawCMSLabel, borderless legend, log-y, one PDF per canvas).
//
// Reads the histograms AK8Analyzer already wrote:
//   higgsMatching/<prefix>_higgs_matching/<prefix>_higgs_match_hlt_mass
//
// Usage:
//   root -l -b -q 'puppiSoftDropOverlayPlotter.C("output/XtoHH_MX500to1000/pt300/XtoHH_MX500to1000_pt300.root", "XtoHH_MX500to1000", 300)'
// Output:
//   output/puppiSoftDropOverlay/<sampleTag>/pt<ptCut>/AK8_puppiSoftDrop_higgs_hlt_mass.pdf

#include <TFile.h>
#include <TH1F.h>
#include <TCanvas.h>
#include <TLegend.h>
#include <TLatex.h>
#include <TStyle.h>
#include <TSystem.h>

#include <string>
#include <vector>
#include <iostream>
#include <algorithm>

struct CollConfig {
    std::string label;
    std::string prefix;
    Color_t     color;
};

const std::vector<CollConfig> kCollections = {
    { "PUPPI",          "hltAK8PFPuppiJets",         kBlue + 1 },
    { "PUPPI SoftDrop", "hltAK8PFPuppiSoftDropJets", kCyan + 1 },
};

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

void drawCMSLabel(const std::string& extra = "") {
    TLatex latex;
    latex.SetNDC();
    latex.SetTextFont(62); latex.SetTextSize(0.045);
    latex.DrawLatex(0.12, 0.92, "CMS");
    latex.SetTextFont(52); latex.SetTextSize(0.035);
    latex.DrawLatex(0.20, 0.92, "Phase-2 Simulation");
    if (!extra.empty()) {
        latex.SetTextFont(42);
        latex.DrawLatex(0.55, 0.92, extra.c_str());
    }
}

void puppiSoftDropOverlayPlotter(const std::string& rootFile = "output/XtoHH_MX500to1000/pt300/XtoHH_MX500to1000_pt300.root",
                                 const std::string& sampleTag = "XtoHH_MX500to1000",
                                 int                 ptCut     = 300) {
    gStyle->SetOptStat(0);
    gStyle->SetOptTitle(0);
    gStyle->SetPadTickX(1);
    gStyle->SetPadTickY(1);

    TFile* f = TFile::Open(rootFile.c_str());
    if (!f || f->IsZombie()) { std::cerr << "Cannot open " << rootFile << std::endl; return; }

    std::string outDir = ensureDir("output/puppiSoftDropOverlay/" + sampleTag + "/pt" + std::to_string(ptCut));

    TCanvas c("c_puppiSoftDrop", "c_puppiSoftDrop", 900, 700);
    c.SetLeftMargin(0.12); c.SetBottomMargin(0.12); c.SetLogy();

    std::vector<TH1F*> hs;
    double ymax = 0.;
    for (const auto& coll : kCollections) {
        std::string path = "higgsMatching/" + coll.prefix + "_higgs_matching/" + coll.prefix + "_higgs_match_hlt_mass";
        TH1F* src = dynamic_cast<TH1F*>(f->Get(path.c_str()));
        if (!src) { std::cerr << "  Warning: missing " << path << std::endl; continue; }
        TH1F* h = (TH1F*)src->Clone(("h_" + coll.prefix).c_str());
        h->SetDirectory(nullptr); h->SetStats(0);
        h->SetLineColor(coll.color); h->SetLineWidth(2);
        ymax = std::max(ymax, h->GetMaximum());
        hs.push_back(h);
    }
    if (hs.empty()) { f->Close(); return; }

    hs[0]->GetYaxis()->SetRangeUser(0.5, ymax * 50.);
    hs[0]->GetXaxis()->SetTitle("Matched HLT Jet Mass [GeV]");
    hs[0]->GetYaxis()->SetTitle("Entries");
    hs[0]->GetXaxis()->SetTitleSize(0.045); hs[0]->GetXaxis()->SetTitleOffset(1.1);
    hs[0]->GetYaxis()->SetTitleSize(0.045);
    hs[0]->Draw("HIST");
    for (std::size_t i = 1; i < hs.size(); ++i) hs[i]->Draw("HIST SAME");

    TLegend leg(0.45, 0.74, 0.90, 0.88);
    leg.SetBorderSize(0); leg.SetFillStyle(0); leg.SetTextSize(0.030);
    for (std::size_t i = 0; i < hs.size(); ++i)
        leg.AddEntry(hs[i], Form("%s (%.0f entries, mean %.0f GeV)", kCollections[i].label.c_str(), hs[i]->GetEntries(), hs[i]->GetMean()), "l");
    leg.Draw();

    drawCMSLabel(Form("Higgs-matched, p_{T} > %d GeV", ptCut));

    std::string out = outDir + "/AK8_puppiSoftDrop_higgs_hlt_mass.pdf";
    c.SaveAs(out.c_str());
    std::cout << "  Saved: " << out << std::endl;
    for (auto* h : hs) delete h;
    f->Close();
}
