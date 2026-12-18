// sampleOverlayPlotter.C
// Overlay AK8 jet distributions across SAMPLES (QCD / TTbar).
// Companion to overlayPlotter.C, which instead overlays pT thresholds
// within a single sample.
//
// Covers four kinds of content, all read back from the ROOT files
// AK8Analyze writes (see src/AK8Analyzer.cpp / src/AK8Plotter.cpp for the
// directory structure this mirrors):
//   1) Inclusive kinematics (pt, eta, mass)      — kinematics/<prefix>/
//   2) Jet multiplicity (njet)                    — kinematics/<prefix>/
//   3) Gen top/W/Z' truth-matched jet pt & mass, at both ΔR working points
//      (0.8 AK8-cone and 0.2 gen-AK8-cone), plus the subset that's ALSO
//      gen-AK8-jet matched — topMatching/, wMatching/, topMatching02/,
//      wMatching02/, zpMatching/ (see kMatchTargets)
//   4) Gen truth top/W/Z' kinematics (pt/y/phi/E/mass) — genTruth/
//
// (1)-(3) are looped over HLT pT threshold, since the underlying
// histograms depend on the "hltjet pt" cut. (4) is NOT — the gen truth
// fill in AK8Analyzer::eventLoop() isn't gated by hltjet/genjet pt at all
// (only by the currently-trivial EventSelector::passEvent()), so its
// content is identical across pT thresholds for a given sample. Looping
// it over pT would just produce N identical copies, so it's drawn once
// from a single reference pT file instead (see kGenTruthRefPt below).
//
// For every overlay, draws two canvases:
//   - absolute entries
//   - area-normalized (shape comparison)
//
// Usage:
//   root -l sampleOverlayPlotter.C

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

// Samples to overlay: legend label, output subdirectory name, color
struct SampleConfig {
    std::string label;    // legend label
    std::string dirname;  // output/<dirname>/pt<X>/<dirname>_pt<X>.root
    Color_t     color;
    Style_t     lineStyle;
};

const std::vector<SampleConfig> kSamples = {
    { "QCD",                     "QCD",   kRed+1,   1 },
    { "t#bar{t}",                "TTbar", kBlue+1,  1 },
    // Restored for the cross-process collection-shape check (does the
    // PF/PUPPI/CHS/SoftDrop mass-shape pattern repeat regardless of
    // physics process?) — dirname stays "ZtoTT" (matches output/ZtoTT/...
    // on disk), but the label says what it actually decays to (confirmed
    // Z'->tau+tau-, see src/GenDecayFinder.h / README section 12).
    { "Z' #rightarrow #tau#tau", "ZtoTT", kBlack,   1 },
    { "X #rightarrow HH",        "XtoHH_MX500to1000", kGreen+2, 1 },
};

// HLT pT thresholds to loop over (kinematics/multiplicity/matching only —
// see file header for why gen truth is NOT looped over these).
const std::vector<int> kPtCuts = { 15, 100, 150, 200, 300, 400 };

// Which pT threshold's file to source the gen truth (top/W/Z') plots
// from. Any value in kPtCuts works identically (see file header) — 15 is
// just the loosest/most-inclusive choice.
const int kGenTruthRefPt = 15;

// Jet collections: label (for PDF name), branch prefix in ROOT file
struct CollConfig {
    std::string label;
    std::string prefix;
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

// (3) Gen top/W truth-matched jet variables —
//     <dir>/<prefix>_<tag>_matching/<prefix>_<tag>_match_<key>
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
    // matchTag_) — used to build the ROOT subdirectory name "<prefix>_<matchTag>_matching".
    // Empty for the plain gen-AK8-jet matching (matchHistos_), whose
    // subdirectory is just "<prefix>_matching" with no tag suffix — do NOT
    // confuse this with `tag` above, which is never empty (it's also used
    // for output filenames/dirs).
    std::string matchTag;
    // Whether hlt_pt_genAK8matched/hlt_mass_genAK8matched exist for this
    // target — only true for top/w/top02/w02/zp (the ones that actually
    // call MatchedJetHistos::fillGenAK8CrossMatch() in AK8Analyzer). Plain
    // GenJet matching and lead/sublead gen-AK8 matching don't have this
    // cross-check (it would be self-referential / not computed).
    bool hasGenAK8Subset = true;
};

const std::vector<MatchTargetConfig> kMatchTargets = {
    // Plain gen-AK8-jet matching (matchHistos_ in AK8Analyzer) — matchTag
    // is "" since this is the original/default MatchedJetHistos usage, so
    // its ROOT subdirectory has no tag suffix.
    { "genjet", "genMatching",   "GenJet-matched", "",       false },
    // Same gen-AK8-jet matching, but restricted to the leading (rank 0) /
    // subleading (rank 1) HLT jet of each event — see
    // AK8Analyzer::bookRankedMatching()/leadMatchHistos_/subleadMatchHistos_.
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
    // Gen Higgs (pdgId=25) matching — added for XtoHH_MX500to1000.
    { "higgs",  "higgsMatching", "Higgs-matched",  "higgs" },
};

// (4) Gen truth top/W/Z' kinematics — genTruth/<prefix>/<prefix>_<key>
struct GenTruthConfig {
    std::string label;   // for CMS label / filenames: "Gen Top", "Gen W", "Gen Z'"
    std::string prefix;  // matches AK8Analyzer's genTopCol_/genWCol_/genZpCol_ prefix
};

const std::vector<GenTruthConfig> kGenTruthParticles = {
    { "Gen Top",   "genTop"    },
    { "Gen W",     "genW"      },
    { "Gen Z'",    "genZprime" },
    { "Gen Higgs", "genHiggs"  },
};

const std::vector<VarConfig> kGenTruthVariables = {
    { "pt",   "p_{T} [GeV]"   },
    { "y",    "Rapidity y"    },
    { "phi",  "#phi [rad]"    },
    { "E",    "Energy [GeV]"  },
    { "mass", "Mass [GeV]"    },
};

const std::string kOutDirBase = "output/sampleOverlay";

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
// Draw one overlay canvas (abs or norm), compared axis = sample.
// `label` is used for the canvas name / legend header / output filename;
// it doesn't have to be a jet-collection label — also used for gen truth
// particles ("Gen Top", ...) and matched-jet collections ("PF Top-matched", ...).
// ============================================================
void drawOverlay(const std::string&               label,
                 const VarConfig&                 var,
                 const std::vector<TH1F*>&        histos,   // already styled
                 const std::vector<SampleConfig>& samples,
                 bool                              normalize,
                 const std::string&                outDir,
                 const std::string&                fileBase,   // e.g. "sampleOverlay_PF_top"
                 const std::string&                cmsExtra) { // e.g. "AK8 PF (Top-matched)"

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
        std::string hname = cname + "_" + samples[i].dirname;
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
    TLegend* leg = new TLegend(0.62, 0.68, 0.90, 0.88);
    leg->SetBorderSize(0);
    leg->SetFillStyle(0);
    leg->SetTextSize(0.033);
    leg->SetHeader((label + (normalize ? " (shape)" : " (abs)")).c_str(), "C");
    for (std::size_t i = 0; i < hDraw.size(); ++i)
        leg->AddEntry(hDraw[i], samples[i].label.c_str(), "l");
    leg->Draw();

    drawCMSLabel(cmsExtra);

    std::string outpath = outDir + "/" + fileBase + "_" + var.key + "_" + suffix + ".pdf";
    c->SaveAs(outpath.c_str());
    std::cout << "  Saved: " << outpath << std::endl;

    // Cleanup clones
    for (auto* h : hDraw) delete h;
    delete c;
}

// Fetches one histogram per sample at `path` from `files`, styles them,
// draws both abs/norm overlays via drawOverlay(), then cleans up.
// Returns false (with a warning) if any sample is missing the histogram.
bool fetchAndDraw(const std::vector<TFile*>&       files,
                  const std::vector<SampleConfig>& samples,
                  const std::string&                path,
                  const std::string&                label,
                  const VarConfig&                  var,
                  const std::string&                outDir,
                  const std::string&                fileBase,
                  const std::string&                cmsExtra) {
    std::vector<TH1F*> histos;
    bool ok = true;
    for (std::size_t i = 0; i < files.size(); ++i) {
        TH1F* h = dynamic_cast<TH1F*>(files[i]->Get(path.c_str()));
        if (!h) {
            std::cerr << "  Warning: histogram not found: "
                      << samples[i].dirname << ":/" << path << std::endl;
            ok = false;
            break;
        }
        h->SetDirectory(nullptr);
        h->SetLineColor(samples[i].color);
        h->SetLineStyle(samples[i].lineStyle);
        h->SetLineWidth(2);
        h->SetFillStyle(0);
        histos.push_back(h);
    }
    if (!ok) { for (auto* h : histos) delete h; return false; }

    drawOverlay(label, var, histos, samples, false, outDir, fileBase, cmsExtra);
    drawOverlay(label, var, histos, samples, true,  outDir, fileBase, cmsExtra);

    for (auto* h : histos) delete h;
    return true;
}

// ============================================================
// Main
// ============================================================
void sampleOverlayPlotter() {

    // Style
    gStyle->SetOptStat(0);
    gStyle->SetOptTitle(0);
    gStyle->SetPadTickX(1);
    gStyle->SetPadTickY(1);

    if (gSystem->AccessPathName(kOutDirBase.c_str()))
        gSystem->MakeDirectory(kOutDirBase.c_str());

    // ------------------------------------------------------------
    // (1)-(3): pT-dependent content
    // ------------------------------------------------------------
    for (int pt : kPtCuts) {
        std::string outDir = kOutDirBase + "/pt" + std::to_string(pt);
        if (gSystem->AccessPathName(outDir.c_str()))
            gSystem->MakeDirectory(outDir.c_str());

        // Open one ROOT file per sample for this pT threshold
        std::vector<TFile*> files;
        bool allOpen = true;
        for (const auto& s : kSamples) {
            std::string fp = filepathFor(s, pt);
            TFile* f = TFile::Open(fp.c_str());
            if (!f || f->IsZombie()) {
                std::cerr << "Warning: cannot open " << fp
                          << " — skipping pt=" << pt << std::endl;
                allOpen = false;
                break;
            }
            files.push_back(f);
        }
        if (!allOpen) {
            for (auto* f : files) if (f) f->Close();
            continue;
        }

        std::cout << "=== pT > " << pt << " GeV ===" << std::endl;
        for (const auto& s : kSamples)
            std::cout << "  " << s.label << " : " << filepathFor(s, pt) << std::endl;

        // Category subdirectories under output/sampleOverlay/pt<X>/, so
        // ~100+ PDFs per pT don't all land in one flat folder. Matching
        // subdirs (matching_top, matching_w, matching_top02, matching_w02,
        // matching_zp) are created on demand from kMatchTargets below.
        const std::string dKin  = ensureDir(outDir + "/kinematics");
        const std::string dMult = ensureDir(outDir + "/multiplicity");

        for (const auto& coll : kCollections) {
            // (1) Inclusive kinematics
            for (const auto& var : kVariables) {
                std::string path = "kinematics/" + coll.prefix + "/" + coll.prefix + "_" + var.key;
                fetchAndDraw(files, kSamples, path, "AK8 " + coll.label, var, dKin,
                            "sampleOverlay_" + coll.label,
                            Form("AK8 %s, p_{T} > %d GeV", coll.label.c_str(), pt));
            }
            // (2) Jet multiplicity
            for (const auto& var : kMultVariables) {
                std::string path = "kinematics/" + coll.prefix + "/" + coll.prefix + "_" + var.key;
                fetchAndDraw(files, kSamples, path, "AK8 " + coll.label, var, dMult,
                            "sampleOverlay_" + coll.label,
                            Form("AK8 %s, p_{T} > %d GeV", coll.label.c_str(), pt));
            }
            // (3) Gen top/W/Z'/GenJet-matched jet variables, plus (for the
            // top/W/Z' targets only) the subset that's ALSO gen-AK8-jet
            // matched (kMatchGenAK8Variables)
            for (const auto& mt : kMatchTargets) {
                const std::string dMatch = ensureDir(outDir + "/matching_" + mt.tag);
                std::string dirTag = mt.matchTag.empty() ? coll.prefix
                                                          : (coll.prefix + "_" + mt.matchTag);
                for (const auto& var : kMatchVariables) {
                    std::string path = mt.dirname + "/" + dirTag + "_matching/" +
                                       dirTag + "_match_" + var.key;
                    fetchAndDraw(files, kSamples, path,
                                "AK8 " + coll.label + " (" + mt.label + ")", var, dMatch,
                                "sampleOverlay_" + coll.label + "_" + mt.tag,
                                Form("AK8 %s (%s), p_{T} > %d GeV",
                                     coll.label.c_str(), mt.label.c_str(), pt));
                }
                // hlt_pt_genAK8matched/hlt_mass_genAK8matched only exist
                // for top/W/Z' matching (filled via fillGenAK8CrossMatch).
                if (!mt.hasGenAK8Subset) continue;
                for (const auto& var : kMatchGenAK8Variables) {
                    std::string path = mt.dirname + "/" + dirTag + "_matching/" +
                                       dirTag + "_match_" + var.key;
                    fetchAndDraw(files, kSamples, path,
                                "AK8 " + coll.label + " (" + mt.label + ", also Gen AK8-matched)", var, dMatch,
                                "sampleOverlay_" + coll.label + "_" + mt.tag,
                                Form("AK8 %s (%s, also Gen AK8-matched), p_{T} > %d GeV",
                                     coll.label.c_str(), mt.label.c_str(), pt));
                }
            }
        }

        for (auto* f : files) f->Close();
    }

    // ------------------------------------------------------------
    // (4) Gen truth top/W/Z' kinematics — NOT pT-dependent (see file
    // header), drawn once from kGenTruthRefPt's files into their own
    // subdirectory rather than inside the pT loop above.
    // ------------------------------------------------------------
    {
        std::string outDir = kOutDirBase + "/genTruth";
        if (gSystem->AccessPathName(outDir.c_str()))
            gSystem->MakeDirectory(outDir.c_str());

        std::vector<TFile*> files;
        bool allOpen = true;
        for (const auto& s : kSamples) {
            std::string fp = filepathFor(s, kGenTruthRefPt);
            TFile* f = TFile::Open(fp.c_str());
            if (!f || f->IsZombie()) {
                std::cerr << "Warning: cannot open " << fp
                          << " — skipping gen truth overlay" << std::endl;
                allOpen = false;
                break;
            }
            files.push_back(f);
        }

        if (allOpen) {
            std::cout << "=== Gen truth (from pt" << kGenTruthRefPt << " files) ===" << std::endl;
            for (const auto& part : kGenTruthParticles) {
                const std::string dPart = ensureDir(outDir + "/" + part.prefix);
                for (const auto& var : kGenTruthVariables) {
                    std::string path = "genTruth/" + part.prefix + "/" + part.prefix + "_" + var.key;
                    fetchAndDraw(files, kSamples, path, part.label, var, dPart,
                                "sampleOverlay_" + part.prefix,
                                part.label.c_str());
                }
            }
        }
        for (auto* f : files) if (f) f->Close();
    }

    std::cout << "\n[sampleOverlayPlotter] Done. Output in: " << kOutDirBase << "/" << std::endl;
}
