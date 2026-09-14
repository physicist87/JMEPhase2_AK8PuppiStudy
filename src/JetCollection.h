#ifndef JETCOLLECTION_H
#define JETCOLLECTION_H

#include "HistoDefs.h"
#include "EventSelector.h"

#include <TH1F.h>
#include <TDirectory.h>
#include <Rtypes.h>

#include <string>
#include <vector>
#include <map>

// ============================================================
// JetCollection
//   Owns 1D kinematic histograms (pt, eta, phi, mass) for one
//   jet collection. fillWithCut() applies EventSelector cuts.
// ============================================================
class JetCollection {
public:
    JetCollection(const std::string& label,
                  const std::string& prefix,
                  Color_t            color,
                  Style_t            lineStyle = 1,
                  bool               isGen     = false);

    void bookHistos(const std::vector<HistoDef>& defs);

    // Fill all kinematic variables for jets passing EventSelector.
    // Direction: isGen_ -> passGenJet(), else -> passHLTJet()
    void fillWithCut(const EventSelector&       sel,
                     const std::vector<float>*  pt_v,
                     const std::vector<float>*  eta_v,
                     const std::vector<float>*  phi_v,
                     const std::vector<float>*  mass_v);

    // Fill only the pT-ranked jet among those passing EventSelector.
    // rank=0 -> leading (highest pT), rank=1 -> subleading, etc.
    // Ranking is done AFTER the cut, so "leading" means "highest-pT jet
    // that passes the cut", not highest-pT jet overall. No-op if the
    // event doesn't have that many jets passing the cut.
    void fillRankedWithCut(const EventSelector&       sel,
                           const std::vector<float>*  pt_v,
                           const std::vector<float>*  eta_v,
                           const std::vector<float>*  phi_v,
                           const std::vector<float>*  mass_v,
                           std::size_t                rank);

    // Fill the "njet" histogram once per event with the number of jets
    // passing EventSelector (requires bookHistos() to have been called
    // with a HistoDef named "njet" beforehand, e.g. via a dedicated
    // multiplicity HistoDef list).
    void fillMultiplicityWithCut(const EventSelector&       sel,
                                 const std::vector<float>*  pt_v);

    void fill(const std::string& key, double val);

    TH1F* histo(const std::string& key);

    // True if a histogram with this key was booked/read (e.g. "njet").
    bool hasHisto(const std::string& key) const;

    // Write all histograms into a subdirectory of dir named prefix_.
    void writeHistos(TDirectory* dir);

    // Read already-filled histograms back from a subdirectory of dir
    // named prefix_ (inverse of writeHistos). Used by AK8Plotter, which
    // never fills histograms itself. Auto-discovers every TH1F under
    // that subdirectory by scanning its keys (rather than relying on the
    // `defs` list), so it stays correct even if bookHistos()/other book*()
    // calls add histograms beyond the passed-in defs (e.g. "njet"). The
    // `defs` parameter is currently unused but kept for call-site/API
    // stability. Returns false if the subdirectory is missing or empty.
    bool readHistos(TDirectory* dir, const std::vector<HistoDef>& defs);

    const std::string& label()  const { return label_;  }
    const std::string& prefix() const { return prefix_; }
    Color_t            color()  const { return color_;  }
    bool               isGen()  const { return isGen_;  }

private:
    std::string label_;
    std::string prefix_;
    Color_t     color_;
    Style_t     lineStyle_;
    bool        isGen_;
    std::map<std::string, TH1F*> histos_;
};

#endif // JETCOLLECTION_H
