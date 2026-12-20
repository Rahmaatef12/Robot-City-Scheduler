#include "CityScene.h"
#include "GanttChart.h"
#include <QPainter>
#include <QPainterPath>
#include <algorithm>

MissionState missionStateAt(const Mission& m, const vector<Slice>& log, double time)
{
    int lastEnd = -1;
    for (const Slice& s : log)
    {
        if (s.missionId != m.id)
            continue;
        if (time >= s.start && time < s.end)
            return MissionState::Running;
        lastEnd = std::max(lastEnd, s.end);
    }
    if (lastEnd >= 0 && time >= lastEnd)
        return MissionState::Completed;
    return time < m.arrival ? MissionState::Incoming : MissionState::Waiting;
}

bool isPreemptedAt(const Mission& m, const vector<Slice>& log, double time)
{
    if (missionStateAt(m, log, time) != MissionState::Waiting)
        return false;
    for (const Slice& s : log)
        if (s.missionId == m.id && s.end <= time)
            return true;
    return false;
}

CityScene::CityScene(QWidget* parent) : QWidget(parent)
{
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
}

void CityScene::setSimulation(const vector<Mission>& missions, const vector<Slice>& log)
{
    missionList = missions;
    executionLog = log;
    now = 0;
    update();
}

void CityScene::setTime(double time)
{
    now = time;
    update();
}

const Mission* CityScene::findMission(int id) const
{
    for (const Mission& m : missionList)
        if (m.id == id)
            return &m;
    return nullptr;
}

int CityScene::currentSlice() const
{
    for (int i = 0; i < (int)executionLog.size(); i++)
        if (now >= executionLog[i].start && now < executionLog[i].end)
            return i;
    return -1;
}

QPointF CityScene::stationOf(const string& type, const QRectF& city) const
{
    double left = city.left() + city.width() * 0.18;
    double right = city.right() - city.width() * 0.18;
    double top = city.top() + city.height() * 0.24;
    double bottom = city.bottom() - city.height() * 0.26;
    if (type == "Delivery") return { left, top };
    if (type == "Repair")   return { right, top };
    if (type == "Rescue")   return { left, bottom };
    if (type == "Charging") return { right, bottom };
    return city.center();
}

QPointF CityScene::stationOfSlice(int index, const QRectF& city) const
{
    if (index < 0)
        return city.center();
    const Mission* m = findMission(executionLog[index].missionId);
    if (!m)
        return city.center();
    // Stand beside the building, on the side of the city centre.
    QPointF station = stationOf(m->type, city);
    return station + (city.center() - station) * 0.45;
}

QPointF CityScene::robotPosition(const QRectF& city) const
{
    int i = currentSlice();
    double since = 0;            // when the robot got its current target
    QPointF from = city.center();
    QPointF to = city.center();

    if (i >= 0)
    {
        since = executionLog[i].start;
        to = stationOfSlice(i, city);
        if (i > 0 && executionLog[i - 1].end == executionLog[i].start)
            from = stationOfSlice(i - 1, city);
    }
    else
    {
        // Idle or finished: go back to the middle.
        for (int k = 0; k < (int)executionLog.size(); k++)
            if (executionLog[k].end <= now)
            {
                since = executionLog[k].end;
                from = stationOfSlice(k, city);
            }
    }

    double f = qBound(0.0, (now - since) / 0.5, 1.0); // travel takes half a time unit
    f = f * f * (3 - 2 * f);
    return from + (to - from) * f;
}

void CityScene::drawBuilding(QPainter& p, const QString& type, QPointF c, bool active) const
{
    const QColor color(QString::fromStdString(colorForType(type.toStdString())));

    if (active)
    {
        p.setPen(Qt::NoPen);
        p.setBrush(QColor(255, 235, 59, 130));
        p.drawEllipse(c, 56, 56);
    }

    // Walls and roof.
    p.setPen(QPen(color.darker(150), 2));
    p.setBrush(color);
    p.drawRoundedRect(QRectF(c.x() - 34, c.y() - 22, 68, 52), 4, 4);
    QPolygonF roof;
    roof << QPointF(c.x() - 40, c.y() - 22) << QPointF(c.x(), c.y() - 46) << QPointF(c.x() + 40, c.y() - 22);
    p.setBrush(color.darker(125));
    p.drawPolygon(roof);

    // White symbol for the mission type.
    p.setPen(QPen(Qt::white, 4, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    p.setBrush(Qt::NoBrush);
    const double x = c.x(), y = c.y() + 4;
    if (type == "Delivery") // parcel
    {
        p.drawRect(QRectF(x - 13, y - 11, 26, 22));
        p.drawLine(QPointF(x, y - 11), QPointF(x, y + 11));
    }
    else if (type == "Repair") // wrench
    {
        p.drawLine(QPointF(x - 11, y + 11), QPointF(x + 4, y - 4));
        p.drawArc(QRectF(x, y - 15, 15, 15), 100 * 16, 250 * 16);
    }
    else if (type == "Rescue") // cross
    {
        p.drawLine(QPointF(x - 11, y), QPointF(x + 11, y));
        p.drawLine(QPointF(x, y - 11), QPointF(x, y + 11));
    }
    else // lightning
    {
        QPolygonF bolt;
        bolt << QPointF(x + 5, y - 13) << QPointF(x - 7, y + 2) << QPointF(x + 5, y + 1) << QPointF(x - 5, y + 14);
        p.drawPolyline(bolt);
    }

    p.setPen(Qt::black);
    p.drawText(QRectF(c.x() - 60, c.y() + 33, 120, 18), Qt::AlignCenter, type);
}

void CityScene::drawRobot(QPainter& p, QPointF c, int missionId) const
{
    const double x = c.x(), y = c.y();
    p.setPen(QPen(QColor("#37474F"), 2));
    p.drawLine(QPointF(x, y - 27), QPointF(x, y - 35)); // antenna
    p.setBrush(QColor("#FFC107"));
    p.drawEllipse(QPointF(x, y - 37), 3, 3);
    p.setBrush(QColor("#90A4AE"));
    p.drawRoundedRect(QRectF(x - 15, y - 27, 30, 20), 5, 5); // head
    p.drawRoundedRect(QRectF(x - 19, y - 5, 38, 25), 5, 5);  // body
    p.setBrush(QColor("#37474F"));
    p.drawEllipse(QPointF(x - 10, y + 23), 5, 5); // wheels
    p.drawEllipse(QPointF(x + 10, y + 23), 5, 5);
    p.setBrush(QColor("#00E5FF"));
    p.drawEllipse(QPointF(x - 6, y - 17), 3, 3); // eyes
    p.drawEllipse(QPointF(x + 6, y - 17), 3, 3);

    p.setPen(Qt::black);
    if (missionId >= 0)
        p.drawText(QRectF(x - 19, y - 5, 38, 25), Qt::AlignCenter, "M" + QString::number(missionId));
}

void CityScene::drawLists(QPainter& p, const QRectF& area) const
{
    const QString titles[3] = { "Incoming", "Waiting", "Completed" };
    const MissionState states[3] = { MissionState::Incoming, MissionState::Waiting, MissionState::Completed };
    const double height = area.height() / 3;

    for (int k = 0; k < 3; k++)
    {
        QRectF box(area.left(), area.top() + k * height, area.width(), height - 8);
        p.setPen(QColor("#B0BEC5"));
        p.setBrush(Qt::white);
        p.drawRoundedRect(box, 6, 6);
        p.setPen(Qt::black);
        p.drawText(box.adjusted(8, 4, 0, 0), Qt::AlignLeft | Qt::AlignTop, titles[k]);

        p.save();
        p.setClipRect(box);
        double x = box.left() + 8, y = box.top() + 24;
        for (const Mission& m : missionList)
        {
            if (missionStateAt(m, executionLog, now) != states[k])
                continue;
            bool stopped = isPreemptedAt(m, executionLog, now);
            QRectF chip(x, y, 48, 22);
            if (chip.right() > box.right() - 4)
            {
                x = box.left() + 8;
                y += 27;
                chip.moveTo(x, y);
            }
            p.setPen(stopped ? QPen(QColor("#B71C1C"), 3) : QPen(Qt::NoPen));
            p.setBrush(QColor(QString::fromStdString(colorForType(m.type))));
            p.drawRoundedRect(chip, 5, 5);
            p.setPen(Qt::white);
            p.drawText(chip, Qt::AlignCenter, QString("M%1%2").arg(m.id).arg(stopped ? "*" : ""));
            x += 54;
        }
        p.restore();
    }
}

void CityScene::paintEvent(QPaintEvent*)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    p.fillRect(rect(), QColor("#ECEFF1"));

    const double listWidth = 190;
    QRectF city(8, 8, width() - listWidth - 24, height() - 16);
    QRectF lists(city.right() + 8, 8, listWidth, height() - 8);

    // Grass and roads.
    p.setPen(Qt::NoPen);
    p.setBrush(QColor("#C5E1A5"));
    p.drawRoundedRect(city, 8, 8);
    p.setPen(QPen(QColor("#90A4AE"), 22, Qt::SolidLine, Qt::RoundCap));
    for (const char* type : { "Delivery", "Repair", "Rescue", "Charging" })
        p.drawLine(city.center(), stationOf(type, city));
    p.setPen(Qt::NoPen);
    p.setBrush(QColor("#90A4AE"));
    p.drawEllipse(city.center(), 44, 44);

    int slice = currentSlice();
    const Mission* current = slice >= 0 ? findMission(executionLog[slice].missionId) : nullptr;

    for (const char* type : { "Delivery", "Repair", "Rescue", "Charging" })
        drawBuilding(p, type, stationOf(type, city), current && current->type == type);
    drawRobot(p, robotPosition(city), current ? current->id : -1);

    // Status line and interruption message.
    QString status = "Press Run to start";
    if (!executionLog.empty())
    {
        if (current)
            status = QString("Robot is working on M%1 (%2)").arg(current->id).arg(QString::fromStdString(current->type));
        else
            status = now >= executionLog.back().end ? "All missions completed" : "Robot is idle";
        status = QString("Time %1   |   ").arg(now, 0, 'f', 1) + status;
    }
    p.setPen(Qt::black);
    p.drawText(city.adjusted(0, 0, 0, -8), Qt::AlignHCenter | Qt::AlignBottom, status);

    if (slice > 0 && now < executionLog[slice].start + 1 && executionLog[slice - 1].end == executionLog[slice].start)
    {
        const Mission* previous = findMission(executionLog[slice - 1].missionId);
        if (previous && isPreemptedAt(*previous, executionLog, now))
        {
            p.setPen(QColor("#B71C1C"));
            p.drawText(city.adjusted(0, 8, 0, 0), Qt::AlignHCenter | Qt::AlignTop,
                QString("M%1 was interrupted!").arg(previous->id));
        }
    }

    drawLists(p, lists);
}