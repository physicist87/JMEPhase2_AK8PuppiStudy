#include "EventSelector.h"
#include "../JMETree.h"

EventSelector::EventSelector(const CutConfig& cfg)
    : hltJetPtMin_(cfg.hltJetPtMin()),
      genJetPtMin_(cfg.genJetPtMin()) {}

bool EventSelector::passEvent(const JMETree* /*t*/) const {
    // Add event-level cuts here, e.g.:
    //   if (!t->MC_JME) return false;
    return true;
}

bool EventSelector::passHLTJet(const std::vector<float>* pt_v, std::size_t i) const {
    if (!pt_v || i >= pt_v->size()) return false;
    return (*pt_v)[i] > hltJetPtMin_;
}

bool EventSelector::passGenJet(const std::vector<float>* pt_v, std::size_t i) const {
    if (!pt_v || i >= pt_v->size()) return false;
    return (*pt_v)[i] > genJetPtMin_;
}
