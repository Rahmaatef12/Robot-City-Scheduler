#pragma once
#include <QWidget>
#include "Mission.h"
#include <vector>

class QComboBox;
class QLabel;
class QSpinBox;
class QTableWidget;

// Mission Creation screen: input form plus a table of the added missions.
class MissionScreen : public QWidget
{
    Q_OBJECT

public:
    explicit MissionScreen(QWidget* parent = nullptr);

    const vector<Mission>& missions() const { return missionList; }

    // Adds the mission if it is valid; otherwise shows the reason.
    bool addMission(const Mission& m);
    void loadSample();

signals:
    void missionsChanged();

private:
    void refresh();
    void removeSelected();
    void clearAll();

    vector<Mission> missionList;
    QSpinBox* idBox;
    QComboBox* typeBox;
    QSpinBox* arrivalBox;
    QSpinBox* burstBox;
    QSpinBox* priorityBox;
    QLabel* message;
    QTableWidget* table;
};