#pragma once
#include <QMainWindow>

class ComparisonScreen;
class MissionScreen;
class QStackedWidget;
class ResultsScreen;
class SimulationScreen;

// Main window: navigation buttons on top, one screen at a time below.
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);

    MissionScreen* missionScreen() const { return missions; }
    SimulationScreen* simulationScreen() const { return simulation; }
    ResultsScreen* resultsScreen() const { return results; }
    ComparisonScreen* comparisonScreen() const { return comparison; }
    void showScreen(int index);

private:
    void run();
    void reset();

    QStackedWidget* stack;
    MissionScreen* missions;
    SimulationScreen* simulation;
    ResultsScreen* results;
    ComparisonScreen* comparison;
    QList<class QPushButton*> navigation;
};