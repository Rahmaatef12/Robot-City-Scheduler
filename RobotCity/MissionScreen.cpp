#include "MissionScreen.h"
#include "GanttChart.h"
#include "Validation.h"
#include <QComboBox>
#include <QFormLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QPushButton>
#include <QSpinBox>
#include <QTableWidget>
#include <QVBoxLayout>
#include <algorithm>

static QSpinBox* makeBox(int low, int high, int value)
{
    auto* box = new QSpinBox;
    box->setRange(low, high);
    box->setValue(value);
    return box;
}

MissionScreen::MissionScreen(QWidget* parent) : QWidget(parent)
{
    // The ranges allow wrong values on purpose: validateMission() rejects them
    // and the user sees why.
    idBox = makeBox(1, 999, 1);
    typeBox = new QComboBox;
    typeBox->addItems({ "Delivery", "Repair", "Rescue", "Charging" });
    arrivalBox = makeBox(-99, 999, 0);
    burstBox = makeBox(-99, 200, 1);
    priorityBox = makeBox(0, 99, 1);

    auto* form = new QFormLayout;
    form->addRow("ID", idBox);
    form->addRow("Type", typeBox);
    form->addRow("Arrival time", arrivalBox);
    form->addRow("Burst time", burstBox);
    form->addRow("Priority (1 = highest)", priorityBox);

    auto* addButton = new QPushButton("Add mission");
    auto* removeButton = new QPushButton("Remove selected");
    auto* clearButton = new QPushButton("Clear all");
    auto* sampleButton = new QPushButton("Load sample missions");
    message = new QLabel;
    message->setWordWrap(true);

    auto* box = new QGroupBox("New mission");
    auto* left = new QVBoxLayout(box);
    left->addLayout(form);
    left->addWidget(addButton);
    left->addWidget(message);
    left->addStretch();
    left->addWidget(removeButton);
    left->addWidget(clearButton);
    left->addWidget(sampleButton);
    box->setFixedWidth(280);

    table = new QTableWidget(0, 5);
    table->setHorizontalHeaderLabels({ "ID", "Type", "Arrival", "Burst", "Priority" });
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->verticalHeader()->hide();
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);

    auto* layout = new QHBoxLayout(this);
    layout->addWidget(box);
    layout->addWidget(table, 1);

    connect(addButton, &QPushButton::clicked, this, [this]
        {
            Mission m;
            m.id = idBox->value();
            m.type = typeBox->currentText().toStdString();
            m.arrival = arrivalBox->value();
            m.burst = burstBox->value();
            m.priority = priorityBox->value();
            m.remaining = m.burst;
            addMission(m);
        });
    connect(removeButton, &QPushButton::clicked, this, &MissionScreen::removeSelected);
    connect(clearButton, &QPushButton::clicked, this, &MissionScreen::clearAll);
    connect(sampleButton, &QPushButton::clicked, this, &MissionScreen::loadSample);
}

bool MissionScreen::addMission(const Mission& m)
{
    if (!validateMission(m, missionList))
    {
        QString reason = "This ID is already used.";
        if (m.arrival < 0)        reason = "Arrival time cannot be negative.";
        else if (m.burst <= 0)    reason = "Burst time must be greater than 0.";
        else if (m.priority <= 0) reason = "Priority must be 1 or more.";
        else if (m.type.empty())  reason = "Choose a mission type.";
        message->setStyleSheet("color: #B71C1C;");
        message->setText(reason);
        return false;
    }

    missionList.push_back(m);
    message->setStyleSheet("color: #2E7D32;");
    message->setText(QString("Mission M%1 added.").arg(m.id));
    refresh();
    return true;
}

void MissionScreen::loadSample()
{
    // The common test set, so results can be compared between team members.
    missionList = {
        { 1, "Delivery", 0, 7, 3, 7 },
        { 2, "Repair",   2, 4, 2, 4 },
        { 3, "Rescue",   4, 1, 1, 1 },
        { 4, "Charging", 5, 4, 4, 4 },
        { 5, "Rescue",   6, 3, 1, 3 },
    };
    message->setStyleSheet("color: #2E7D32;");
    message->setText("Sample missions loaded.");
    refresh();
}

void MissionScreen::removeSelected()
{
    int row = table->currentRow();
    if (row < 0 || row >= (int)missionList.size())
        return;
    missionList.erase(missionList.begin() + row);
    message->clear();
    refresh();
}

void MissionScreen::clearAll()
{
    missionList.clear();
    message->clear();
    refresh();
}

void MissionScreen::refresh()
{
    table->setRowCount((int)missionList.size());
    int nextId = 1;
    for (int r = 0; r < (int)missionList.size(); r++)
    {
        const Mission& m = missionList[r];
        const QStringList cells = { QString::number(m.id), QString::fromStdString(m.type),
            QString::number(m.arrival), QString::number(m.burst), QString::number(m.priority) };
        for (int c = 0; c < cells.size(); c++)
        {
            auto* item = new QTableWidgetItem(cells[c]);
            item->setTextAlignment(Qt::AlignCenter);
            if (c == 1)
                item->setForeground(QColor(QString::fromStdString(colorForType(m.type))));
            table->setItem(r, c, item);
        }
        nextId = std::max(nextId, m.id + 1);
    }
    table->setCurrentCell(-1, -1);
    idBox->setValue(nextId);
    emit missionsChanged();
}