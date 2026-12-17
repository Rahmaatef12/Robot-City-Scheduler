#include "Metrics.h"
#include <algorithm>
#include <map>

using namespace std;

MetricsSummary calculateMetrics(const vector<Mission>& missions,
    const vector<Slice>& log)
{
    MetricsSummary summary;

    // Per-mission accumulators, keyed by mission id.
    map<int, int> firstStart, lastEnd, executed;

    for (const Slice& s : log)
    {
        if (s.end <= s.start)
            continue; // ignore empty/invalid slices

        if (!firstStart.count(s.missionId))
            firstStart[s.missionId] = s.start;
        else
            firstStart[s.missionId] = min(firstStart[s.missionId], s.start);

        lastEnd[s.missionId] = max(lastEnd[s.missionId], s.end);
        executed[s.missionId] += s.end - s.start;

        summary.busyTime += s.end - s.start;
        summary.totalTime = max(summary.totalTime, s.end);
    }

    // Context switches: consecutive slices belonging to different missions.
    vector<Slice> sorted = log;
    sort(sorted.begin(), sorted.end(),
        [](const Slice& a, const Slice& b) { return a.start < b.start; });
    for (size_t i = 1; i < sorted.size(); i++)
        if (sorted[i].missionId != sorted[i - 1].missionId)
            summary.contextSwitches++;

    double sumTAT = 0, sumWT = 0, sumRT = 0;
    int doneCount = 0;

    for (const Mission& m : missions)
    {
        MissionMetrics mm;
        mm.id = m.id;
        mm.type = m.type;
        mm.arrival = m.arrival;
        mm.burst = m.burst;
        mm.priority = m.priority;

        if (executed.count(m.id) && executed[m.id] == m.burst)
        {
            mm.completed = true;
            mm.firstStart = firstStart[m.id];
            mm.completion = lastEnd[m.id];
            mm.turnaround = mm.completion - m.arrival;
            mm.waiting = mm.turnaround - m.burst;
            mm.response = mm.firstStart - m.arrival;

            sumTAT += mm.turnaround;
            sumWT += mm.waiting;
            sumRT += mm.response;
            doneCount++;
        }
        else
        {
            summary.allCompleted = false;
        }

        summary.perMission.push_back(mm);
    }

    if (doneCount > 0)
    {
        summary.avgTurnaround = sumTAT / doneCount;
        summary.avgWaiting = sumWT / doneCount;
        summary.avgResponse = sumRT / doneCount;
    }

    if (summary.totalTime > 0)
        summary.utilization = 100.0 * summary.busyTime / summary.totalTime;

    return summary;
}