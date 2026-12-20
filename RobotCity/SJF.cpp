#include "SJF.h"

using namespace std;

vector<Slice> runSJF(vector<Mission> missions)
{
    vector<Slice> timeline;
    vector<bool> done(missions.size(), false);

    int currentTime = 0;
    size_t finished = 0;

    while (finished < missions.size())
    {
        int best = -1;       // shortest mission that has arrived
        int nextArrival = -1; // used when nothing has arrived yet

        for (int i = 0; i < (int)missions.size(); i++)
        {
            if (done[i])
                continue;

            const Mission& a = missions[i];

            if (a.arrival > currentTime)
            {
                if (nextArrival == -1 || a.arrival < nextArrival)
                    nextArrival = a.arrival;
                continue;
            }

            if (best == -1)
            {
                best = i;
                continue;
            }

            const Mission& b = missions[best];

            if (a.burst != b.burst)
            {
                if (a.burst < b.burst)
                    best = i;
            }
            else if (a.arrival != b.arrival)
            {
                if (a.arrival < b.arrival)
                    best = i;
            }
            else if (a.id < b.id)
            {
                best = i;
            }
        }

        // Robot idle: jump to the next arrival.
        if (best == -1)
        {
            currentTime = nextArrival;
            continue;
        }

        Slice s;
        s.missionId = missions[best].id;
        s.start = currentTime;
        s.end = currentTime + missions[best].burst;
        timeline.push_back(s);

        currentTime = s.end;
        done[best] = true;
        finished++;
    }

    return timeline;
}