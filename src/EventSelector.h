#ifndef EVENTSELECTOR_H
#define EVENTSELECTOR_H

#include "CutConfig.h"
#include <vector>
#include <cstddef>

class JMETree;

// ============================================================
// EventSelector
//   Initialized from CutConfig. Applies per-event and per-jet cuts.
//
// To add more cuts:
//   1. Add the key to CutConfig (cut_config.txt + parsing)
//   2. Add member + getter here
//   3. Implement in passEvent() / passHLTJet() / passGenJet()
// ============================================================
class EventSelector {
public:
    explicit EventSelector(const CutConfig& cfg = CutConfig());

    bool passEvent  (const JMETree*             t)    const;
    bool passHLTJet (const std::vector<float>*  pt_v,
                     std::size_t                i)    const;
    bool passGenJet (const std::vector<float>*  pt_v,
                     std::size_t                i)    const;

    double hltJetPtMin() const { return hltJetPtMin_; }
    double genJetPtMin() const { return genJetPtMin_; }

private:
    double hltJetPtMin_;
    double genJetPtMin_;
};

#endif // EVENTSELECTOR_H
