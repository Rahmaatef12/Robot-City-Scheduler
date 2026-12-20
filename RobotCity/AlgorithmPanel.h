#pragma once
#include <QWidget>
#include "RunController.h"

class QComboBox;
class QLabel;
class QSpinBox;

// Algorithm selector with Run and Reset.
// The quantum field is visible only when Round Robin is selected.
class AlgorithmPanel : public QWidget
{
    Q_OBJECT

public:
    explicit AlgorithmPanel(QWidget* parent = nullptr);

    Algorithm algorithm() const;
    int quantum() const;
    void setAlgorithm(Algorithm algorithm);

signals:
    void runRequested();
    void resetRequested();

private:
    QComboBox* selector;
    QLabel* quantumLabel;
    QSpinBox* quantumBox;
};