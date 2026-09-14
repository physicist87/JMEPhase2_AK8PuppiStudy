#ifndef HISTODEFS_H
#define HISTODEFS_H

#include <string>
#include <vector>

struct HistoDef {
    std::string name;   // unique key, used as histogram name suffix and map key
    std::string title;  // x-axis label
    int    nBins;
    double xMin;
    double xMax;
};

// Standard AK8 kinematic histogram definitions
inline std::vector<HistoDef> defaultKinDefs() {
    return {
        { "pt",   "Jet p_{T} [GeV]", 100,   0., 2000. },
        { "eta",  "Jet #eta",          60, -6.0,   6.0 },
        { "phi",  "Jet #phi [rad]",    64, -3.2,   3.2 },
        { "mass", "Jet Mass [GeV]",   100,   0.,  500. },
    };
}

#endif // HISTODEFS_H
