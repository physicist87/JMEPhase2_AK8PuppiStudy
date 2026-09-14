#ifndef MATCHEDJETHODHISTOS_H
#define MATCHEDJETHODHISTOS_H

#include <TH1F.h>
#include <TH2F.h>
#include <TDirectory.h>
#include <Rtypes.h>

#include <string>
#include <map>

// ============================================================
// MatchedJetHistos
//   Owns 1D and 2D histograms for one HLT collection matched against
//   some reference 4-vector: closest gen AK8 jet by default, but the
//   same class is reused for gen-top/gen-W matching (the reference
//   doesn't have to be a "jet" — it just needs pt/eta/phi/mass).
//
// 1D histograms:
//   dR_all   : ΔR to closest reference object (before dR cut)
//   dR       : ΔR of matched pairs             (after  dR cut)
//   hlt_pt, hlt_mass, gen_pt, gen_mass  (key names kept as "gen_*" for
//     backward compatibility even when the reference is a top/W parton —
//     see refLabel_/refShort_ for the axis-title text actually shown)
//
// 2D histograms:
//   hlt_mass_vs_hlt_pt      : HLT mass vs HLT pT
//   hlt_mass_vs_gen_pt      : HLT mass vs reference pT
//   pt_response_vs_gen_pt   : pT_HLT/pT_ref vs reference pT
//   mass_response_vs_gen_pt : mass_HLT/mass_ref vs reference pT
// ============================================================
class MatchedJetHistos {
public:
    // refLabel/refShort control only axis-title text (e.g. "Gen Jet"/"Gen"
    // vs "Gen Top"/"Top" vs "Gen W"/"W") — defaults reproduce the original
    // gen-AK8-jet-matching behavior exactly.
    //
    // matchTag, if non-empty, is inserted into the output directory/
    // histogram names as "<prefix>_<matchTag>_matching" / "..._match_<key>"
    // instead of the plain "<prefix>_matching" / "..._match_<key>", so
    // e.g. top-matching and W-matching histos for the same jet collection
    // don't collide with each other or with the plain gen-AK8 matching
    // histos. prefix() still returns the bare jet-collection prefix
    // (unaffected by matchTag) so callers can keep using it to look up
    // branches for that jet collection.
    MatchedJetHistos(const std::string& label,
                     const std::string& prefix,
                     Color_t            color,
                     Style_t            lineStyle = 1,
                     const std::string& refLabel  = "Gen Jet",
                     const std::string& refShort  = "Gen",
                     const std::string& matchTag  = "");

    void book();

    // Fill ΔR to closest gen jet (before dRcut is applied)
    void fillPreMatch(double hlt_eta, double hlt_phi,
                      double gen_eta, double gen_phi);

    // Fill all histograms for a matched pair (after dRcut is satisfied)
    void fillPair(double hlt_pt,  double hlt_eta,
                  double hlt_phi, double hlt_mass,
                  double gen_pt,  double gen_eta,
                  double gen_phi, double gen_mass);

    // Fill "n_matched" once per event: how many jets in this collection
    // ended up matched (passed fillPair) in that event. Distinct from
    // JetCollection's "njet" (which counts every jet passing the pT cut,
    // regardless of whether it matched).
    void fillMultiplicity(double n);

    // Cross-check for top/W/Z'-matching MatchedJetHistos objects: for a
    // jet that was already matched to a gen top/W/Z' (fillPair already
    // called), is it ALSO gen-AK8-jet matched (i.e. does the closest gen
    // AK8 jet fall within genAK8DRcut)? Fills "dR_genAK8_all" always, and
    // "dR_genAK8" only if ΔR < genAK8DRcut — same before/after-cut pattern
    // as fillPreMatch/fillPair, just against a different reference. When
    // the ΔR<genAK8DRcut condition is met, also fills "hlt_pt_genAK8matched"/
    // "hlt_mass_genAK8matched" — the actual kinematics of the subset that's
    // both top/W/Z'-matched AND gen-AK8-jet-matched (not just the ΔR shape).
    // Not meaningful for matchHistos_ itself (the reference already IS the
    // gen AK8 jet there), so callers only use this for top/W/Z' matching.
    void fillGenAK8CrossMatch(double hlt_pt,  double hlt_mass,
                              double hlt_eta, double hlt_phi,
                              double genak8_eta, double genak8_phi,
                              double genAK8DRcut);

    TH1F* h1(const std::string& key);
    TH2F* h2(const std::string& key);

    // Write all 1D and 2D histograms into a subdirectory of dir.
    void writeHistos(TDirectory* dir);

    // Read already-filled histograms back from the "<prefix>_matching"
    // subdirectory of dir (inverse of writeHistos). Used by AK8Plotter,
    // which never fills histograms itself. Discovers keys by scanning
    // the subdirectory rather than assuming a fixed list, so it stays
    // correct if book() ever adds/removes a histogram. Returns false if
    // the subdirectory is missing or no histograms were found.
    bool readHistos(TDirectory* dir);

    const std::string& label()  const { return label_;  }
    const std::string& prefix() const { return prefix_; }
    Color_t            color()  const { return color_;  }

private:
    std::string label_;
    std::string prefix_;
    Color_t     color_;
    Style_t     lineStyle_;
    std::string refLabel_;  // long form, e.g. "Gen Top"
    std::string refShort_;  // short form, e.g. "Top" (used in ratio subscripts)
    std::string matchTag_;  // "", "top", "w", ...
    std::string dirTag_;    // prefix_ (+ "_" + matchTag_ if non-empty); precomputed in ctor
    std::map<std::string, TH1F*> h1_;
    std::map<std::string, TH2F*> h2_;

    void fill1(const std::string& k, double v);
    void fill2(const std::string& k, double x, double y);
};

#endif // MATCHEDJETHODHISTOS_H
