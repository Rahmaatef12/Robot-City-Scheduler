#pragma once
#include <QWidget>
#include "Metrics.h"

class QLabel;
class QTableWidget;

// Shows ResultsTableData (ResultsTable.h) in a Qt table.
class ResultsScreen : public QWidget
{
    Q_OBJECT

public:
    explicit ResultsScreen(QWidget* parent = nullptr);

    void setResults(const QString& algorithm, const MetricsSummary& metrics);
    void clear();

private:
    QLabel* title;
    QTableWidget* table;
    QLabel* summary;
};