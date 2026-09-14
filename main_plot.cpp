// main_plot.cpp
// AK8 jet study: Phase-2 HLT kinematic and gen-matching analysis — PLOTTING step.
//
// Reads histograms from a ROOT file produced by AK8Analyze and draws PDFs.
// Does not touch the input ntuples, does not re-run any event loop, and
// does not depend on JMETree at all — it can be pointed at any ROOT file
// with the kinematics/<prefix>/ and genMatching/<prefix>_matching/
// structure AK8Analyze writes.
//
// Usage:
//   ./AK8Plot --input <dir/name.root> [--output <dir>]
//
// Options:
//   --input  <path>   ROOT file produced by AK8Analyze          [required]
//   --output <dir>    Directory to write PDFs into              [default: <input file's dir>/plots]
//   --help            Print this message

#include "src/AK8Plotter.h"

#include <TSystem.h>

#include <iostream>
#include <string>
#include <stdexcept>

// ----------------------------------------------------------
void printUsage(const char* argv0) {
    std::cout
        << "Usage: " << argv0 << " --input <dir/name.root> [--output <dir>]\n\n"
        << "Options:\n"
        << "  --input  <path>   ROOT file produced by AK8Analyze     [required]\n"
        << "  --output <dir>    Directory to write PDFs into         [default: <input file's dir>/plots]\n"
        << "  --help            Print this message\n";
}

std::string dirnameOf(const std::string& path) {
    auto slash = path.rfind('/');
    if (slash == std::string::npos) return ".";
    return path.substr(0, slash);
}

// Create directory recursively (equivalent to mkdir -p)
bool mkdirP(const std::string& path) {
    std::string cur;
    for (std::size_t i = 0; i <= path.size(); ++i) {
        if (i == path.size() || path[i] == '/') {
            if (!cur.empty() && gSystem->AccessPathName(cur.c_str())) {
                if (gSystem->MakeDirectory(cur.c_str()) != 0) {
                    std::cerr << "Error: cannot create directory: " << cur << "\n";
                    return false;
                }
                std::cout << "[main] Created directory: " << cur << "\n";
            }
        }
        if (i < path.size()) cur += path[i];
    }
    return true;
}

// ----------------------------------------------------------
int main(int argc, char* argv[]) {
    std::string input  = "";
    std::string output = "";

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--help" || arg == "-h") { printUsage(argv[0]); return 0; }

        auto nextVal = [&]() -> std::string {
            if (i + 1 >= argc)
                throw std::runtime_error("Missing value for argument: " + arg);
            return argv[++i];
        };

        if      (arg == "--input")  input  = nextVal();
        else if (arg == "--output") output = nextVal();
        else {
            std::cerr << "Unknown argument: " << arg << "\n\n";
            printUsage(argv[0]);
            return 1;
        }
    }

    if (input.empty()) {
        std::cerr << "Error: --input is required.\n\n";
        printUsage(argv[0]);
        return 1;
    }

    std::string outDir = output.empty() ? (dirnameOf(input) + "/plots") : output;
    if (!mkdirP(outDir)) return 1;

    AK8Plotter plotter;
    bool ok = plotter.run(input, outDir);
    return ok ? 0 : 1;
}
