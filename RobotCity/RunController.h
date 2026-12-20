#pragma once
#include "Metrics.h"
#include "Mission.h"
#include <string>
#include <vector>

using namespace std;

enum class Algorithm { FCFS, SJF, SRTF, Priority, RoundRobin };

// All five algorithms, in the order they appear in the GUI.
const vector<Algorithm>& allAlgorithms();
string algorithmName(Algorithm algorithm);

// Runs the selected algorithm and returns its execution log.
// The quantum is used by Round Robin only.
vector<Slice> runAlgorithm(Algorithm algorithm, const vector<Mission>& missions,
    int quantum);

struct ComparisonRow
{
    Algorithm algorithm = Algorithm::FCFS;
    MetricsSummary metrics;
};

// Runs all five algorithms on the same missions.
vector<ComparisonRow> compareAlgorithms(const vector<Mission>& missions, int quantum);