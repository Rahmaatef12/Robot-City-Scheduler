#pragma once
#include <QWidget>
#include "GanttChart.h"

// Qt widget that draws a Gantt chart from ANY algorithm's execution log.
// It is a component, not a screen: put it inside any screen of the
// QStackedWidget (e.g. the Results screen or the Simulation screen).
//
// Usage inside a screen:
//     auto* gantt = new GanttChartWidget(this);
//     layout->addWidget(gantt);
//     gantt->setLog(missions, runPriority(missions));   // or runFCFS, runSRTF...
//
// The drawing uses GanttChartData (GanttChart.h), so it always matches the
// console printout and the city icon colors.
class GanttChartWidget : public QWidget
{
    Q_OBJECT

public:
    explicit GanttChartWidget(QWidget* parent = nullptr);

    void setLog(const vector<Mission>& missions, const vector<Slice>& log);
    void setChart(const GanttChartData& chart);
    void clear();

    QSize sizeHint() const override;
    QSize minimumSizeHint() const override;

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    GanttChartData chartData;
};
