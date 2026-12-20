#include "RunController.h"
#include "FCFS.h"
#include "Priority.h"
#include "RoundRobin.h"
#include "SJF.h"
#include "SRTF.h"

using namespace std;

const vector<Algorithm>& allAlgorithms()
{
    static const vector<Algorithm> all = { Algorithm::FCFS, Algorithm::SJF,
        Algorithm::SRTF, Algorithm::Priority, Algorithm::RoundRobin };
    return all;
}

string algorithmName(Algorithm algorithm)
{
    switch (algorithm)
    {
    case Algorithm::FCFS:       return "FCFS";
    case Algorithm::SJF:        return "SJF";
    case Algorithm::SRTF:       return "SRTF";
    case Algorithm::Priority:   return "Priority (preemptive)";
    case Algorithm::RoundRobin: return "Round Robin";
    }
    return "";
}

vector<Slice> runAlgorithm(Algorithm algorithm, const vector<Mission>& missions,
    int quantum)
{
    switch (algorithm)
    {
    case Algorithm::FCFS:       return runFCFS(missions);
    case Algorithm::SJF:        return runSJF(missions);
    case Algorithm::SRTF:       return runSRTF(missions);
    case Algorithm::Priority:   return runPriority(missions);
    case Algorithm::RoundRobin: return runRoundRobin(missions, quantum);
    }
    return {};
}

vector<ComparisonRow> compareAlgorithms(const vector<Mission>& missions, int quantum)
{
    vector<ComparisonRow> rows;
    for (Algorithm a : allAlgorithms())
    {
        ComparisonRow row;
        row.algorithm = a;
        row.metrics = calculateMetrics(missions, runAlgorithm(a, missions, quantum));
        rows.push_back(row);
    }
    return rows;
}