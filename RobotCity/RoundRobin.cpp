#include "RoundRobin.h"
#include <algorithm>
#include <queue>

using namespace std;

vector<Slice> runRoundRobin(vector<Mission> missions, int quantum)
{
    vector<Slice> timeline;

    if (quantum <= 0)
        return timeline;

    for (Mission& m : missions)
        m.remaining = m.burst;

    // Arrival order, smaller id first on ties.
    sort(missions.begin(), missions.end(),
        [](const Mission& a, const Mission& b)
        {
            if (a.arrival != b.arrival)
                return a.arrival < b.arrival;
            return a.id < b.id;
        });

    queue<size_t> ready;
    size_t next = 0; // next mission that has not arrived yet
    int currentTime = 0;

    while (next < missions.size() || !ready.empty())
    {
        // Robot idle: jump to the next arrival.
        if (ready.empty() && missions[next].arrival > currentTime)
            currentTime = missions[next].arrival;

        while (next < missions.size() && missions[next].arrival <= currentTime)
            ready.push(next++);

        size_t i = ready.front();
        ready.pop();

        int run = min(quantum, missions[i].remaining);

        if (!timeline.empty() && timeline.back().missionId == missions[i].id
            && timeline.back().end == currentTime)
        {
            timeline.back().end += run;
        }
        else
        {
            Slice s;
            s.missionId = missions[i].id;
            s.start = currentTime;
            s.end = currentTime + run;
            timeline.push_back(s);
        }

        currentTime += run;
        missions[i].remaining -= run;

        // New arrivals enter the queue before the interrupted mission.
        while (next < missions.size() && missions[next].arrival <= currentTime)
            ready.push(next++);

        if (missions[i].remaining > 0)
            ready.push(i);
    }

    return timeline;
}