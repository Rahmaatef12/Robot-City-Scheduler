#pragma once
#include "Mission.h"
#include <vector>

using namespace std;

// Round Robin (preemptive) with a user-defined time quantum.
// A mission that arrives while another one is running (or exactly when its
// quantum ends) enters the queue BEFORE the interrupted mission goes back.
// If the same mission continues with nobody waiting, its slices are merged.
// Returns an empty log if quantum <= 0.
vector<Slice> runRoundRobin(vector<Mission> missions, int quantum);