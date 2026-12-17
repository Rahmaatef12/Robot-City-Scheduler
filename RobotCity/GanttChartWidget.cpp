#include "GanttChartWidget.h"
#include <QFontMetrics>
#include <QPainter>
#include <QPen>

GanttChartWidget::GanttChartWidget(QWidget* parent)
    : QWidget(parent)
{
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
}

void GanttChartWidget::setLog(const vector<Mission>& missions, const vector<Slice>& log)
{
    setChart(buildGanttChart(missions, log));
}

void GanttChartWidget::setChart(const GanttChartData& chart)
{
    chartData = chart;
    update(); // repaint
}

void GanttChartWidget::clear()
{
    chartData = GanttChartData();
    update();
}

QSize GanttChartWidget::sizeHint() const
{
    return QSize(700, 170);
}

QSize GanttChartWidget::minimumSizeHint() const
{
    return QSize(300, 170);
}

void GanttChartWidget::paintEvent(QPaintEvent*)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    p.fillRect(rect(), Qt::white);

    if (chartData.blocks.empty() || chartData.totalTime <= 0)
    {
        p.setPen(Qt::darkGray);
        p.drawText(rect(), Qt::AlignCenter, "No execution log yet");
        return;
    }

    const int margin = 20;
    const int barTop = 15;
    const int barHeight = 50;
    const int barWidth = qMax(1, width() - 2 * margin);
    const double scale = double(barWidth) / chartData.totalTime; // pixels per time unit

    QFontMetrics fm(font());
    int lastTickX = -1000;

    auto drawTick = [&](int x, int t)
        {
            // Skip a time label that would overlap the previous one.
            if (x - lastTickX < 22)
                return;
            p.setPen(Qt::black);
            p.drawLine(x, barTop + barHeight, x, barTop + barHeight + 4);
            p.drawText(x - 15, barTop + barHeight + 5, 30, 16, Qt::AlignCenter, QString::number(t));
            lastTickX = x;
        };

    // ---- Blocks ----
    for (const GanttBlock& b : chartData.blocks)
    {
        int x1 = margin + int(b.start * scale + 0.5);
        int x2 = margin + int(b.end * scale + 0.5);
        QRect r(x1, barTop, qMax(1, x2 - x1), barHeight);

        QColor fill(QString::fromStdString(b.color));
        p.setPen(QPen(Qt::black, 1));
        if (b.idle)
            p.setBrush(QBrush(QColor("#9E9E9E"), Qt::BDiagPattern)); // hatched = robot idle
        else
            p.setBrush(fill);
        p.drawRect(r);

        // Preempted: thick dark-red edge where the mission was interrupted.
        if (b.preempted)
        {
            p.setPen(QPen(QColor("#B71C1C"), 3));
            p.drawLine(r.topRight(), r.bottomRight());
        }

        QString label = b.idle ? QString("idle") : "M" + QString::number(b.missionId);
        if (b.preempted)
            label += "*";
        if (fm.horizontalAdvance(label) < r.width() - 4)
        {
            p.setPen(b.idle ? Qt::darkGray : Qt::white);
            p.drawText(r, Qt::AlignCenter, label);
        }

        drawTick(x1, b.start);
    }
    lastTickX = -1000; // always show the end time
    drawTick(margin + int(chartData.totalTime * scale + 0.5), chartData.totalTime);

    // ---- Legend ----
    int x = margin;
    const int legendY = barTop + barHeight + 30;
    auto legendItem = [&](const QBrush& brush, const QString& text)
        {
            p.setPen(Qt::black);
            p.setBrush(brush);
            p.drawRect(x, legendY, 14, 14);
            p.drawText(x + 20, legendY - 1, fm.horizontalAdvance(text) + 4, 16,
                Qt::AlignLeft | Qt::AlignVCenter, text);
            x += 20 + fm.horizontalAdvance(text) + 18;
        };

    for (const GanttLegendItem& l : chartData.legend)
        legendItem(QColor(QString::fromStdString(l.color)), QString::fromStdString(l.type));
    legendItem(QBrush(QColor("#9E9E9E"), Qt::BDiagPattern), "Idle");

    // Preempted marker in the legend.
    p.setPen(QPen(QColor("#B71C1C"), 3));
    p.drawLine(x + 7, legendY, x + 7, legendY + 14);
    p.setPen(Qt::black);
    p.drawText(x + 16, legendY - 1, 200, 16, Qt::AlignLeft | Qt::AlignVCenter, "* Preempted");

    // ---- Summary ----
    p.drawText(margin, legendY + 22, barWidth, 16, Qt::AlignLeft | Qt::AlignVCenter,
        QString("Total time: %1     Context switches: %2     Preemptions: %3")
            .arg(chartData.totalTime)
            .arg(chartData.contextSwitches)
            .arg(chartData.preemptions));
}
