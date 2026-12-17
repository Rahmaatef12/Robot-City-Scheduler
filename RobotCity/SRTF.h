#pragma once
#include "Mission.h"
#include <vector>

using namespace std;

// Shortest Remaining Time First (preemptive).
// Returns the execution log. A preempted mission appears in several slices.
// Consecutive slices of the same mission are merged into one.
vector<Slice> runSRTF(vector<Mission> missions);
