#include "ResultsTable.h"
#include <algorithm>
#include <iomanip>
#include <sstream>

using namespace std;

static string fmt(double v)
{
    ostringstream ss;
    ss << fixed << setprecision(2) << v;
    return ss.str();
}

ResultsTableData buildResultsTable(const MetricsSummary& summary)
{
    ResultsTableData t;

    t.headers = { "Mission", "Type", "Arrival", "Burst", "Priority",
                  "CT", "TAT", "WT", "RT" };

    for (const MissionMetrics& m : summary.perMission)
    {
        if (m.completed)
        {
            t.rows.push_back({ "M" + to_string(m.id), m.type,
                               to_string(m.arrival), to_string(m.burst),
                               to_string(m.priority),
                               to_string(m.completion), to_string(m.turnaround),
                               to_string(m.waiting), to_string(m.response) });
        }
        else
        {
            // Not (fully) scheduled by the algorithm: show dashes, not fake numbers.
            t.rows.push_back({ "M" + to_string(m.id), m.type,
                               to_string(m.arrival), to_string(m.burst),
                               to_string(m.priority),
                               "-", "-", "-", "-" });
        }
    }

    t.averageRow = { "Average", "", "", "", "", "",
                     fmt(summary.avgTurnaround),
                     fmt(summary.avgWaiting),
                     fmt(summary.avgResponse) };

    t.summaryLines.push_back("Total time: " + to_string(summary.totalTime));
    t.summaryLines.push_back("Robot utilization: " + fmt(summary.utilization) + "%");
    t.summaryLines.push_back("Context switches: " + to_string(summary.contextSwitches));
    if (!summary.allCompleted)
        t.summaryLines.push_back("Warning: some missions were not fully scheduled.");

    return t;
}

void printResultsTable(const MetricsSummary& summary, ostream& out)
{
    ResultsTableData t = buildResultsTable(summary);

    vector<size_t> w(t.headers.size());
    for (size_t c = 0; c < t.headers.size(); c++)
    {
        w[c] = t.headers[c].size();
        for (const auto& r : t.rows)
            w[c] = max(w[c], r[c].size());
        w[c] = max(w[c], t.averageRow[c].size());
    }

    auto line = [&](const vector<string>& r)
        {
            for (size_t c = 0; c < r.size(); c++)
                out << "| " << left << setw((int)w[c]) << r[c] << " ";
            out << "|\n";
        };
    auto sep = [&]()
        {
            for (size_t c = 0; c < w.size(); c++)
                out << "+" << string(w[c] + 2, '-');
            out << "+\n";
        };

    sep(); line(t.headers); sep();
    for (const auto& r : t.rows) line(r);
    sep(); line(t.averageRow); sep();
    for (const string& s : t.summaryLines) out << s << "\n";
}
