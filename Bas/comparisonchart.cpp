#include "comparisonchart.h"
#include <QtCharts/QBarCategoryAxis>
#include <QtCharts/QValueAxis>
#include <QtCharts/QLineSeries>
#include <QVBoxLayout>
#include <QLabel>
#include <QFont>


ComparisonChart::ComparisonChart(const QVector<OperationResult>& results,
                                 const ThresholdSettings& thresholds,
                                 QWidget *parent)
    : QWidget(parent), results(results), thresholds(thresholds) {

    // Установка флагов окна
    setWindowFlags(Qt::Window);
    setAttribute(Qt::WA_DeleteOnClose);

    setupUI();
    createProbabilityChart();
    createTimeChart();
    createCostChart();
    createCountChart();
    createEffectivenessChart();
}

ComparisonChart::~ComparisonChart() {
}

void ComparisonChart::setupUI() {
    setWindowTitle("Графики сравнения БАС");
    resize(1000, 700);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    QLabel *titleLabel = new QLabel("Сравнительный анализ характеристик БАС");
    QFont titleFont = titleLabel->font();
    titleFont.setPointSize(12);
    titleFont.setBold(true);
    titleLabel->setFont(titleFont);
    titleLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(titleLabel);

    tabWidget = new QTabWidget();
    mainLayout->addWidget(tabWidget);
}

void ComparisonChart::createProbabilityChart() {
    QStringList categories;

    // Создаем отдельные наборы для прошедших и не прошедших порог
    QBarSet *passedSet = new QBarSet("Прошли порог");
    QBarSet *failedSet = new QBarSet("Не прошли порог");

    passedSet->setColor(QColor(76, 175, 80));  // Зеленый
    failedSet->setColor(QColor(244, 67, 54));  // Красный

    for (const OperationResult& result : results) {
        categories << result.bas.getName();
        double probPercent = result.probability * 100;

        if (probPercent >= thresholds.probabilityThreshold) {
            *passedSet << probPercent;
            *failedSet << 0;
        } else {
            *passedSet << 0;
            *failedSet << probPercent;
        }
    }

    QBarSeries *series = new QBarSeries();
    series->append(passedSet);
    series->append(failedSet);

    QChart *chart = new QChart();
    chart->addSeries(series);
    chart->setTitle("Вероятность выполнения операции (%)");
    chart->setAnimationOptions(QChart::SeriesAnimations);

    QBarCategoryAxis *axisX = new QBarCategoryAxis();
    axisX->append(categories);
    chart->addAxis(axisX, Qt::AlignBottom);
    series->attachAxis(axisX);

    QValueAxis *axisY = new QValueAxis();
    axisY->setRange(0, 100);
    axisY->setTitleText("Вероятность (%)");
    chart->addAxis(axisY, Qt::AlignLeft);
    series->attachAxis(axisY);

    chart->legend()->setVisible(true);
    chart->legend()->setAlignment(Qt::AlignTop);

    // Добавляем пороговую линию
    addThresholdLine(chart, axisX, axisY, thresholds.probabilityThreshold,
                    QString("Минимальный порог (%1%)").arg(thresholds.probabilityThreshold),
                    categories.size());

    QChartView *chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);

    tabWidget->addTab(chartView, "Вероятность");
}

void ComparisonChart::createTimeChart() {
    QStringList categories;

    // Создаем отдельные наборы для лучших и худших по времени
    QBarSet *goodSet = new QBarSet("В пределах нормы");
    QBarSet *badSet = new QBarSet("Превышение");

    goodSet->setColor(QColor(76, 175, 80));  // Зеленый
    badSet->setColor(QColor(255, 152, 0));   // Оранжевый

    for (const OperationResult& result : results) {
        categories << result.bas.getName();

        if (result.operationTime <= thresholds.timeThreshold) {
            *goodSet << result.operationTime;
            *badSet << 0;
        } else {
            *goodSet << 0;
            *badSet << result.operationTime;
        }
    }

    QBarSeries *series = new QBarSeries();
    series->append(goodSet);
    series->append(badSet);

    QChart *chart = new QChart();
    chart->addSeries(series);
    chart->setTitle("Время выполнения операции (мин)");
    chart->setAnimationOptions(QChart::SeriesAnimations);

    QBarCategoryAxis *axisX = new QBarCategoryAxis();
    axisX->append(categories);
    chart->addAxis(axisX, Qt::AlignBottom);
    series->attachAxis(axisX);

    QValueAxis *axisY = new QValueAxis();
    axisY->setTitleText("Время (мин)");
    chart->addAxis(axisY, Qt::AlignLeft);
    series->attachAxis(axisY);

    chart->legend()->setVisible(true);
    chart->legend()->setAlignment(Qt::AlignTop);

    // Добавляем пороговую линию
    addThresholdLine(chart, axisX, axisY, thresholds.timeThreshold,
                    QString("Максимальное время (%1 мин)").arg(thresholds.timeThreshold),
                    categories.size());

    QChartView *chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);

    tabWidget->addTab(chartView, "Время");
}

void ComparisonChart::createCostChart() {
    QStringList categories;

    // Создаем отдельные наборы для бюджетных и дорогих решений
    QBarSet *budgetSet = new QBarSet("Стоимость");

    for (const OperationResult& result : results) {
        categories << result.bas.getName();
        double costInThousands = result.totalCost / 1000.0;
        *budgetSet << costInThousands;
    }

    QBarSeries *series = new QBarSeries();
    series->append(budgetSet);

    QChart *chart = new QChart();
    chart->addSeries(series);
    chart->setTitle("Стоимость операции (тыс. ₽)");
    chart->setAnimationOptions(QChart::SeriesAnimations);

    QBarCategoryAxis *axisX = new QBarCategoryAxis();
    axisX->append(categories);
    chart->addAxis(axisX, Qt::AlignBottom);
    series->attachAxis(axisX);

    QValueAxis *axisY = new QValueAxis();
    axisY->setTitleText("Стоимость (тыс. ₽)");
    chart->addAxis(axisY, Qt::AlignLeft);
    series->attachAxis(axisY);

    chart->legend()->setVisible(true);
    chart->legend()->setAlignment(Qt::AlignTop);

    QChartView *chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);

    tabWidget->addTab(chartView, "Стоимость");
}

void ComparisonChart::createCountChart() {
    QStringList categories;

    // Создаем отдельные наборы для оптимального и избыточного количества
    QBarSet *countSet = new QBarSet("Количество БАС");


    for (const OperationResult& result : results) {
        categories << result.bas.getName();
        *countSet << result.basCount;
    }

    QBarSeries *series = new QBarSeries();
    series->append(countSet);

    QChart *chart = new QChart();
    chart->addSeries(series);
    chart->setTitle("Необходимое количество БАС");
    chart->setAnimationOptions(QChart::SeriesAnimations);

    QBarCategoryAxis *axisX = new QBarCategoryAxis();
    axisX->append(categories);
    chart->addAxis(axisX, Qt::AlignBottom);
    series->attachAxis(axisX);

    QValueAxis *axisY = new QValueAxis();
    axisY->setTitleText("Количество (шт)");
    chart->addAxis(axisY, Qt::AlignLeft);
    series->attachAxis(axisY);

    chart->legend()->setVisible(true);
    chart->legend()->setAlignment(Qt::AlignTop);


    QChartView *chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);

    tabWidget->addTab(chartView, "Количество");
}

void ComparisonChart::createEffectivenessChart() {
    QBarSet *set = new QBarSet("Эффективность");
    QStringList categories;

    for (const OperationResult& result : results) {
        *set << (result.costEffectiveness / 1000.0);
        categories << result.bas.getName();
    }

    QBarSeries *series = new QBarSeries();
    series->append(set);

    QChart *chart = new QChart();
    chart->addSeries(series);
    chart->setTitle("Эффективность затрат (тыс. ₽/вероятность)");
    chart->setAnimationOptions(QChart::SeriesAnimations);

    QBarCategoryAxis *axisX = new QBarCategoryAxis();
    axisX->append(categories);
    chart->addAxis(axisX, Qt::AlignBottom);
    series->attachAxis(axisX);

    QValueAxis *axisY = new QValueAxis();
    axisY->setTitleText("Эффективность (меньше = лучше)");
    chart->addAxis(axisY, Qt::AlignLeft);
    series->attachAxis(axisY);

    chart->legend()->setVisible(false);

    QChartView *chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);

    tabWidget->addTab(chartView, "Эффективность");
}

void ComparisonChart::addThresholdLine(QChart* chart, QBarCategoryAxis* axisX, QValueAxis* axisY,
                                       double value, const QString& label, int categoryCount) {
    if (!chart || !axisX || !axisY || categoryCount == 0) return;

    // Создаем вспомогательную числовую ось X для линии
    QValueAxis* lineAxisX = new QValueAxis();
    lineAxisX->setRange(-0.5, categoryCount - 0.5);
    lineAxisX->setVisible(false); // Скрываем эту ось

    // Создаем линейную серию
    QLineSeries* lineSeries = new QLineSeries();
    lineSeries->setName(label);

    // Добавляем точки для горизонтальной линии
    lineSeries->append(-0.5, value);
    lineSeries->append(categoryCount - 0.5, value);

    // Добавляем серию к графику
    chart->addSeries(lineSeries);

    // Добавляем вспомогательную ось и привязываем к ней линию
    chart->addAxis(lineAxisX, Qt::AlignBottom);
    lineSeries->attachAxis(lineAxisX);
    lineSeries->attachAxis(axisY);

    // Настраиваем внешний вид линии
    QPen pen(Qt::red, 2, Qt::DashLine);
    lineSeries->setPen(pen);
}
