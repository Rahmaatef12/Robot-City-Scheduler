#pragma once
#include "Mission.h"
#include <vector>

using namespace std;

// Shortest Job First (non-preemptive).
// When the robot is free it takes the arrived mission with the smallest burst
// and works on it until it is finished.
// Ties: earlier arrival first, then smaller id.
vector<Slice> runSJF(vector<Mission> missions);