// topWOverlayPlotter.C
// Overlay top-matched vs W-matched AK8 jet mass, for a single sample, one
// canvas per jet collection (CHS, PUPPI, ...). Companion to
// sampleOverlayPlotter.C (which overlays SAMPLES for a fixed match target)
// and AK8Plotter.cpp's draw1DMatchOverlay (which overlays COLLECTIONS for a
// fixed match target) — this one instead overlays MATCH TARGETS (top vs W)
// for a fixed collection. That combination isn't produced by AK8Plotter, so
// this reads the same topMatching/wMatching histograms back out of the
// ntuple ROOT file directly.
//
// Color convention reuses AK8Plotter.h's genTopCol_/genWCol_ pairing
// (kAzure+2 for Top, kOrange+7 for W) so Top/W always mean the same colors
// across every plot in the analysis, not just this one.
//
// Usage:
//   root -l -b -q 'topWOverlayPlotter.C("output/TTbar/pt200/TTbar_pt200.root", "TTbar", 200)'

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

// Jet collections: label (for filenames/legend), branch prefix in ROOT file
struct CollConfig {
    std::string label;
    std::string prefix;
};

const std::vector<CollConfig> kCollections = {
    { "CHS",   "hltAK8PFCHSJets"    },
    { "PUPPI", "hltAK8PFPuppiJets"  },
};

// Same color pairing as AK8Plotter.h's genTopCol_/genWCol_.
const Color_t kTopColor = kAzure + 2;
const Color_t kWColor   = kOrange + 7;

// ------------------------------------------------------------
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

// Same CMS label convention as AK8Plotter.cpp / sampleOverlayPlotter.C.
void drawCMSLabel(const std::string& extra = "") {
    TLatex latex;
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

// ------------------------------------------------------------
// One canvas per collection: top-matched (kAzure+2) vs W-matched
// (kOrange+7) HLT jet mass, same style as AK8Plotter's draw1DMatchOverlay.
void drawTopWOverlay(TFile* f, const CollConfig& coll,
                     const std::string& outDir, int ptCut) {
    std::string topPath = "topMatching/" + coll.prefix + "_top_matching/" +
                          coll.prefix + "_top_match_hlt_mass";
    std::string wPath   = "wMatching/" + coll.prefix + "_w_matching/" +
                          coll.prefix + "_w_match_hlt_mass";

    TH1F* hTopSrc = dynamic_cast<TH1F*>(f->Get(topPath.c_str()));
    TH1F* hWSrc   = dynamic_cast<TH1F*>(f->Get(wPath.c_str()));
    if (!hTopSrc || !hWSrc) {
        std::cerr << "  Warning: missing histogram for " << coll.label
                  << " (" << topPath << " or " << wPath << ")" << std::endl;
        return;
    }

    std::string cname = "c_topWOverlay_" + coll.label;
    TCanvas c(cname.c_str(), cname.c_str(), 900, 700);
    c.SetLeftMargin(0.12); c.SetBottomMargin(0.12); c.SetLogy();

    TH1F* hTop = (TH1F*)hTopSrc->Clone((cname + "_top").c_str());
    TH1F* hW   = (TH1F*)hWSrc->Clone((cname + "_w").c_str());
    hTop->SetDirectory(nullptr); hW->SetDirectory(nullptr);
    hTop->SetStats(0); hW->SetStats(0);

    hTop->SetLineColor(kTopColor); hTop->SetLineWidth(2); hTop->SetLineStyle(1);
    hW->SetLineColor(kWColor);     hW->SetLineWidth(2);   hW->SetLineStyle(1);

    double ymax = std::max(hTop->GetMaximum(), hW->GetMaximum());
    hTop->GetYaxis()->SetRangeUser(0.5, ymax * 50.);
    hTop->GetXaxis()->SetTitle("Matched HLT Jet Mass [GeV]");
    hTop->GetYaxis()->SetTitle("Entries");
    hTop->GetXaxis()->SetTitleSize(0.045); hTop->GetXaxis()->SetTitleOffset(1.1);
    hTop->GetYaxis()->SetTitleSize(0.045);

    hTop->Draw("HIST");
    hW->Draw("HIST SAME");

    TLegend leg(0.50, 0.74, 0.90, 0.88);
    leg.SetBorderSize(0); leg.SetFillStyle(0); leg.SetTextSize(0.030);
    leg.SetHeader(("AK8 " + coll.label).c_str(), "C");
    leg.AddEntry(hTop, Form("Top-matched (%.0f entries, mean %.0f GeV)", hTop->GetEntries(), hTop->GetMean()), "l");
    leg.AddEntry(hW,   Form("W-matched (%.0f entries, mean %.0f GeV)",   hW->GetEntries(),   hW->GetMean()),   "l");
    leg.Draw();

    drawCMSLabel(Form("AK8 %s, p_{T} > %d GeV", coll.label.c_str(), ptCut));

    std::string out = outDir + "/AK8_topWOverlay_" + coll.label + "_hlt_mass.pdf";
    c.SaveAs(out.c_str());
    std::cout << "  Saved: " << out << std::endl;

    delete hTop; delete hW;
}

// ------------------------------------------------------------
void topWOverlayPlotter(const std::string& rootFile = "output/TTbar/pt200/TTbar_pt200.root",
                        const std::string& sampleTag = "TTbar",
                        int                 ptCut     = 200) {
    gStyle->SetOptStat(0);
    gStyle->SetOptTitle(0);
    gStyle->SetPadTickX(1);
    gStyle->SetPadTickY(1);

    TFile* f = TFile::Open(rootFile.c_str());
    if (!f || f->IsZombie()) {
        std::cerr << "Cannot open " << rootFile << std::endl;
        return;
    }

    std::string outDir = ensureDir("output/topWOverlay/" + sampleTag + "/pt" + std::to_string(ptCut));

    for (const auto& coll : kCollections)
        drawTopWOverlay(f, coll, outDir, ptCut);

    f->Close();
    std::cout << "\n[topWOverlayPlotter] Done. Output in: " << outDir << std::endl;
}
