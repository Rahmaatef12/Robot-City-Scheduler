#pragma once
#include <QWidget>
#include "Mission.h"
#include <vector>

enum class MissionState { Incoming, Waiting, Running, Completed };

// State of a mission at a given time, from the execution log only.
MissionState missionStateAt(const Mission& m, const vector<Slice>& log, double time);

// True if the mission was interrupted before this time and is not running now.
bool isPreemptedAt(const Mission& m, const vector<Slice>& log, double time);

// The animated city: a robot in the middle, one building per mission type,
// and the Incoming / Waiting / Completed lists.
// Everything is calculated from the log and the time, so any algorithm works.
class CityScene : public QWidget
{
    Q_OBJECT

public:
    explicit CityScene(QWidget* parent = nullptr);

    void setSimulation(const vector<Mission>& missions, const vector<Slice>& log);
    void setTime(double time);

    QSize sizeHint() const override { return QSize(900, 380); }
    QSize minimumSizeHint() const override { return QSize(640, 320); }

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    QPointF stationOf(const string& type, const QRectF& city) const;
    QPointF stationOfSlice(int index, const QRectF& city) const;
    QPointF robotPosition(const QRectF& city) const;
    int currentSlice() const;
    const Mission* findMission(int id) const;
    void drawBuilding(QPainter& p, const QString& type, QPointF center, bool active) const;
    void drawRobot(QPainter& p, QPointF center, int missionId) const;
    void drawLists(QPainter& p, const QRectF& area) const;

    vector<Mission> missionList;
    vector<Slice> executionLog;
    double now = 0;
};