#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTableWidget>
#include <QPushButton>
#include <QLabel>
#include <QProgressBar>
#include <QVector>
#include "Mountain.h"
#include "mountainloaderservice.h"
#include "computationcontroller.h"
#include "ThresholdSettings.h"


class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onLoadCSVClicked();
    void onLoadTestDataClicked();
    void onCalculateClicked();
    void onMountainSelectionChanged();
    void onCalculationProgress(int current, int total);
    void onCalculationComplete(QVector<OperationResult> results);
    void onThresholdChanged();

private:
    void setupUI();
    void createMenuBar();
    void updateMountainTable();
    void updateBASList();
    void showResults(const QVector<OperationResult>& results);

    // UI компоненты
    QWidget *centralWidget;
    QTableWidget *mountainTable;
    QPushButton *loadCSVButton;
    QPushButton *loadTestDataButton;
    QPushButton *calculateButton;
    QLabel *statusLabel;
    QProgressBar *progressBar;
    QLabel *basListLabel;
    QLineEdit *probabilityThresholdEdit;
    QLineEdit *timeThresholdEdit;
    QLineEdit *costThresholdEdit;
    QLineEdit *countThresholdEdit;
    // Данные
    QVector<Mountain> mountains;
    Mountain selectedMountain;
    ThresholdSettings thresholdSettings;


    // Сервисы
    MountainLoaderService *mountainLoader;
    ComputationController *computationController;

    // Состояние
    bool isMountainSelected;
};

#endif // MAINWINDOW_H
