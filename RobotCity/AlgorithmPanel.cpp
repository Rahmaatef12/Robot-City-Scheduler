#include "AlgorithmPanel.h"
#include <QComboBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QSpinBox>

AlgorithmPanel::AlgorithmPanel(QWidget* parent) : QWidget(parent)
{
    selector = new QComboBox;
    for (Algorithm a : allAlgorithms())
        selector->addItem(QString::fromStdString(algorithmName(a)), int(a));

    quantumLabel = new QLabel("Quantum");
    quantumBox = new QSpinBox;
    quantumBox->setRange(1, 100);
    quantumBox->setValue(2);

    auto* runButton = new QPushButton("Run");
    auto* resetButton = new QPushButton("Reset");

    auto* layout = new QHBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addWidget(new QLabel("Algorithm"));
    layout->addWidget(selector);
    layout->addWidget(quantumLabel);
    layout->addWidget(quantumBox);
    layout->addWidget(runButton);
    layout->addWidget(resetButton);
    layout->addStretch();

    auto showQuantum = [this]
        {
            bool rr = algorithm() == Algorithm::RoundRobin;
            quantumLabel->setVisible(rr);
            quantumBox->setVisible(rr);
        };
    showQuantum();

    connect(selector, &QComboBox::currentIndexChanged, this, showQuantum);
    connect(runButton, &QPushButton::clicked, this, &AlgorithmPanel::runRequested);
    connect(resetButton, &QPushButton::clicked, this, &AlgorithmPanel::resetRequested);
}

Algorithm AlgorithmPanel::algorithm() const
{
    return Algorithm(selector->currentData().toInt());
}

int AlgorithmPanel::quantum() const
{
    return quantumBox->value();
}

void AlgorithmPanel::setAlgorithm(Algorithm algorithm)
{
    selector->setCurrentIndex(selector->findData(int(algorithm)));
}