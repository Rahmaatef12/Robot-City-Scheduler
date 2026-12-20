// Console tests for the five algorithms. Not part of the application.
#include "RunController.h"
#include "RoundRobin.h"
#include "SJF.h"
#include <iostream>
#include <map>
#include <random>

static int failures = 0;

static void check(bool ok, const string& name)
{
    if (!ok) { failures++; cout << "FAIL: " << name << "\n"; }
}

static string text(const vector<Slice>& log)
{
    string s;
    for (const Slice& x : log)
        s += "M" + to_string(x.missionId) + ":" + to_string(x.start) + "-" + to_string(x.end) + " ";
    return s;
}

static void expect(const string& name, const vector<Slice>& log, const string& wanted)
{
    if (text(log) != wanted)
        cout << name << "\n  got    " << text(log) << "\n  wanted " << wanted << "\n";
    check(text(log) == wanted, name);
}

int main()
{
    // Hand-worked examples.
    vector<Mission> a = { {1,"Delivery",0,7,1,0}, {2,"Repair",2,4,1,0}, {3,"Rescue",4,1,1,0}, {4,"Charging",5,4,1,0} };
    expect("SJF textbook", runSJF(a), "M1:0-7 M3:7-8 M2:8-12 M4:12-16 ");
    vector<Mission> b = { {1,"Delivery",0,5,1,0}, {2,"Repair",1,3,1,0}, {3,"Rescue",2,1,1,0} };
    expect("RR q=2", runRoundRobin(b, 2), "M1:0-2 M2:2-4 M3:4-5 M1:5-7 M2:7-8 M1:8-9 ");
    vector<Mission> c = { {1,"Delivery",3,2,1,0}, {2,"Repair",10,5,1,0} };
    expect("RR idle + merge", runRoundRobin(c, 2), "M1:3-5 M2:10-15 ");
    expect("SJF idle", runSJF(c), "M1:3-5 M2:10-15 ");
    expect("RR bad quantum", runRoundRobin(b, 0), "");
    for (Algorithm x : allAlgorithms())
        expect("empty " + algorithmName(x), runAlgorithm(x, {}, 2), "");

    // Random missions: rules every log must obey.
    mt19937 rng(206);
    auto rnd = [&](int lo, int hi) { return uniform_int_distribution<int>(lo, hi)(rng); };
    for (int t = 0; t < 5000; t++)
    {
        vector<Mission> ms;
        int n = rnd(1, 8);
        for (int i = 0; i < n; i++)
            ms.push_back({ i + 1, "Repair", rnd(0, 25), rnd(1, 9), rnd(1, 5), 0 });
        map<int, int> arrival;
        for (auto& m : ms) arrival[m.id] = m.arrival;
        int q = rnd(1, 5);

        double best = 0;
        map<Algorithm, double> wt;
        for (Algorithm x : allAlgorithms())
        {
            auto log = runAlgorithm(x, ms, q);
            bool ok = true;
            int time = 0;
            for (auto& s : log)
            {
                if (s.start < time || s.end <= s.start || s.start < arrival[s.missionId]) ok = false;
                time = s.end;
            }
            auto m = calculateMetrics(ms, log);
            check(ok && m.allCompleted, "valid log " + algorithmName(x));
            if (x == Algorithm::FCFS || x == Algorithm::SJF)
                check((int)log.size() == n, "non-preemptive " + algorithmName(x));
            wt[x] = m.avgWaiting;
        }
        best = wt[Algorithm::SRTF];
        for (auto& p : wt) check(best <= p.second + 1e-9, "SRTF has the lowest waiting time");
        check(text(runRoundRobin(ms, 1000)) == text(runAlgorithm(Algorithm::FCFS, ms, 1)), "RR with a huge quantum = FCFS");
    }

    cout << (failures ? "FAILED: " + to_string(failures) : string("ALL TESTS PASSED")) << "\n";
    return failures ? 1 : 0;
}