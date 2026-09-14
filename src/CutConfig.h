#ifndef CUTCONFIG_H
#define CUTCONFIG_H

#include <string>
#include <map>

// ============================================================
// CutConfig
//   Parses a cut configuration text file.
//
// File format (cut_config.txt):
//   dR       : 0.2
//   hltjet pt: 15
//   genjet pt: 15
//   topw dr  : 0.8
//
// Rules:
//   - Lines are split on the first ':'
//   - Keys are trimmed and lowercased
//   - Lines starting with '#' or empty lines are ignored
//   - Unknown keys produce a warning but are not fatal
//   - Missing keys fall back to defaults
//
// Recognized keys:
//   "dr"        -> dRcut       (HLT AK8 <-> Gen AK8 jet matching cone)
//   "hltjet pt" -> hltJetPtMin
//   "genjet pt" -> genJetPtMin
//   "topw dr"   -> topWDRcut   (AK8 jet <-> gen top/W containment cone;
//                                default 0.8 = AK8 jet radius, since we're
//                                matching a jet to a parton-level object,
//                                not two same-size jets to each other)
// ============================================================
class CutConfig {
public:
    // Defaults
    static constexpr double kDefaultDRcut      = 0.2;
    static constexpr double kDefaultHltJetPtMin = 15.0;
    static constexpr double kDefaultGenJetPtMin = 15.0;
    static constexpr double kDefaultTopWDRcut   = 0.8;

    // Load from file. Throws std::runtime_error if file cannot be opened.
    explicit CutConfig(const std::string& filepath);

    // Construct with defaults (no file)
    CutConfig();

    double dRcut()       const { return dRcut_;       }
    double hltJetPtMin() const { return hltJetPtMin_; }
    double genJetPtMin() const { return genJetPtMin_; }
    double topWDRcut()   const { return topWDRcut_;   }

    void print() const;

private:
    double dRcut_;
    double hltJetPtMin_;
    double genJetPtMin_;
    double topWDRcut_;

    static std::string trim(const std::string& s);
    static std::string toLower(const std::string& s);
};

#endif // CUTCONFIG_H
