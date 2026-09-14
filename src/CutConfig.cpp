#include "CutConfig.h"

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <iostream>
#include <algorithm>
#include <cctype>

CutConfig::CutConfig()
    : dRcut_(kDefaultDRcut),
      hltJetPtMin_(kDefaultHltJetPtMin),
      genJetPtMin_(kDefaultGenJetPtMin),
      topWDRcut_(kDefaultTopWDRcut) {}

CutConfig::CutConfig(const std::string& filepath)
    : dRcut_(kDefaultDRcut),
      hltJetPtMin_(kDefaultHltJetPtMin),
      genJetPtMin_(kDefaultGenJetPtMin),
      topWDRcut_(kDefaultTopWDRcut) {

    std::ifstream fin(filepath);
    if (!fin.is_open())
        throw std::runtime_error("CutConfig: cannot open file: " + filepath);

    std::string line;
    int lineNum = 0;
    while (std::getline(fin, line)) {
        ++lineNum;
        // Strip inline comments
        auto cpos = line.find('#');
        if (cpos != std::string::npos) line = line.substr(0, cpos);
        line = trim(line);
        if (line.empty()) continue;

        // Split on first ':'
        auto colon = line.find(':');
        if (colon == std::string::npos) {
            std::cerr << "[CutConfig] Warning: line " << lineNum
                      << " has no ':' separator, skipping: \"" << line << "\"\n";
            continue;
        }

        std::string key = toLower(trim(line.substr(0, colon)));
        std::string val = trim(line.substr(colon + 1));

        if (val.empty()) {
            std::cerr << "[CutConfig] Warning: empty value for key \""
                      << key << "\" on line " << lineNum << "\n";
            continue;
        }

        double dval = 0.;
        try { dval = std::stod(val); }
        catch (...) {
            std::cerr << "[CutConfig] Warning: cannot parse value \""
                      << val << "\" for key \"" << key
                      << "\" on line " << lineNum << "\n";
            continue;
        }

        if      (key == "dr")         dRcut_       = dval;
        else if (key == "hltjet pt")  hltJetPtMin_ = dval;
        else if (key == "genjet pt")  genJetPtMin_ = dval;
        else if (key == "topw dr")    topWDRcut_   = dval;
        else {
            std::cerr << "[CutConfig] Warning: unknown key \""
                      << key << "\" on line " << lineNum << " — ignored.\n";
        }
    }
}

void CutConfig::print() const {
    std::cout << "[CutConfig] dRcut      = " << dRcut_       << "\n"
              << "[CutConfig] hltjet pt  = " << hltJetPtMin_ << " GeV\n"
              << "[CutConfig] genjet pt  = " << genJetPtMin_ << " GeV\n"
              << "[CutConfig] topw dR    = " << topWDRcut_   << "\n";
}

std::string CutConfig::trim(const std::string& s) {
    std::size_t start = s.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) return "";
    std::size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

std::string CutConfig::toLower(const std::string& s) {
    std::string out = s;
    std::transform(out.begin(), out.end(), out.begin(),
                   [](unsigned char c){ return std::tolower(c); });
    return out;
}
