// main_analyze.cpp
// AK8 jet study: Phase-2 HLT kinematic and gen-matching analysis — FILLING step.
//
// Reads the input ntuples, applies cuts, fills all kinematic + gen-matching
// histograms, and writes them to a ROOT file. Does NOT draw anything.
// Run AK8Plot (main_plot.cpp) afterwards to draw PDFs from that ROOT file —
// this lets you re-plot without re-running the (slow) event loop, and lets
// you pull out whichever histograms you want from the ROOT file directly.
//
// Usage:
//   ./AK8Analyze --filelist <filelist.txt> [--output <dir/name.root>] [--selection <cut_config.txt>]
//
// Options:
//   --filelist  <path>       Input file list (one ROOT file per line)  [required]
//   --output    <path>       Output ROOT file path.
//                            e.g. "results/myrun.root"
//                            Default: "./AK8Jets_out.root"
//   --selection <path>       Cut config text file                      [default: built-in defaults]
//   --treepath  <str>        TDirectory/TTree path inside ROOT files   [default: JMETriggerNTuple/Events]
//   --help                   Print this message
//
// cut_config.txt format:
//   dR       : 0.2
//   hltjet pt: 15
//   genjet pt: 15
//   # lines starting with '#' are comments

#include "JMETree.h"

#include "src/CutConfig.h"
#include "src/EventSelector.h"
#include "src/AK8Analyzer.h"

#include <TChain.h>
#include <TSystem.h>

#include <iostream>
#include <fstream>
#include <string>
#include <stdexcept>

// ----------------------------------------------------------
void printUsage(const char* argv0) {
    std::cout
        << "Usage: " << argv0
        << " --filelist <filelist.txt> [--output <dir/name.root>] [--selection <cut_config.txt>]\n\n"
        << "Options:\n"
        << "  --filelist  <path>   Input file list, one ROOT file per line  [required]\n"
        << "  --output    <path>   Output ROOT file path, e.g. results/myrun.root\n"
        << "                                                                [default: ./AK8Jets_out.root]\n"
        << "  --selection <path>   Cut config file                          [default: built-in defaults]\n"
        << "  --treepath  <str>    TDirectory/TTree inside ROOT files       [default: JMETriggerNTuple/Events]\n"
        << "  --help               Print this message\n\n"
        << "cut_config.txt format:\n"
        << "  dR       : 0.2\n"
        << "  hltjet pt: 15\n"
        << "  genjet pt: 15\n\n"
        << "This step only fills + saves histograms. Run AK8Plot separately\n"
        << "on the resulting ROOT file to draw PDFs.\n";
}

// Split "dir/file.root" into {"dir", "file.root"}.
// If no directory component, dir = ".".
std::pair<std::string,std::string> splitOutputPath(const std::string& path) {
    auto slash = path.rfind('/');
    if (slash == std::string::npos)
        return {".", path};
    return {path.substr(0, slash), path.substr(slash + 1)};
}

// ----------------------------------------------------------
int main(int argc, char* argv[]) {

    std::string filelist   = "";
    std::string outputPath = "./AK8Jets_out.root";
    std::string selFile    = "";
    std::string treePath   = "JMETriggerNTuple/Events";

    // --- argument parsing ---
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--help" || arg == "-h") { printUsage(argv[0]); return 0; }

        auto nextVal = [&]() -> std::string {
            if (i + 1 >= argc)
                throw std::runtime_error("Missing value for argument: " + arg);
            return argv[++i];
        };

        if      (arg == "--filelist")  filelist   = nextVal();
        else if (arg == "--output")    outputPath = nextVal();
        else if (arg == "--selection") selFile    = nextVal();
        else if (arg == "--treepath")  treePath   = nextVal();
        else {
            std::cerr << "Unknown argument: " << arg << "\n\n";
            printUsage(argv[0]);
            return 1;
        }
    }

    if (filelist.empty()) {
        std::cerr << "Error: --filelist is required.\n\n";
        printUsage(argv[0]);
        return 1;
    }

    // --- resolve output dir and ROOT filename ---
    // --output results/pt100/ZtoTT_pt100.root
    //   -> rootDir = "results/pt100"
    //   -> rootOut = "results/pt100/ZtoTT_pt100.root"
    auto [rootDir, rootFilename] = splitOutputPath(outputPath);
    std::string rootOut = rootDir + "/" + rootFilename;

    // Create directory recursively (equivalent to mkdir -p)
    auto mkdirP = [](const std::string& path) -> bool {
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
    };

    if (!mkdirP(rootDir)) return 1;

    // --- load cut configuration ---
    CutConfig cfg;
    if (!selFile.empty()) {
        try { cfg = CutConfig(selFile); }
        catch (const std::exception& e) {
            std::cerr << "Error loading cut config: " << e.what() << "\n";
            return 1;
        }
    } else {
        std::cout << "[main] No --selection file given, using default cuts.\n";
    }
    cfg.print();

    // --- parse treePath -> TChain path ---
    std::string chainPath = treePath;  // e.g. "JMETriggerNTuple/Events"

    // --- build TChain ---
    TChain* chain = new TChain(chainPath.c_str());

    std::ifstream fin(filelist);
    if (!fin.is_open()) {
        std::cerr << "Error: cannot open filelist: " << filelist << "\n";
        return 1;
    }

    int nFiles = 0;
    std::string line;
    while (std::getline(fin, line)) {
        // trim
        auto start = line.find_first_not_of(" \t\r\n");
        if (start == std::string::npos) continue;
        line = line.substr(start);
        if (line[0] == '#') continue;

        chain->Add(line.c_str());
        std::cout << "[main] Added: " << line << "\n";
        ++nFiles;
    }
    fin.close();

    if (nFiles == 0) {
        std::cerr << "Error: no files found in filelist: " << filelist << "\n";
        return 1;
    }
    std::cout << "[main] " << nFiles << " file(s), "
              << chain->GetEntries() << " total entries.\n";

    // --- run ---
    EventSelector sel(cfg);
    AK8Analyzer   analyzer(chain, cfg.dRcut(), cfg.topWDRcut());
    analyzer.run(rootOut, sel);

    delete chain;
    return 0;
}
