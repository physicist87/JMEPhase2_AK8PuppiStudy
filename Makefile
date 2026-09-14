# Makefile for AK8JetStudy (v3: split analyze/plot)
# Requires ROOT. Uses root-config for compile/link flags.
#
# Two binaries:
#   AK8Analyze — reads ntuples, applies cuts, fills histograms, writes a ROOT file.
#   AK8Plot    — reads that ROOT file, draws PDFs. No ntuple/JMETree dependency.
#
# Typical use:
#   ./AK8Analyze --filelist input/ZtoTTSample.list --output output/ZtoTT/pt15/ZtoTT_pt15.root --selection config/cut_config_pt15.txt
#   ./AK8Plot    --input output/ZtoTT/pt15/ZtoTT_pt15.root

CXX      := g++
CXXFLAGS := -std=c++17 -O2 -Wall -Wextra \
            $(shell root-config --cflags)
LDFLAGS  := $(shell root-config --libs) -lTreePlayer

ANALYZE_TARGET := AK8Analyze
PLOT_TARGET    := AK8Plot

# Shared, low-level sources used by both binaries
COMMON_SRCS := src/CutConfig.cpp \
               src/EventSelector.cpp \
               src/JetCollection.cpp \
               src/MatchedJetHistos.cpp \
               src/GenDecayFinder.cpp \
               src/GenParentFinder.cpp

# AK8Analyze needs the tree reader (JMETree) + AK8Analyzer (event loop/filling)
ANALYZE_SRCS := main_analyze.cpp \
                JMETree.cpp \
                $(COMMON_SRCS) \
                src/AK8Analyzer.cpp

# AK8Plot never touches JMETree/ntuples — it only reads back a ROOT file
PLOT_SRCS := main_plot.cpp \
             $(COMMON_SRCS) \
             src/AK8Plotter.cpp

ANALYZE_OBJS := $(ANALYZE_SRCS:.cpp=.o)
PLOT_OBJS    := $(PLOT_SRCS:.cpp=.o)

# ----------------------------------------------------------
.PHONY: all clean

all: $(ANALYZE_TARGET) $(PLOT_TARGET)

$(ANALYZE_TARGET): $(ANALYZE_OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)
	@echo "Built: $(ANALYZE_TARGET)"

$(PLOT_TARGET): $(PLOT_OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)
	@echo "Built: $(PLOT_TARGET)"

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

# Header dependencies
JMETree.o:               JMETree.cpp JMETree.h
main_analyze.o:           main_analyze.cpp JMETree.h \
                         src/CutConfig.h src/EventSelector.h src/AK8Analyzer.h
main_plot.o:              main_plot.cpp src/AK8Plotter.h
src/CutConfig.o:         src/CutConfig.cpp src/CutConfig.h
src/EventSelector.o:     src/EventSelector.cpp src/EventSelector.h \
                         src/CutConfig.h JMETree.h
src/JetCollection.o:     src/JetCollection.cpp src/JetCollection.h \
                         src/HistoDefs.h src/EventSelector.h
src/MatchedJetHistos.o:  src/MatchedJetHistos.cpp src/MatchedJetHistos.h \
                         src/Utils.h
src/GenDecayFinder.o:    src/GenDecayFinder.cpp src/GenDecayFinder.h \
                         src/HistoDefs.h src/JetCollection.h
src/GenParentFinder.o:   src/GenParentFinder.cpp src/GenParentFinder.h
src/AK8Analyzer.o:       src/AK8Analyzer.cpp src/AK8Analyzer.h \
                         src/CutConfig.h src/EventSelector.h src/HistoDefs.h \
                         src/JetCollection.h src/MatchedJetHistos.h \
                         src/GenDecayFinder.h src/GenParentFinder.h src/Utils.h JMETree.h
src/AK8Plotter.o:        src/AK8Plotter.cpp src/AK8Plotter.h \
                         src/HistoDefs.h src/JetCollection.h \
                         src/MatchedJetHistos.h src/GenDecayFinder.h \
                         src/GenParentFinder.h src/Utils.h


clean:
	rm -f $(ANALYZE_OBJS) $(PLOT_OBJS) $(ANALYZE_TARGET) $(PLOT_TARGET)
	@echo "Cleaned."
