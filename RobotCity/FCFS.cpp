#include "FCFS.h"
#include <algorithm>

using namespace std;

bool compareArrival(const Mission& a, const Mission& b)
{
    return a.arrival < b.arrival;
}

vector<Slice> runFCFS(vector<Mission> missions)
{
    vector<Slice> timeline;

    int currentTime = 0;

    stable_sort(missions.begin(), missions.end(), compareArrival);

    for (const Mission& m : missions)
    {
        if (currentTime < m.arrival)
        {
            currentTime = m.arrival;
        }

        Slice s;

        s.missionId = m.id;
        s.start = currentTime;
        s.end = currentTime + m.burst;

        timeline.push_back(s);

        currentTime = s.end;
    }

    return timeline;
}