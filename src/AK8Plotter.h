#ifndef AK8PLOTTER_H
#define AK8PLOTTER_H

#include "GenDecayFinder.h"
#include "GenParentFinder.h"
#include "HistoDefs.h"
#include "JetCollection.h"
#include "MatchedJetHistos.h"

#include <TLatex.h>

#include <string>
#include <vector>

class TCanvas;

// ============================================================
// AK8Plotter
//   Pure drawing class. Does NOT inherit JMETree and does NOT run
//   an event loop or fill any histogram — it only reads back
//   histograms that AK8Analyzer already booked, filled, and wrote
//   to a ROOT file, then draws PDFs from them.
//
//   Run AK8Analyzer first to produce the ROOT file. AK8Plotter can
//   then be pointed at any ROOT file with the expected
//   kinematics/<prefix>/ and genMatching/<prefix>_matching/
//   structure, independent of when/how it was produced — e.g. you
//   can re-run just the plotting step without re-running the
//   (slow) event loop.
// ============================================================
class AK8Plotter {
public:
    AK8Plotter() = default;

    // Opens rootIn, reads back histograms, draws all PDFs into outDir.
    // outDir must already exist. Returns false if rootIn cannot be
    // opened or is missing the expected structure.
    bool run(const std::string& rootIn, const std::string& outDir);

private:
    std::vector<HistoDef>         kinDefs_;
    std::vector<HistoDef>         multDefs_;        // just "njet"
    std::vector<JetCollection>    kinCols_;         // inclusive
    std::vector<JetCollection>    leadCols_;        // leading jet only
    std::vector<JetCollection>    subleadCols_;     // subleading jet only
    std::vector<MatchedJetHistos> matchHistos_;
    std::vector<MatchedJetHistos> leadMatchHistos_;    // gen-AK8 matching, leading jet only
    std::vector<MatchedJetHistos> subleadMatchHistos_; // gen-AK8 matching, subleading jet only
    std::vector<MatchedJetHistos> topMatchHistos_;  // gen top/tbar matching
    std::vector<MatchedJetHistos> wMatchHistos_;    // gen W+/W- matching
    std::vector<MatchedJetHistos> zpMatchHistos_;   // gen Z' matching
    std::vector<MatchedJetHistos> topMatchHistos02_; // same, ΔR < dRcut_ (0.2)
    std::vector<MatchedJetHistos> wMatchHistos02_;
    std::vector<MatchedJetHistos> higgsMatchHistos_; // gen Higgs (pdgId=25) matching, ΔR < topWDRcut_
    TH1F*                         genInventoryHisto_ = nullptr;
    TH1F*                         genInventoryAllHisto_ = nullptr;  // status-agnostic count

    // Gen truth kinematics (pt/y/phi/E/mass) — must stay in sync with
    // AK8Analyzer's genTopCol_/genWCol_/genZpCol_.
    std::vector<HistoDef> genTopDefs_;
    std::vector<HistoDef> genWDefs_;
    std::vector<HistoDef> genZpDefs_;
    std::vector<HistoDef> genHiggsDefs_;
    JetCollection genTopCol_  {"Gen Top",   "genTop",      kAzure+2,  1, true};
    JetCollection genWCol_    {"Gen W",     "genW",        kOrange+7,1, true};
    JetCollection genZpCol_   {"Gen Z'",    "genZprime",   kViolet+1,1, true};
    JetCollection genHiggsCol_{"Gen Higgs", "genHiggs",    kTeal+2,  1, true};

    // Z' decay-product finder — must stay in sync with AK8Analyzer's copy
    // (same ctor args). See src/GenDecayFinder.h.
    GenDecayFinder zpDecayFinder_{
        "Z'", 32,
        { {"#splitline{#tau^{-}}{(15)}", 15}, {"#splitline{#tau^{+}}{(-15)}", -15} },
        "Gen Tau", "genTau", 15, kViolet+2
    };
    std::vector<HistoDef> genTauDefs_;
    bool hasZpDecay_ = false;

    // Higgs / Top decay-product finders — must stay in sync with
    // AK8Analyzer's copies (same ctor args). See src/GenDecayFinder.h and
    // src/AK8Analyzer.h's comments for the empirical decay-channel
    // breakdown that motivated the Higgs category list.
    GenDecayFinder higgsDecayFinder_{
        "Higgs", 25,
        { {"#splitline{b}{(5)}",        5},  {"#splitline{#bar{b}}{(-5)}",  -5},
          {"#splitline{c}{(4)}",        4},  {"#splitline{#bar{c}}{(-4)}",  -4},
          {"#splitline{s}{(3)}",        3},  {"#splitline{#bar{s}}{(-3)}",  -3},
          {"#splitline{u}{(2)}",        2},  {"#splitline{#bar{u}}{(-2)}",  -2},
          {"#splitline{d}{(1)}",        1},  {"#splitline{#bar{d}}{(-1)}",  -1},
          {"#splitline{#tau^{-}}{(15)}",15}, {"#splitline{#tau^{+}}{(-15)}",-15},
          {"#splitline{#mu^{-}}{(13)}", 13}, {"#splitline{#mu^{+}}{(-13)}", -13},
          {"#splitline{e^{-}}{(11)}",   11}, {"#splitline{e^{+}}{(-11)}",   -11},
          {"#splitline{g}{(21)}",       21} },
        "Gen b (from H)", "genBfromHiggs", 5, kSpring+2
    };
    std::vector<HistoDef> genBfromHiggsDefs_;
    bool hasHiggsDecay_ = false;

    GenDecayFinder topDecayFinder_{
        "Top", 6,
        { {"#splitline{W^{+}}{(24)}", 24}, {"#splitline{W^{-}}{(-24)}", -24},
          {"#splitline{b}{(5)}",       5}, {"#splitline{#bar{b}}{(-5)}", -5} },
        "Gen W (from t)", "genWfromTop", 24, kOrange+3
    };
    std::vector<HistoDef> genWfromTopDefs_;
    bool hasTopDecay_ = false;

    // Discovers what actually produces the Higgs (see
    // src/GenParentFinder.h) — must stay in sync with AK8Analyzer's copy
    // (same ctor args). No "define" step needed: unlike genHiggsDefs_
    // above, its histogram bins aren't declared up front.
    GenParentFinder higgsParentFinder_{"Higgs", 25};
    bool hasHiggsParentInventory_ = false;

    // Run metadata read back from the ROOT file (written by
    // AK8Analyzer::saveROOT). Falls back to these defaults if a given
    // ROOT file predates that metadata.
    double   hltJetPtMin_   = -1.;
    double   genJetPtMin_   = -1.;
    double   dRcut_         = 0.2;
    double   topWDRcut_     = 0.8;
    double   nEventsPassed_ = -1.;  // -1 = unknown (predates this metadata)

    // False for ROOT files written before the corresponding feature
    // existed — loadFromFile() sets these, run() uses them to skip PDFs.
    bool hasRankedKinematics_ = false;
    bool hasMultiplicity_     = false;
    bool hasRankedMatching_   = false;
    bool hasTopWMatching_     = false;
    bool hasTopWMatching02_   = false;
    bool hasZpMatching_       = false;
    bool hasHiggsMatching_    = false;
    bool hasGenInventory_     = false;
    bool hasGenInventoryAll_  = false;
    bool hasGenTruth_         = false;

    void setupStyle();

    // Repositions the TPaveStats that TH1::Draw()+SetStats(kTRUE) creates
    // for h (found via h->FindObject("stats") after an explicit c.Update()
    // forces it into existence) to the given NDC box, so it doesn't
    // overlap the CMS label / legend / annotation text this codebase
    // already draws in the default top-right corner. No-op if no stats
    // box exists (e.g. gStyle->SetOptStat(0) wasn't temporarily raised).
    void placeStatsBox(TCanvas& c, TH1* h,
                       double x1, double y1, double x2, double y2);

    // Collection lists — must stay in sync with what
    // AK8Analyzer::bookKinematics()/bookRankedKinematics()/bookMultiplicity()/
    // bookMatching()/bookTopWMatching() write out.
    void defineKinematics();
    void defineRankedKinematics();
    void defineMultiplicity();
    void defineMatching();
    // Books leadMatchHistos_/subleadMatchHistos_ — same 7 HLT collections/
    // colors as defineMatching(), matched against gen AK8 jet but
    // restricted to the leading (rank 0) / subleading (rank 1) HLT jet.
    void defineRankedMatching();
    void defineTopWMatching();
    // Books topMatchHistos02_/wMatchHistos02_ — same 7 HLT collections/
    // colors as defineTopWMatching(), matched with ΔR < dRcut_ (0.2)
    // instead of topWDRcut_ (0.8).
    void defineTopWMatching02();
    // Books zpMatchHistos_ — same 7 HLT collections/colors, matched
    // against gen Z' instead.
    void defineZpMatching();
    // Books higgsMatchHistos_ — same 7 HLT collections/colors, matched
    // against gen Higgs (pdgId=25) instead.
    void defineHiggsMatching();
    // Sets genTopDefs_/genWDefs_/genZpDefs_ (genTopCol_/genWCol_/genZpCol_
    // themselves are constructed via in-class member initializers).
    void defineGenTruthKinematics();
    // Sets genTauDefs_ (zpDecayFinder_ itself is constructed via an
    // in-class member initializer, same ctor args as AK8Analyzer's copy).
    void defineZpDecayFinder();
    // Sets genBfromHiggsDefs_ (higgsDecayFinder_ itself is constructed via
    // an in-class member initializer, same ctor args as AK8Analyzer's copy).
    void defineHiggsDecayFinder();
    // Sets genWfromTopDefs_ (topDecayFinder_ itself is constructed via an
    // in-class member initializer, same ctor args as AK8Analyzer's copy).
    void defineTopDecayFinder();

    // Reads run metadata + all histograms from rootIn.
    bool loadFromFile(const std::string& rootIn);

    // --- Drawing ---
    void drawCMSLabel(TLatex& latex, const std::string& extra = "") const;

    // cols: which collection set to overlay (kinCols_/leadCols_/subleadCols_).
    // fileTag: "" for the inclusive/original filename, else inserted into
    //   the filename, e.g. "leading" -> AK8_kin_leading_pt_overlay.pdf.
    // titleExtra: text drawn in the CMS label's top-right corner.
    void drawKinOverlay(const HistoDef& def, const std::string& outDir,
                        std::vector<JetCollection>& cols,
                        const std::string& fileTag,
                        const std::string& titleExtra);
    // labelPrefix: text prepended to col.label() in the CMS label corner
    //   (default "AK8 " for jet collections; pass "" for gen truth
    //   objects whose label already reads e.g. "Gen Top").
    void drawKinSingle (const HistoDef& def, JetCollection& col,
                        const std::string& outDir,
                        const std::string& labelPrefix = "AK8 ");

    // Gen particle inventory (t/tbar/W+/W-/Z' counting histogram). histo:
    // genInventoryHisto_ (last-copy-only) or genInventoryAllHisto_
    // (status-agnostic). fileName/titleExtra distinguish the two PDFs.
    void drawGenInventory(TH1F* histo, const std::string& outDir,
                          const std::string& fileName,
                          const std::string& titleExtra);

    // histos: which matched-histogram set to draw (matchHistos_/
    //   topMatchHistos_/wMatchHistos_).
    // drCutVal: the ΔR cut value actually used for that set (dRcut_ for
    //   gen-AK8 matching, topWDRcut_ for top/W matching).
    // fileTag: "" for the original/gen-AK8 filenames, else inserted into
    //   the filename (e.g. "top" -> AK8Match_top_<label>_dR.pdf).
    // labelSuffix/titleExtra: text appended to the CMS label.
    // keyAll/keyCut: which pair of "before cut"/"after cut" ΔR histograms
    //   to draw — defaults ("dR_all"/"dR") give the original gen-jet (or
    //   top/W/Z') matching plot. Pass ("dR_genAK8_all"/"dR_genAK8") to draw
    //   the cross-check "is this top/W/Z'-matched jet ALSO gen-AK8-jet
    //   matched" plot instead (same histos, different key pair).
    // namePart: inserted into the filename in place of "dR" so the two
    //   variants don't collide, e.g. "genAK8dR" -> AK8Match_top_PF_genAK8dR.pdf.
    void drawDRPlots(std::vector<MatchedJetHistos>& histos,
                     const std::string& outDir, double drCutVal,
                     const std::string& fileTag, const std::string& labelSuffix,
                     const std::string& keyAll = "dR_all",
                     const std::string& keyCut = "dR",
                     const std::string& namePart = "dR");
    void draw1DMatchOverlay(const std::string& key,
                            std::vector<MatchedJetHistos>& histos,
                            const std::string& outDir,
                            const std::string& fileTag,
                            const std::string& titleExtra);
    // Same content as draw1DMatchOverlay, but one collection at a time
    // (with a stat box) instead of overlaid across the whole set — the
    // per-collection counterpart, same relationship drawKinSingle has to
    // drawKinOverlay. fileTag/labelSuffix follow the same convention as
    // drawDRPlots/draw2D; filename: AK8Match[_<fileTag>]_<label>_<key>.pdf.
    void drawMatchSingle(const std::string& key, MatchedJetHistos& mh,
                         const std::string& outDir,
                         const std::string& fileTag,
                         const std::string& labelSuffix);
    void draw2D(const std::string& key, MatchedJetHistos& mh,
               const std::string& outDir,
               const std::string& fileTag, const std::string& labelSuffix);
};

#endif // AK8PLOTTER_H
