#ifndef COMPARISONCHART_H
#define COMPARISONCHART_H

#include <QWidget>
#include <QtCharts/QChartView>
#include <QtCharts/QBarSeries>
#include <QtCharts/QBarSet>
#include <QtCharts/QValueAxis>
#include <QtCharts/QBarCategoryAxis>
#include <QTabWidget>
#include <QVector>
#include "computationcontroller.h"
#include "ThresholdSettings.h"

QT_CHARTS_USE_NAMESPACE

class ComparisonChart : public QWidget {
    Q_OBJECT

public:
    explicit ComparisonChart(const QVector<OperationResult>& results,
                           const ThresholdSettings& thresholds,
                           QWidget *parent = nullptr);
    ~ComparisonChart();

private:
    void setupUI();
    void createProbabilityChart();
    void createTimeChart();
    void createCostChart();
    void createCountChart();
    void createEffectivenessChart();

    // Вспомогательная функция для добавления пороговой линии
    void addThresholdLine(QChart* chart, QBarCategoryAxis* axisX, QValueAxis* axisY,
                         double value, const QString& label, int categoryCount);

    QVector<OperationResult> results;
    ThresholdSettings thresholds;
    QTabWidget *tabWidget;
};

#endif // COMPARISONCHART_H
