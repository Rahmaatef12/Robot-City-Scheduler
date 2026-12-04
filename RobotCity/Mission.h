#pragma once
#include <string>

using namespace std;

struct Mission
{
    int id;
    string type;
    int arrival;
    int burst;
    int priority;
    int remaining;
};

struct Slice
{
    int missionId;
    int start;
    int end;
}; 
