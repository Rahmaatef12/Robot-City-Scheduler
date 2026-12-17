#include "GanttChart.h"
#include <algorithm>
#include <map>

using namespace std;

string colorForType(const string& type)
{
    if (type == "Delivery") return "#4285F4"; // blue
    if (type == "Repair")   return "#FB8C00"; // orange
    if (type == "Rescue")   return "#E53935"; // red
    if (type == "Charging") return "#43A047"; // green
    return "#9E9E9E";                         // unknown type: grey
}

GanttChartData buildGanttChart(const vector<Mission>& missions,
    const vector<Slice>& log)
{
    GanttChartData chart;

    map<int, string> typeOf;
    for (const Mission& m : missions)
        typeOf[m.id] = m.type;

    // Work on a time-sorted copy, ignoring empty/invalid slices.
    vector<Slice> sorted;
    for (const Slice& s : log)
        if (s.end > s.start)
            sorted.push_back(s);
    sort(sorted.begin(), sorted.end(),
        [](const Slice& a, const Slice& b) { return a.start < b.start; });

    // Last time each mission ran: a slice ending before it = preempted.
    map<int, int> lastEnd;
    for (const Slice& s : sorted)
        lastEnd[s.missionId] = max(lastEnd[s.missionId], s.end);

    int time = 0;
    for (size_t i = 0; i < sorted.size(); i++)
    {
        const Slice& s = sorted[i];

        if (s.start > time)
        {
            GanttBlock idle;
            idle.start = time;
            idle.end = s.start;
            idle.idle = true;
            idle.color = "#E0E0E0"; // light grey
            chart.blocks.push_back(idle);
        }

        GanttBlock b;
        b.missionId = s.missionId;
        b.type = typeOf.count(s.missionId) ? typeOf[s.missionId] : "";
        b.start = s.start;
        b.end = s.end;
        b.preempted = s.end < lastEnd[s.missionId];
        b.color = colorForType(b.type);
        chart.blocks.push_back(b);

        if (b.preempted)
            chart.preemptions++;
        if (i > 0 && sorted[i - 1].missionId != s.missionId)
            chart.contextSwitches++;

        time = max(time, s.end);
    }
    chart.totalTime = time;

    for (const string t : { "Delivery", "Repair", "Rescue", "Charging" })
        chart.legend.push_back({ t, colorForType(t) });

    return chart;
}

void printGanttChart(const GanttChartData& chart, ostream& out)
{
    if (chart.blocks.empty())
    {
        out << "(empty execution log)\n";
        return;
    }

    // Each block is at least wide enough for its label; longer blocks get
    // wider so the chart roughly keeps the time scale.
    string top, mid, axis;
    for (const GanttBlock& b : chart.blocks)
    {
        string label = b.idle ? "idle" : "M" + to_string(b.missionId);
        if (b.preempted)
            label += "*";

        int width = max((int)label.size() + 2, (b.end - b.start) * 3);
        int left = (width - (int)label.size()) / 2;
        char fill = b.idle ? '.' : ' ';

        top += "+" + string(width, '-');
        mid += "|" + string(left, fill) + label
            + string(width - left - (int)label.size(), fill);

        string t = to_string(b.start);
        axis += t + string(width + 1 - t.size(), ' ');
    }
    top += "+";
    mid += "|";
    axis += to_string(chart.totalTime);

    out << top << "\n" << mid << "\n" << top << "\n" << axis << "\n\n";

    out << "Legend: ";
    for (const GanttLegendItem& l : chart.legend)
        out << l.type << " " << l.color << "   ";
    out << "\n";
    out << "* = preempted (interrupted before finishing)\n";
    out << "Total time: " << chart.totalTime
        << "   Context switches: " << chart.contextSwitches
        << "   Preemptions: " << chart.preemptions << "\n";
}
