#ifndef UTILS_H
#define UTILS_H

#include <TVector2.h>
#include <string>
#include <cmath>

inline double deltaR(double eta1, double phi1, double eta2, double phi2) {
    double deta = eta1 - eta2;
    double dphi = TVector2::Phi_mpi_pi(phi1 - phi2);
    return std::sqrt(deta*deta + dphi*dphi);
}

inline std::string safeStr(const std::string& s) {
    std::string out = s;
    for (auto& c : out) if (c == ' ') c = '_';
    return out;
}

#endif // UTILS_H
