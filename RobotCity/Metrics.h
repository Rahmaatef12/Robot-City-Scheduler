#pragma once
#include "Mission.h"
#include <string>
#include <vector>

using namespace std;

// Metrics of one mission, computed from an execution log.
struct MissionMetrics
{
    int id = 0;
    string type;
    int arrival = 0;
    int burst = 0;
    int priority = 0;

    int firstStart = -1;  // first time the mission got the robot
    int completion = -1;  // CT: end of its last slice
    int turnaround = 0;   // TAT = CT - arrival
    int waiting = 0;      // WT  = TAT - burst
    int response = 0;     // RT  = firstStart - arrival
    bool completed = false; // false if the log gave it less/more time than its burst
};

struct MetricsSummary
{
    vector<MissionMetrics> perMission; // same order as the input missions
    double avgTurnaround = 0;
    double avgWaiting = 0;
    double avgResponse = 0;
    int totalTime = 0;       // end of the last slice (makespan)
    int busyTime = 0;        // total time the robot was working
    double utilization = 0;  // busyTime / totalTime * 100
    int contextSwitches = 0; // times the robot moved from one mission to a different one
    bool allCompleted = true;
};

// Works on ANY algorithm's log (FCFS, SJF, SRTF, Priority, Round Robin).
MetricsSummary calculateMetrics(const vector<Mission>& missions,
    const vector<Slice>& log);
