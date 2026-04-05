#ifndef BASRESULTWINDOW_H
#define BASRESULTWINDOW_H

#include <QWidget>
#include <QTabWidget>
#include <QTextEdit>
#include <QTableWidget>
#include <QVector>
#include "computationcontroller.h"
#include "reportgenerator.h"

class BASResultWindow : public QWidget {
    Q_OBJECT

public:
    explicit BASResultWindow(const QVector<OperationResult>& results, QWidget *parent = nullptr);
    ~BASResultWindow();

private:
    void setupUI();
    void fillResultsTable();
    void showDetailedReports();
    void showBestBASReport();

    QVector<OperationResult> results;
    ReportGenerator *reportGenerator;

    // UI компоненты
    QTabWidget *tabWidget;
    QTableWidget *summaryTable;
    QTextEdit *detailedText;
    QTextEdit *bestBASText;
};

#endif // BASRESULTWINDOW_H
