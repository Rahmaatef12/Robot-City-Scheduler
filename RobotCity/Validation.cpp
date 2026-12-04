#include "Validation.h"

using namespace std;

bool validateMission(const Mission& m, const vector<Mission>& missions)
{
    if (m.arrival < 0)
        return false;

    if (m.burst <= 0)
        return false;

    if (m.priority <= 0)
        return false;

    if (m.type.empty())
        return false;

    for (const Mission& mission : missions)
    {
        if (mission.id == m.id)
            return false;
    }

    return true;
}