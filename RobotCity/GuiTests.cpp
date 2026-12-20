// GUI tests: click through the real window. Not part of the application.
// GuiTests.exe <folder>   also saves a screenshot of every screen there.
#include "AlgorithmPanel.h"
#include "CityScene.h"
#include "ComparisonScreen.h"
#include "MainWindow.h"
#include "MissionScreen.h"
#include "ResultsScreen.h"
#include "SimulationClock.h"
#include "SimulationScreen.h"
#include <QApplication>
#include <QEventLoop>
#include <QPushButton>
#include <QSpinBox>
#include <QStatusBar>
#include <QTableWidget>
#include <QTimer>
#include <iostream>

static int failures = 0;

static void check(bool ok, const char* name)
{
    std::cout << (ok ? "ok    " : "FAIL  ") << name << "\n";
    if (!ok) failures++;
}

static void click(QWidget* parent, const QString& text)
{
    for (QPushButton* b : parent->findChildren<QPushButton*>())
        if (b->text() == text) { b->click(); return; }
    std::cout << "button not found: " << text.toStdString() << "\n";
    failures++;
}

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);
    MainWindow w;
    w.resize(1000, 700);
    QString folder = argc > 1 ? argv[1] : "";
    auto shot = [&](const QString& name)
        {
            if (folder.isEmpty())
                return;
            // Let the button highlight animation finish before the picture.
            QEventLoop wait;
            QTimer::singleShot(500, &wait, &QEventLoop::quit);
            wait.exec();
            check(w.grab().save(folder + "/" + name + ".png"), "screenshot saved");
        };

    auto* ms = w.missionScreen();
    auto* sim = w.simulationScreen();
    auto* resultTable = w.resultsScreen()->findChild<QTableWidget*>();
    auto* compareTable = w.comparisonScreen()->findChild<QTableWidget*>();

    // Validation
    check(!ms->addMission({ 1, "Repair", -1, 3, 1, 0 }), "negative arrival rejected");
    check(!ms->addMission({ 1, "Repair", 0, 0, 1, 0 }), "zero burst rejected");
    check(!ms->addMission({ 1, "Repair", 0, 3, 0, 0 }), "missing priority rejected");
    check(ms->addMission({ 1, "Repair", 0, 3, 1, 0 }), "valid mission accepted");
    check(!ms->addMission({ 1, "Rescue", 0, 3, 1, 0 }), "duplicate ID rejected");
    click(ms, "Add mission");
    check(ms->missions().size() == 2 && ms->missions()[1].id == 2, "form adds the next ID");

    click(ms, "Clear all");
    sim->panel()->setAlgorithm(Algorithm::FCFS);
    click(sim, "Run");
    check(!sim->clock()->isRunning(), "Run without missions does nothing");

    click(ms, "Load sample missions");
    check(ms->missions().size() == 5, "sample loaded");
    check(w.statusBar()->currentMessage().isEmpty(), "old warning cleared");
    QStringList names = { "1. Missions", "2. Simulation", "3. Results", "4. Comparison" };
    for (int i = 3; i >= 0; i--)
    {
        click(&w, names[i]);
        QString checkedName;
        for (QPushButton* b : w.findChildren<QPushButton*>())
            if (b->isChecked()) checkedName += b->text();
        check(checkedName == names[i], "only the current screen is highlighted");
    }
    check(compareTable->rowCount() == 5, "comparison has five algorithms");
    shot("1_missions");

    // Quantum field
    w.showScreen(1);
    auto* quantum = sim->panel()->findChild<QSpinBox*>();
    check(quantum->isHidden(), "quantum hidden for FCFS");
    sim->panel()->setAlgorithm(Algorithm::RoundRobin);
    check(!quantum->isHidden(), "quantum visible for Round Robin");

    // Every algorithm fills the results
    for (Algorithm a : allAlgorithms())
    {
        sim->panel()->setAlgorithm(a);
        click(sim, "Run");
        check(resultTable->rowCount() == 6 && sim->clock()->isRunning(), "run fills results and starts the clock");
    }

    // States in the preemptive Priority log: M1 0-2, M2 2-4, M3 4-5, M2 5-6, ...
    auto log = runAlgorithm(Algorithm::Priority, ms->missions(), 2);
    const auto& m = ms->missions();
    check(missionStateAt(m[0], log, 1) == MissionState::Running, "M1 running at 1");
    check(isPreemptedAt(m[0], log, 3), "M1 interrupted at 3");
    check(missionStateAt(m[3], log, 3) == MissionState::Incoming, "M4 incoming at 3");
    check(missionStateAt(m[2], log, 5) == MissionState::Completed, "M3 completed at 5");
    check(missionStateAt(m[0], log, 1000) == MissionState::Completed, "all complete at the end");

    sim->panel()->setAlgorithm(Algorithm::Priority);
    click(sim, "Run");
    click(sim, "Pause");
    check(!sim->clock()->isRunning(), "pause stops the clock");
    sim->city()->setTime(2.3);
    shot("2_simulation");
    click(sim, "Resume");
    check(sim->clock()->isRunning(), "resume continues");

    // Let the clock run to the end. The timeout only guards against a hang.
    sim->clock()->setSpeed(100);
    QEventLoop loop;
    bool done = false;
    QObject::connect(sim->clock(), &SimulationClock::finished, &loop, [&] { done = true; loop.quit(); });
    QTimer::singleShot(10000, &loop, &QEventLoop::quit);
    loop.exec();
    check(done && sim->clock()->time() == log.back().end, "animation reaches the end of the log");

    w.showScreen(2);
    shot("3_results");
    w.showScreen(3);
    shot("4_comparison");

    click(sim, "Reset");
    check(resultTable->rowCount() == 0, "reset clears the results");

    std::cout << (failures ? "FAILED\n" : "ALL GUI TESTS PASSED\n");
    return failures ? 1 : 0;
}