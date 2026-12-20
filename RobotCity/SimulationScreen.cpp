#include "SimulationScreen.h"
#include "AlgorithmPanel.h"
#include "CityScene.h"
#include "GanttChartWidget.h"
#include "SimulationClock.h"
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QSlider>
#include <QVBoxLayout>

SimulationScreen::SimulationScreen(QWidget* parent) : QWidget(parent)
{
    algorithmPanel = new AlgorithmPanel;
    cityScene = new CityScene;
    gantt = new GanttChartWidget;
    simulationClock = new SimulationClock(this);
    pauseButton = new QPushButton("Pause");

    auto* speed = new QSlider(Qt::Horizontal);
    speed->setRange(1, 10); // half units per second
    speed->setValue(2);
    speed->setFixedWidth(120);

    auto* top = new QHBoxLayout;
    top->addWidget(algorithmPanel, 1);
    top->addWidget(pauseButton);
    top->addWidget(new QLabel("Speed"));
    top->addWidget(speed);

    auto* layout = new QVBoxLayout(this);
    layout->addLayout(top);
    layout->addWidget(cityScene, 1);
    layout->addWidget(gantt);

    connect(simulationClock, &SimulationClock::timeChanged, cityScene, &CityScene::setTime);
    connect(simulationClock, &SimulationClock::finished, this, &SimulationScreen::updatePauseButton);
    connect(speed, &QSlider::valueChanged, this, [this](int v) { simulationClock->setSpeed(v / 2.0); });
    connect(pauseButton, &QPushButton::clicked, this, [this]
        {
            if (simulationClock->isRunning())
                simulationClock->pause();
            else
                simulationClock->resume();
            updatePauseButton();
        });
    updatePauseButton();
}

void SimulationScreen::play(const vector<Mission>& missions, const vector<Slice>& log)
{
    gantt->setLog(missions, log);
    cityScene->setSimulation(missions, log);
    simulationClock->start(log.empty() ? 0 : log.back().end);
    updatePauseButton();
}

void SimulationScreen::reset()
{
    simulationClock->reset();
    gantt->clear();
    cityScene->setSimulation({}, {});
    updatePauseButton();
}

void SimulationScreen::updatePauseButton()
{
    bool running = simulationClock->isRunning();
    bool paused = !running && simulationClock->canResume();
    pauseButton->setText(paused ? "Resume" : "Pause");
    pauseButton->setEnabled(running || paused);
}