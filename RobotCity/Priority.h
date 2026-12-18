#pragma once
#include "Mission.h"
#include <vector>

using namespace std;

// Priority Scheduling (preemptive). Priority 1 is the highest.
// Every time unit the robot works on the highest-priority mission that has
// arrived; a newly arrived mission with a higher priority interrupts it.
// Ties: earlier arrival first, then smaller id.
// Returns the execution log. A preempted mission appears in several slices.
// Consecutive slices of the same mission are merged into one.
vector<Slice> runPriority(vector<Mission> missions);
