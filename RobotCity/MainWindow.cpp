#include "MainWindow.h"
#include "AlgorithmPanel.h"
#include "ComparisonScreen.h"
#include "MissionScreen.h"
#include "ResultsScreen.h"
#include "RunController.h"
#include "SimulationScreen.h"
#include <QHBoxLayout>
#include <QPushButton>
#include <QStackedWidget>
#include <QStatusBar>
#include <QVBoxLayout>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent)
{
    setWindowTitle("Robot City - CPU Scheduling Simulation");
    resize(1000, 700);

    missions = new MissionScreen;
    simulation = new SimulationScreen;
    results = new ResultsScreen;
    comparison = new ComparisonScreen;

    stack = new QStackedWidget;
    auto* buttons = new QHBoxLayout;

    auto addScreen = [&](const QString& name, QWidget* screen)
        {
            int index = stack->addWidget(screen);
            auto* button = new QPushButton(name);
            button->setCheckable(true);
            button->setAutoExclusive(true);
            buttons->addWidget(button);
            navigation << button;
            connect(button, &QPushButton::clicked, this, [this, index] { showScreen(index); });
        };
    addScreen("1. Missions", missions);
    addScreen("2. Simulation", simulation);
    addScreen("3. Results", results);
    addScreen("4. Comparison", comparison);

    auto* central = new QWidget;
    auto* layout = new QVBoxLayout(central);
    layout->addLayout(buttons);
    layout->addWidget(stack, 1);
    setCentralWidget(central);

    connect(simulation->panel(), &AlgorithmPanel::runRequested, this, &MainWindow::run);
    connect(simulation->panel(), &AlgorithmPanel::resetRequested, this, &MainWindow::reset);
    connect(missions, &MissionScreen::missionsChanged, this, [this]
        {
            statusBar()->clearMessage();
            reset(); // the old results no longer match the missions
            comparison->setMissions(missions->missions());
        });

    showScreen(0);
}

void MainWindow::showScreen(int index)
{
    stack->setCurrentIndex(index);
    navigation[index]->setChecked(true);
}

void MainWindow::run()
{
    const vector<Mission>& list = missions->missions();
    if (list.empty())
    {
        statusBar()->showMessage("Add at least one mission first.", 4000);
        return;
    }

    Algorithm algorithm = simulation->panel()->algorithm();
    int quantum = simulation->panel()->quantum();
    vector<Slice> log = runAlgorithm(algorithm, list, quantum);

    QString name = QString::fromStdString(algorithmName(algorithm));
    if (algorithm == Algorithm::RoundRobin)
        name += QString(" (quantum %1)").arg(quantum);

    results->setResults(name, calculateMetrics(list, log));
    simulation->play(list, log);
}

void MainWindow::reset()
{
    simulation->reset();
    results->clear();
}