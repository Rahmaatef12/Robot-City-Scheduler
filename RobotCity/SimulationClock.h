#pragma once
#include <QElapsedTimer>
#include <QObject>
#include <QTimer>

// Simulation time, in the same units as the execution log.
class SimulationClock : public QObject
{
    Q_OBJECT

public:
    explicit SimulationClock(QObject* parent = nullptr);

    void start(double endTime);  // from time 0
    void pause();
    void resume();
    void reset();
    void setSpeed(double unitsPerSecond) { speed = unitsPerSecond; }

    double time() const { return now; }
    bool isRunning() const { return timer.isActive(); }
    bool canResume() const { return !timer.isActive() && now < end; }

signals:
    void timeChanged(double time);
    void finished();

private:
    void tick();

    QTimer timer;
    QElapsedTimer elapsed;
    double now = 0;
    double end = 0;
    double speed = 1;
};