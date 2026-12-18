#pragma once
#include "Mission.h"
#include <ostream>
#include <string>
#include <vector>

using namespace std;

// GUI-independent model of the Gantt chart.
// Any GUI (Qt, SFML, ...) can draw its widget from this; the console
// printer below uses the same data, so both always agree.
// Works on ANY algorithm's log (FCFS, SJF, SRTF, Priority, Round Robin).

struct GanttBlock
{
    int missionId = -1;     // -1 for an idle block
    string type;            // mission type ("" for idle)
    int start = 0;
    int end = 0;
    bool idle = false;      // robot had nothing to do
    bool preempted = false; // mission stopped here before finishing (interrupted)
    string color;           // fill color as "#RRGGBB" (matches the city icons)
};

struct GanttLegendItem
{
    string type;
    string color;
};

struct GanttChartData
{
    vector<GanttBlock> blocks;       // in time order, idle gaps included
    vector<GanttLegendItem> legend;  // one entry per mission type
    int totalTime = 0;               // end of the last block
    int contextSwitches = 0;         // robot moved from one mission to a different one
    int preemptions = 0;             // blocks that ended with an interruption
};

// Color for a mission type, so the chart matches the city icons.
string colorForType(const string& type);

GanttChartData buildGanttChart(const vector<Mission>& missions,
    const vector<Slice>& log);

// Pretty-prints the chart (used for testing now, and as a fallback view).
void printGanttChart(const GanttChartData& chart, ostream& out);
