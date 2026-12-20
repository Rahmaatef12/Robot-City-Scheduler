#include "ComparisonScreen.h"
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QSpinBox>
#include <QTableWidget>
#include <QVBoxLayout>
#include <algorithm>

ComparisonScreen::ComparisonScreen(QWidget* parent) : QWidget(parent)
{
    quantumBox = new QSpinBox;
    quantumBox->setRange(1, 100);
    quantumBox->setValue(2);

    auto* top = new QHBoxLayout;
    top->addWidget(new QLabel("<b>Comparison of all algorithms on the same missions</b>"));
    top->addStretch();
    top->addWidget(new QLabel("Round Robin quantum"));
    top->addWidget(quantumBox);

    table = new QTableWidget(0, 6);
    table->setHorizontalHeaderLabels({ "Algorithm", "Avg waiting", "Avg turnaround",
        "Avg response", "Context switches", "Utilization %" });
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->verticalHeader()->hide();
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setSelectionMode(QAbstractItemView::NoSelection);
    note = new QLabel;

    auto* layout = new QVBoxLayout(this);
    layout->addLayout(top);
    layout->addWidget(table, 1);
    layout->addWidget(note);

    connect(quantumBox, &QSpinBox::valueChanged, this, &ComparisonScreen::refresh);
    refresh();
}

void ComparisonScreen::setMissions(const vector<Mission>& missions)
{
    missionList = missions;
    refresh();
}

void ComparisonScreen::refresh()
{
    if (missionList.empty())
    {
        table->setRowCount(0);
        note->setText("Add missions first.");
        return;
    }

    const vector<ComparisonRow> rows = compareAlgorithms(missionList, quantumBox->value());
    table->setRowCount((int)rows.size());

    vector<vector<double>> values;
    for (const ComparisonRow& r : rows)
        values.push_back({ r.metrics.avgWaiting, r.metrics.avgTurnaround,
            r.metrics.avgResponse, double(r.metrics.contextSwitches), r.metrics.utilization });

    for (int r = 0; r < (int)rows.size(); r++)
    {
        auto* name = new QTableWidgetItem(QString::fromStdString(algorithmName(rows[r].algorithm)));
        table->setItem(r, 0, name);

        for (int c = 0; c < 5; c++)
        {
            // Lower is better everywhere except utilization.
            double best = values[0][c];
            for (const auto& v : values)
                best = c == 4 ? std::max(best, v[c]) : std::min(best, v[c]);

            auto* item = new QTableWidgetItem(QString::number(values[r][c], 'f', c == 3 ? 0 : 2));
            item->setTextAlignment(Qt::AlignCenter);
            if (qAbs(values[r][c] - best) < 1e-9)
            {
                item->setBackground(QColor("#C8E6C9"));
                item->setForeground(Qt::black);
            }
            table->setItem(r, c + 1, item);
        }
    }
    note->setText("Green = best value in the column.");
}