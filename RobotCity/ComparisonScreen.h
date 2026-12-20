#pragma once
#include <QWidget>
#include "RunController.h"

class QLabel;
class QSpinBox;
class QTableWidget;

// Comparison Dashboard: the five algorithms on the same missions, side by side.
// The best value in each column is highlighted.
class ComparisonScreen : public QWidget
{
    Q_OBJECT

public:
    explicit ComparisonScreen(QWidget* parent = nullptr);

    void setMissions(const vector<Mission>& missions);

private:
    void refresh();

    vector<Mission> missionList;
    QSpinBox* quantumBox;
    QTableWidget* table;
    QLabel* note;
};