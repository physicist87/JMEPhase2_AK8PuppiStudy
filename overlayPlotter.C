// overlayPlotter.C
// Overlay AK8 jet distributions ACROSS HLT pT THRESHOLDS, separately for
// EACH sample (ZtoTT/QCD/TTbar) — run once per sample, output to
// output/overlay/<sample>/. Companion to sampleOverlayPlotter.C, which
// instead overlays SAMPLES at a fixed pT threshold.
//
// Covers, all read back from the ROOT files AK8Analyze writes (see
// src/AK8Analyzer.cpp / src/AK8Plotter.cpp for the directory structure):
//   1) Inclusive kinematics (pt, eta, mass)        — kinematics/<prefix>/
//   2) Jet multiplicity (njet)                      — kinematics/<prefix>/
//   3) Gen AK8/top/W/Z' truth-matched jet pt & mass, at every matching
//      working point, plus the subset that's ALSO gen-AK8-jet matched —
//      genMatching/, leadMatching/, subleadMatching/, topMatching/,
//      wMatching/, topMatching02/, wMatching02/, zpMatching/
//      (see kMatchTargets below)
//
// Gen truth (top/W/Z' truth kinematics) is intentionally NOT included
// here — those histograms aren't gated by the HLT jet pT cut at all (the
// gen-truth fill in AK8Analyzer::eventLoop() isn't gated by hltjet/genjet
// pT), so overlaying them across pT thresholds within the same sample
// would just draw N identical curves on top of each other. Use
// sampleOverlayPlotter.C for gen truth comparisons instead — there the
// compared axis is SAMPLE, where the content actually differs.
//
// For every overlay, draws two canvases:
//   - absolute entries
//   - area-normalized (shape comparison)
//
// Usage:
//   root -l overlayPlotter.C

#include <TFile.h>
#include <TH1F.h>
#include <TCanvas.h>
#include <TLegend.h>
#include <TLatex.h>
#include <TStyle.h>
#include <TSystem.h>

#include <vector>
#include <string>
#include <iostream>

// ============================================================
// Configuration — edit here
// ============================================================

// Samples to run this pT-overlay for — one full pass (all collections,
// all pT thresholds, all matching targets) per sample, output to
// output/overlay/<dirname>/.
struct SampleConfig {
    std::string label;    // for CMS label, e.g. "Z' #rightarrow #tau#tau"
    std::string dirname;  // output/<dirname>/pt<X>/<dirname>_pt<X>.root
};

const std::vector<SampleConfig> kSamples = {
    // dirname stays "ZtoTT" (matches output/ZtoTT/... on disk), but the
    // displayed label must NOT say "top" — confirmed via GenDecayFinder
    // (8850/8850 events) that this sample's Z' decays to tau+ tau-, not
    // top/top-bar. See src/GenDecayFinder.h and README section 12.
    { "Z' #rightarrow #tau#tau", "ZtoTT" },
    { "QCD",                     "QCD"   },
    { "TTbar",                   "TTbar" },
};

// pT threshold labels, colors, line styles — this is the "compared" axis
// for this macro (compare sampleOverlayPlotter.C, where the compared axis
// is sample instead). Filepath is NOT stored here since it also depends
// on which sample is currently being processed — see filepathFor().
struct PtConfig {
    std::string label;    // legend label
    int         pt;       // HLT pT threshold [GeV], matches config/cut_config_pt<X>.txt
    Color_t     color;
    Style_t     lineStyle;
};

const std::vector<PtConfig> kPtConfigs = {
    { "p_{T} > 15 GeV",  15,  kBlack,      1 },
    { "p_{T} > 100 GeV", 100, kRed+1,      1 },
    { "p_{T} > 150 GeV", 150, kBlue+1,     1 },
    { "p_{T} > 200 GeV", 200, kGreen+2,    1 },
    { "p_{T} > 300 GeV", 300, kMagenta+1,  1 },
    { "p_{T} > 400 GeV", 400, kOrange+7,   1 },
};

// Jet collections: label (for PDF name), branch prefix in ROOT file
struct CollConfig {
    std::string label;   // safe string for filename
    std::string prefix;  // TDirectory name inside kinematics/
};

const std::vector<CollConfig> kCollections = {
    { "PF",              "hltAK8PFJets"               },
    { "PUPPI",           "hltAK8PFPuppiJets"           },
    { "PUPPI_Corrected", "hltAK8PFPuppiJetsCorrected"  },
    { "CHS",             "hltAK8PFCHSJets"             },
    { "CHS_Corrected",   "hltAK8PFCHSJetsCorrected"    },
    { "SoftDrop",        "hltAK8PFPuppiSoftDropJets"      },
    { "SoftDrop_SubJets","hltAK8PFPuppiSoftDropSubJets"   },
};

// Variables to plot: key (TH1F name suffix), x-axis title
struct VarConfig {
    std::string key;
    std::string xtitle;
};

// (1) Inclusive kinematics — kinematics/<prefix>/<prefix>_<key>
const std::vector<VarConfig> kVariables = {
    { "pt",   "Jet p_{T} [GeV]" },
    { "eta",  "Jet #eta"         },
    { "mass", "Jet Mass [GeV]"   },
};

// (2) Jet multiplicity — kinematics/<prefix>/<prefix>_njet
const std::vector<VarConfig> kMultVariables = {
    { "njet", "AK8 Jet Multiplicity" },
};

// (3) Matched jet variables — <dir>/<prefix>_<matchTag>_matching/<prefix>_<matchTag>_match_<key>
const std::vector<VarConfig> kMatchVariables = {
    { "hlt_pt",   "Matched HLT Jet p_{T} [GeV]" },
    { "hlt_mass", "Matched HLT Jet Mass [GeV]"  },
};

// Kinematics of the subset that's ALSO gen-AK8-jet matched (not just the
// ΔR/fraction cross-check) — see MatchedJetHistos::fillGenAK8CrossMatch().
const std::vector<VarConfig> kMatchGenAK8Variables = {
    { "hlt_pt_genAK8matched",   "Matched HLT Jet p_{T} [GeV] (also Gen AK8-matched)" },
    { "hlt_mass_genAK8matched", "Matched HLT Jet Mass [GeV] (also Gen AK8-matched)"  },
};

struct MatchTargetConfig {
    std::string tag;      // used for output file/dir naming, e.g. "genjet", "top", "w02"
    std::string dirname;  // top-level ROOT directory: "genMatching" / "topMatching" / ...
    std::string label;    // for CMS label / filenames
    // matchTag as passed to MatchedJetHistos's ctor (matches AK8Analyzer's
    // matchTag_) — used to build the ROOT subdirectory name
    // "<prefix>_<matchTag>_matching". Empty for the plain gen-AK8-jet
    // matching (matchHistos_), whose subdirectory is just
    // "<prefix>_matching" with no tag suffix.
    std::string matchTag;
    // Whether hlt_pt_genAK8matched/hlt_mass_genAK8matched exist for this
    // target — only true for top/w/top02/w02/zp (the ones that actually
    // call MatchedJetHistos::fillGenAK8CrossMatch() in AK8Analyzer).
    bool hasGenAK8Subset = true;
};

const std::vector<MatchTargetConfig> kMatchTargets = {
    // Plain gen-AK8-jet matching (matchHistos_ in AK8Analyzer)
    { "genjet", "genMatching",   "GenJet-matched", "",       false },
    // Same gen-AK8-jet matching, but restricted to the leading (rank 0) /
    // subleading (rank 1) HLT jet of each event.
    { "lead",    "leadMatching",    "Leading, GenJet-matched",    "lead",    false },
    { "sublead", "subleadMatching", "Subleading, GenJet-matched", "sublead", false },
    { "top",    "topMatching",   "Top-matched",    "top"   },
    { "w",      "wMatching",     "W-matched",      "w"     },
    // Same top/W matching, but ΔR < dRcut (0.2, same cone as gen-AK8-jet
    // matching) instead of topWDRcut (0.8, AK8 cone) — lets the two
    // working points be compared directly.
    { "top02",  "topMatching02", "Top-matched (#DeltaR<0.2)", "top02" },
    { "w02",    "wMatching02",   "W-matched (#DeltaR<0.2)",   "w02"   },
    { "zp",     "zpMatching",    "Z'-matched",     "zp"    },
};

const std::string kOutDirBase = "output/overlay";

// ============================================================
// Helpers
// ============================================================

std::string filepathFor(const SampleConfig& s, int pt) {
    return "output/" + s.dirname + "/pt" + std::to_string(pt) + "/" +
           s.dirname + "_pt" + std::to_string(pt) + ".root";
}

// Creates `path` (and any missing parent directories) if it doesn't
// already exist. Returns the same path, so it can be used inline.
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

// ============================================================
// Draw one overlay canvas (abs or norm), compared axis = pT threshold.
// `label` is used for the legend header; doesn't have to be a jet-
// collection label (also used for matched-jet collections, e.g.
// "AK8 PF (Top-matched)").
// ============================================================
void drawOverlay(const std::string&            label,
                 const VarConfig&              var,
                 const std::vector<TH1F*>&     histos,   // already styled
                 const std::vector<PtConfig>&  ptcfgs,
                 bool                          normalize,
                 const std::string&            outDir,
                 const std::string&            fileBase,   // e.g. "overlay_PF_top"
                 const std::string&            cmsExtra) { // e.g. "AK8 PF (Top-matched)"

    std::string suffix = normalize ? "norm" : "abs";
    std::string cname  = "c_" + fileBase + "_" + var.key + "_" + suffix;
    TCanvas* c = new TCanvas(cname.c_str(), cname.c_str(), 950, 750);
    c->SetLeftMargin(0.12);
    c->SetBottomMargin(0.12);
    c->SetRightMargin(0.05);
    c->SetLogy();

    // Prepare histos (clone + normalize if needed)
    std::vector<TH1F*> hDraw;
    for (std::size_t i = 0; i < histos.size(); ++i) {
        std::string hname = cname + "_" + ptcfgs[i].label;
        TH1F* h = (TH1F*)histos[i]->Clone(hname.c_str());
        h->SetDirectory(nullptr);
        if (normalize) {
            double integral = h->Integral();
            if (integral > 0.) h->Scale(1.0 / integral);
        }
        h->SetStats(0);
        hDraw.push_back(h);
    }

    // Find global maximum for y-axis range
    double ymax = 0.;
    for (auto* h : hDraw) ymax = std::max(ymax, h->GetMaximum());

    // Draw
    bool first = true;
    for (auto* h : hDraw) {
        h->GetYaxis()->SetRangeUser(
            normalize ? 1e-6 : 0.5,
            ymax * 100.
        );
        h->GetXaxis()->SetTitle(var.xtitle.c_str());
        h->GetYaxis()->SetTitle(normalize ? "a.u." : "Entries");
        h->GetXaxis()->SetTitleSize(0.045);
        h->GetYaxis()->SetTitleSize(0.045);
        h->GetXaxis()->SetTitleOffset(1.1);
        h->GetYaxis()->SetTitleOffset(1.2);
        h->Draw(first ? "HIST" : "HIST SAME");
        first = false;
    }

    // Legend
    TLegend* leg = new TLegend(0.13, 0.68, 0.50, 0.88);
    leg->SetBorderSize(0);
    leg->SetFillStyle(0);
    leg->SetTextSize(0.033);
    leg->SetHeader((label + (normalize ? " (shape)" : " (abs)")).c_str(), "C");
    for (std::size_t i = 0; i < hDraw.size(); ++i)
        leg->AddEntry(hDraw[i], ptcfgs[i].label.c_str(), "l");
    leg->Draw();

    drawCMSLabel(cmsExtra);

    std::string outpath = outDir + "/" + fileBase + "_" + var.key + "_" + suffix + ".pdf";
    c->SaveAs(outpath.c_str());
    std::cout << "  Saved: " << outpath << std::endl;

    // Cleanup clones
    for (auto* h : hDraw) delete h;
    delete c;
}

// Fetches one histogram per pT threshold at `path` from `files`, styles
// them, draws both abs/norm overlays via drawOverlay(), then cleans up.
// Returns false (with a warning) if any file is missing the histogram.
bool fetchAndDraw(const std::vector<TFile*>&    files,
                  const std::vector<PtConfig>&  ptcfgs,
                  const std::string&             path,
                  const std::string&             label,
                  const VarConfig&               var,
                  const std::string&             outDir,
                  const std::string&             fileBase,
                  const std::string&             cmsExtra) {
    std::vector<TH1F*> histos;
    bool ok = true;
    for (std::size_t i = 0; i < files.size(); ++i) {
        TH1F* h = dynamic_cast<TH1F*>(files[i]->Get(path.c_str()));
        if (!h) {
            std::cerr << "  Warning: histogram not found (" << ptcfgs[i].label
                      << "): /" << path << std::endl;
            ok = false;
            break;
        }
        h->SetDirectory(nullptr);
        h->SetLineColor(ptcfgs[i].color);
        h->SetLineStyle(ptcfgs[i].lineStyle);
        h->SetLineWidth(2);
        h->SetFillStyle(0);
        histos.push_back(h);
    }
    if (!ok) { for (auto* h : histos) delete h; return false; }

    drawOverlay(label, var, histos, ptcfgs, false, outDir, fileBase, cmsExtra);
    drawOverlay(label, var, histos, ptcfgs, true,  outDir, fileBase, cmsExtra);

    for (auto* h : histos) delete h;
    return true;
}

// ============================================================
// Main
// ============================================================
void overlayPlotter() {

    // Style
    gStyle->SetOptStat(0);
    gStyle->SetOptTitle(0);
    gStyle->SetPadTickX(1);
    gStyle->SetPadTickY(1);

    if (gSystem->AccessPathName(kOutDirBase.c_str()))
        gSystem->MakeDirectory(kOutDirBase.c_str());

    for (const auto& sample : kSamples) {
        std::cout << "=== Sample: " << sample.label << " ===" << std::endl;

        // Open all ROOT files upfront (one per pT threshold, this sample)
        std::vector<TFile*> files;
        bool allOpen = true;
        for (const auto& pc : kPtConfigs) {
            std::string fp = filepathFor(sample, pc.pt);
            TFile* f = TFile::Open(fp.c_str());
            if (!f || f->IsZombie()) {
                std::cerr << "Warning: cannot open " << fp
                          << " — skipping sample=" << sample.label << std::endl;
                allOpen = false;
                break;
            }
            files.push_back(f);
            std::cout << "  Opened: " << fp << std::endl;
        }
        if (!allOpen) {
            for (auto* f : files) if (f) f->Close();
            continue;
        }

        // Category subdirectories under output/overlay/<sample>/, so PDFs
        // don't all land in one flat folder. Matching subdirs
        // (matching_genjet, matching_top, ...) are created on demand from
        // kMatchTargets below.
        const std::string sampleOutDir = ensureDir(kOutDirBase + "/" + sample.dirname);
        const std::string dKin  = ensureDir(sampleOutDir + "/kinematics");
        const std::string dMult = ensureDir(sampleOutDir + "/multiplicity");

        // Sample name prefixed onto every CMS-label "extra" string below,
        // so PDFs opened out of context (e.g. side by side) are still
        // identifiable.
        const std::string samplePfx = sample.label + ", ";

        for (const auto& coll : kCollections) {
            // (1) Inclusive kinematics
            for (const auto& var : kVariables) {
                std::string path = "kinematics/" + coll.prefix + "/" + coll.prefix + "_" + var.key;
                fetchAndDraw(files, kPtConfigs, path, "AK8 " + coll.label, var, dKin,
                            "overlay_" + coll.label,
                            samplePfx + "AK8 " + coll.label);
            }
            // (2) Jet multiplicity
            for (const auto& var : kMultVariables) {
                std::string path = "kinematics/" + coll.prefix + "/" + coll.prefix + "_" + var.key;
                fetchAndDraw(files, kPtConfigs, path, "AK8 " + coll.label, var, dMult,
                            "overlay_" + coll.label,
                            samplePfx + "AK8 " + coll.label);
            }
            // (3) Gen AK8/top/W/Z'-matched jet variables, plus (for the
            // top/W/Z' targets only) the subset that's ALSO gen-AK8-jet
            // matched (kMatchGenAK8Variables)
            for (const auto& mt : kMatchTargets) {
                const std::string dMatch = ensureDir(sampleOutDir + "/matching_" + mt.tag);
                std::string dirTag = mt.matchTag.empty() ? coll.prefix
                                                          : (coll.prefix + "_" + mt.matchTag);
                for (const auto& var : kMatchVariables) {
                    std::string path = mt.dirname + "/" + dirTag + "_matching/" +
                                       dirTag + "_match_" + var.key;
                    fetchAndDraw(files, kPtConfigs, path,
                                "AK8 " + coll.label + " (" + mt.label + ")", var, dMatch,
                                "overlay_" + coll.label + "_" + mt.tag,
                                samplePfx + "AK8 " + coll.label + " (" + mt.label + ")");
                }
                if (!mt.hasGenAK8Subset) continue;
                for (const auto& var : kMatchGenAK8Variables) {
                    std::string path = mt.dirname + "/" + dirTag + "_matching/" +
                                       dirTag + "_match_" + var.key;
                    fetchAndDraw(files, kPtConfigs, path,
                                "AK8 " + coll.label + " (" + mt.label + ", also Gen AK8-matched)", var, dMatch,
                                "overlay_" + coll.label + "_" + mt.tag,
                                samplePfx + "AK8 " + coll.label + " (" + mt.label + ", also Gen AK8-matched)");
                }
            }
        }

        for (auto* f : files) f->Close();
    }

    std::cout << "\n[overlayPlotter] Done. Output in: " << kOutDirBase << "/<sample>/" << std::endl;
}
