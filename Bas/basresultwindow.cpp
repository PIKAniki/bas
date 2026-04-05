#include "basresultwindow.h"
#include <QVBoxLayout>
#include <QHeaderView>
#include <QFont>
#include <QLabel>


BASResultWindow::BASResultWindow(const QVector<OperationResult>& results, QWidget *parent)
    : QWidget(parent), results(results) {

    reportGenerator = new ReportGenerator();

    // Установка флагов окна
    setWindowFlags(Qt::Window);
    setAttribute(Qt::WA_DeleteOnClose);

    setupUI();
    fillResultsTable();
    showDetailedReports();
    showBestBASReport();
}

BASResultWindow::~BASResultWindow() {
    delete reportGenerator;
}

void BASResultWindow::setupUI() {
    setWindowTitle("Результаты анализа БАС");
    resize(1000, 700);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    // Заголовок
    QLabel *titleLabel = new QLabel("Результаты расчетов для всех БАС");
    QFont titleFont = titleLabel->font();
    titleFont.setPointSize(12);
    titleFont.setBold(true);
    titleLabel->setFont(titleFont);
    titleLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(titleLabel);

    // Табы
    tabWidget = new QTabWidget();

    // Таб 1: Сводная таблица
    summaryTable = new QTableWidget();
    summaryTable->setColumnCount(6);
    summaryTable->setHorizontalHeaderLabels({
        "БАС",
        "Вероятность",
        "Количество",
        "Время (мин)",
        "Стоимость (₽)",
        "Эффективность"
    });
    summaryTable->horizontalHeader()->setStretchLastSection(true);
    summaryTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    summaryTable->setAlternatingRowColors(true);
    tabWidget->addTab(summaryTable, "Сводная таблица");

    // Таб 2: Детальные отчеты
    detailedText = new QTextEdit();
    detailedText->setReadOnly(true);
    detailedText->setFont(QFont("Courier", 10));
    tabWidget->addTab(detailedText, "Детальные отчеты");

    // Таб 3: Рекомендация
    bestBASText = new QTextEdit();
    bestBASText->setReadOnly(true);
    bestBASText->setFont(QFont("Courier", 10));
    tabWidget->addTab(bestBASText, "Рекомендованный БАС");

    mainLayout->addWidget(tabWidget);
}

void BASResultWindow::fillResultsTable() {
    summaryTable->setRowCount(results.size());

    for (int i = 0; i < results.size(); i++) {
        const OperationResult& result = results[i];

        summaryTable->setItem(i, 0, new QTableWidgetItem(result.bas.getName()));
        summaryTable->setItem(i, 1, new QTableWidgetItem(
            reportGenerator->formatProbability(result.probability)));
        summaryTable->setItem(i, 2, new QTableWidgetItem(
            QString::number(result.basCount)));
        summaryTable->setItem(i, 3, new QTableWidgetItem(
            QString::number(result.operationTime, 'f', 1)));
        summaryTable->setItem(i, 4, new QTableWidgetItem(
            reportGenerator->formatCost(result.totalCost)));
        summaryTable->setItem(i, 5, new QTableWidgetItem(
            reportGenerator->formatCost(result.costEffectiveness)));
    }

    summaryTable->resizeColumnsToContents();
}

void BASResultWindow::showDetailedReports() {
    QString fullReport;

    fullReport += reportGenerator->generateComparisonReport(results);
    fullReport += "\n\n";

    for (const OperationResult& result : results) {
        fullReport += reportGenerator->generateTextReport(result);
        fullReport += "\n\n";
    }

    detailedText->setPlainText(fullReport);
}

void BASResultWindow::showBestBASReport() {
    if (results.isEmpty()) {
        bestBASText->setPlainText("Нет данных для анализа.");
        return;
    }

    // Найти лучший БАС по эффективности затрат
    OperationResult best = results[0];
    for (const OperationResult& result : results) {
        if (result.costEffectiveness < best.costEffectiveness) {
            best = result;
        }
    }

    QString report = reportGenerator->generateBestBASReport(best, results);
    report += "\n\n";
    report += reportGenerator->generateTextReport(best);

    bestBASText->setPlainText(report);
}
