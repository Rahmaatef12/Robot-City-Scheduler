#pragma once
#include "Metrics.h"
#include <ostream>
#include <string>
#include <vector>

using namespace std;

// GUI-independent model of the Results Table.
// Any GUI (Qt, SFML, ...) can fill its widget from this; the console
// printer below uses the same data, so both always agree.
struct ResultsTableData
{
    vector<string> headers;        // column titles
    vector<vector<string>> rows;   // one row per mission
    vector<string> averageRow;     // "Average" row (same width as headers)
    vector<string> summaryLines;   // extra info (utilization, context switches...)
};

ResultsTableData buildResultsTable(const MetricsSummary& summary);

// Pretty-prints the table (used for testing now, and as a fallback view).
void printResultsTable(const MetricsSummary& summary, ostream& out);
