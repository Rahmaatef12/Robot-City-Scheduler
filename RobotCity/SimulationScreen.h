#pragma once
#include <QWidget>
#include "RunController.h"

class AlgorithmPanel;
class CityScene;
class GanttChartWidget;
class QPushButton;
class SimulationClock;

// Simulation screen: algorithm selector, animated city and Gantt chart.
class SimulationScreen : public QWidget
{
    Q_OBJECT

public:
    explicit SimulationScreen(QWidget* parent = nullptr);

    AlgorithmPanel* panel() const { return algorithmPanel; }
    CityScene* city() const { return cityScene; }
    SimulationClock* clock() const { return simulationClock; }

    void play(const vector<Mission>& missions, const vector<Slice>& log);
    void reset();

private:
    void updatePauseButton();

    AlgorithmPanel* algorithmPanel;
    CityScene* cityScene;
    GanttChartWidget* gantt;
    QPushButton* pauseButton;
    SimulationClock* simulationClock;
};