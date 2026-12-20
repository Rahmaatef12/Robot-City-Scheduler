#include "SimulationClock.h"

SimulationClock::SimulationClock(QObject* parent) : QObject(parent)
{
    timer.setInterval(30);
    connect(&timer, &QTimer::timeout, this, &SimulationClock::tick);
}

void SimulationClock::start(double endTime)
{
    now = 0;
    end = endTime;
    emit timeChanged(now);
    resume();
}

void SimulationClock::pause()
{
    timer.stop();
}

void SimulationClock::resume()
{
    if (now >= end)
        return;
    elapsed.start();
    timer.start();
}

void SimulationClock::reset()
{
    timer.stop();
    now = 0;
    end = 0;
    emit timeChanged(now);
}

void SimulationClock::tick()
{
    now = qMin(end, now + elapsed.restart() / 1000.0 * speed);
    emit timeChanged(now);
    if (now >= end)
    {
        timer.stop();
        emit finished();
    }
}