#include "ResultsScreen.h"
#include "ResultsTable.h"
#include <QHeaderView>
#include <QLabel>
#include <QTableWidget>
#include <QVBoxLayout>

ResultsScreen::ResultsScreen(QWidget* parent) : QWidget(parent)
{
    title = new QLabel;
    table = new QTableWidget;
    table->verticalHeader()->hide();
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setSelectionMode(QAbstractItemView::NoSelection);
    summary = new QLabel;

    auto* layout = new QVBoxLayout(this);
    layout->addWidget(title);
    layout->addWidget(table, 1);
    layout->addWidget(summary);
    clear();
}

void ResultsScreen::clear()
{
    title->setText("<b>No results yet.</b> Run an algorithm in the Simulation screen.");
    table->clear();
    table->setRowCount(0);
    table->setColumnCount(0);
    summary->clear();
}

void ResultsScreen::setResults(const QString& algorithm, const MetricsSummary& metrics)
{
    const ResultsTableData results = buildResultsTable(metrics);

    title->setText("<b>Results: " + algorithm + "</b>");
    table->clear();
    table->setColumnCount((int)results.headers.size());
    table->setRowCount((int)results.rows.size() + 1);

    QStringList headers;
    for (const string& h : results.headers)
        headers << QString::fromStdString(h);
    table->setHorizontalHeaderLabels(headers);
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    auto fillRow = [this](int row, const vector<string>& cells, bool bold)
        {
            for (int c = 0; c < (int)cells.size(); c++)
            {
                auto* item = new QTableWidgetItem(QString::fromStdString(cells[c]));
                item->setTextAlignment(Qt::AlignCenter);
                QFont f = item->font();
                f.setBold(bold);
                item->setFont(f);
                table->setItem(row, c, item);
            }
        };
    for (int r = 0; r < (int)results.rows.size(); r++)
        fillRow(r, results.rows[r], false);
    fillRow((int)results.rows.size(), results.averageRow, true);

    QStringList lines;
    for (const string& s : results.summaryLines)
        lines << QString::fromStdString(s);
    summary->setText(lines.join("\n"));
}