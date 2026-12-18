#include "Priority.h"
#include <algorithm>
#include <climits>

using namespace std;

vector<Slice> runPriority(vector<Mission> missions)
{
    vector<Slice> timeline;

    // Don't trust the caller's "remaining" field: reset it from burst.
    for (Mission& m : missions)
        m.remaining = m.burst;

    int n = (int)missions.size();
    int finished = 0;
    int currentTime = 0;

    while (finished < n)
    {
        // Pick the arrived, unfinished mission with the highest priority
        // (smallest number). Ties: earlier arrival, then smaller id.
        int best = -1;
        for (int i = 0; i < n; i++)
        {
            if (missions[i].arrival > currentTime || missions[i].remaining <= 0)
                continue;

            if (best == -1)
            {
                best = i;
                continue;
            }

            const Mission& a = missions[i];
            const Mission& b = missions[best];

            bool better = false;
            if (a.priority != b.priority)
                better = a.priority < b.priority;
            else if (a.arrival != b.arrival)
                better = a.arrival < b.arrival;
            else
                better = a.id < b.id;

            if (better)
                best = i;
        }

        // CPU idle: jump to the next arrival.
        if (best == -1)
        {
            int next = INT_MAX;
            for (const Mission& m : missions)
                if (m.remaining > 0)
                    next = min(next, m.arrival);

            currentTime = next;
            continue;
        }

        // Run for one time unit, merging with the previous slice when the
        // same mission keeps running.
        if (!timeline.empty() && timeline.back().missionId == missions[best].id
            && timeline.back().end == currentTime)
        {
            timeline.back().end = currentTime + 1;
        }
        else
        {
            Slice s;
            s.missionId = missions[best].id;
            s.start = currentTime;
            s.end = currentTime + 1;
            timeline.push_back(s);
        }

        missions[best].remaining--;
        currentTime++;

        if (missions[best].remaining == 0)
            finished++;
    }

    return timeline;
}
