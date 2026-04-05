#include "mainwindow.h"
#include "basresultwindow.h"
#include "comparisonchart.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QFileDialog>
#include <QMessageBox>
#include <QMenuBar>
#include <QAction>
#include <QHeaderView>
#include <QGroupBox>
#include <QLineEdit>
#include <QStatusBar>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), isMountainSelected(false) {

    mountainLoader = new MountainLoaderService();
    computationController = new ComputationController(this);

    connect(computationController, &ComputationController::calculationProgress,
            this, &MainWindow::onCalculationProgress);
    connect(computationController, &ComputationController::calculationComplete,
            this, &MainWindow::onCalculationComplete);

    setupUI();
    createMenuBar();
    updateBASList();
}

MainWindow::~MainWindow() {
    delete mountainLoader;
}

void MainWindow::setupUI() {
    setWindowTitle("БАС Analyzer - Система анализа беспилотных авиационных систем");
    setMinimumSize(900, 700);

    centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);

    // Заголовок
    QLabel *titleLabel = new QLabel("Анализ эффективности БАС для поисково-спасательных операций");
    QFont titleFont = titleLabel->font();
    titleFont.setPointSize(14);
    titleFont.setBold(true);
    titleLabel->setFont(titleFont);
    titleLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(titleLabel);

    // Панель настройки порогов
    QGroupBox *thresholdGroup = new QGroupBox("Настройка пороговых значений");
    QGridLayout *thresholdLayout = new QGridLayout(thresholdGroup);

    // Вероятность
    QLabel *probLabel = new QLabel("Минимальная вероятность (%):");
    probabilityThresholdEdit = new QLineEdit("70");
    probabilityThresholdEdit->setMaximumWidth(100);
    connect(probabilityThresholdEdit, &QLineEdit::textChanged, this, &MainWindow::onThresholdChanged);
    thresholdLayout->addWidget(probLabel, 0, 0);
    thresholdLayout->addWidget(probabilityThresholdEdit, 0, 1);

    // Время
    QLabel *timeLabel = new QLabel("Максимальное время (мин):");
    timeThresholdEdit = new QLineEdit("240");
    timeThresholdEdit->setMaximumWidth(100);
    connect(timeThresholdEdit, &QLineEdit::textChanged, this, &MainWindow::onThresholdChanged);
    thresholdLayout->addWidget(timeLabel, 0, 2);
    thresholdLayout->addWidget(timeThresholdEdit, 0, 3);


    thresholdLayout->setColumnStretch(4, 1);
    mainLayout->addWidget(thresholdGroup);

    // Панель загрузки данных
    QGroupBox *loadGroup = new QGroupBox("Загрузка данных о горах");
    QHBoxLayout *loadLayout = new QHBoxLayout(loadGroup);

    loadCSVButton = new QPushButton("Загрузить из CSV");
    loadTestDataButton = new QPushButton("Загрузить тестовые данные");

    connect(loadCSVButton, &QPushButton::clicked, this, &MainWindow::onLoadCSVClicked);
    connect(loadTestDataButton, &QPushButton::clicked, this, &MainWindow::onLoadTestDataClicked);

    loadLayout->addWidget(loadCSVButton);
    loadLayout->addWidget(loadTestDataButton);
    loadLayout->addStretch();

    mainLayout->addWidget(loadGroup);

    // Таблица гор
    QGroupBox *mountainGroup = new QGroupBox("Доступные горы");
    QVBoxLayout *mountainLayout = new QVBoxLayout(mountainGroup);

    mountainTable = new QTableWidget(0, 10);
    mountainTable->setHorizontalHeaderLabels({"ID",
                                              "Название",
                                              "Высота сектора (м)",
                                              "Площадь (км²)",
                                              "Kконтр",
                                              "Kтермоконтр",
                                              "Kперекрытия",
                                              "𝐷_баз [м]",
                                              "∆𝐻[м]",
                                              "λ"
                                             });
    mountainTable->horizontalHeader()->setStretchLastSection(true);
    mountainTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    mountainTable->setSelectionMode(QAbstractItemView::SingleSelection);
    mountainTable->setEditTriggers(QAbstractItemView::NoEditTriggers);

    connect(mountainTable, &QTableWidget::itemSelectionChanged,
            this, &MainWindow::onMountainSelectionChanged);

    mountainLayout->addWidget(mountainTable);
    mainLayout->addWidget(mountainGroup);

    // Информация о БАС
    QGroupBox *basGroup = new QGroupBox("Доступные БАС для анализа");
    QVBoxLayout *basLayout = new QVBoxLayout(basGroup);

    basListLabel = new QLabel("Загрузка...");
    basListLabel->setWordWrap(true);
    basLayout->addWidget(basListLabel);

    mainLayout->addWidget(basGroup);

    // Панель управления
    QHBoxLayout *controlLayout = new QHBoxLayout();

    calculateButton = new QPushButton("Выполнить расчет");
    calculateButton->setEnabled(false);
    calculateButton->setMinimumHeight(40);
    QFont buttonFont = calculateButton->font();
    buttonFont.setPointSize(11);
    buttonFont.setBold(true);
    calculateButton->setFont(buttonFont);

    connect(calculateButton, &QPushButton::clicked, this, &MainWindow::onCalculateClicked);

    controlLayout->addStretch();
    controlLayout->addWidget(calculateButton);
    controlLayout->addStretch();

    mainLayout->addLayout(controlLayout);

    // Прогресс бар
    progressBar = new QProgressBar();
    progressBar->setVisible(false);
    mainLayout->addWidget(progressBar);

    // Статус бар
    statusLabel = new QLabel("Готов к работе. Загрузите данные о горах.");
    statusBar()->addWidget(statusLabel, 1);
}

void MainWindow::createMenuBar() {
    QMenuBar *menuBar = new QMenuBar(this);
    setMenuBar(menuBar);

    QMenu *fileMenu = menuBar->addMenu("&Файл");

    QAction *loadAction = new QAction("&Загрузить CSV", this);
    connect(loadAction, &QAction::triggered, this, &MainWindow::onLoadCSVClicked);
    fileMenu->addAction(loadAction);

    QAction *loadTestAction = new QAction("Загрузить &тестовые данные", this);
    connect(loadTestAction, &QAction::triggered, this, &MainWindow::onLoadTestDataClicked);
    fileMenu->addAction(loadTestAction);

    fileMenu->addSeparator();

    QAction *exitAction = new QAction("&Выход", this);
    connect(exitAction, &QAction::triggered, this, &QWidget::close);
    fileMenu->addAction(exitAction);

    QMenu *helpMenu = menuBar->addMenu("&Справка");

    QAction *aboutAction = new QAction("&О программе", this);
    connect(aboutAction, &QAction::triggered, [this]() {
        QMessageBox::about(this, "О программе",
            "БАС Analyzer v1.0\n\n"
            "Система анализа эффективности беспилотных авиационных систем "
            "для поисково-спасательных операций в горной местности.\n\n"
            "Разработано для оценки и сравнения различных БАС.");
    });
    helpMenu->addAction(aboutAction);
}

void MainWindow::updateMountainTable() {
    mountainTable->setRowCount(0);
    QLocale cLocale = QLocale::c();
    for (const Mountain& m : mountains) {
        int row = mountainTable->rowCount();
        mountainTable->insertRow(row);

        mountainTable->setItem(row, 0, new QTableWidgetItem(QString::number(m.getId())));
        mountainTable->setItem(row, 1, new QTableWidgetItem(m.getName()));
        mountainTable->setItem(row, 2, new QTableWidgetItem(cLocale.toString(m.getHeight(), 'f', 0))); // Высота: без знаков после запятой
        mountainTable->setItem(row, 3, new QTableWidgetItem(cLocale.toString(m.getArea(), 'f', 0))); // Площадь: без знаков после запятой
        mountainTable->setItem(row, 4, new QTableWidgetItem(cLocale.toString(m.getKkontr(), 'f', 1))); // Kkontr: 1 знак (0.3)
        mountainTable->setItem(row, 5, new QTableWidgetItem(cLocale.toString(m.getKtermo(), 'f', 1))); // Ktermo: 1 знак (0.8)
        mountainTable->setItem(row, 6, new QTableWidgetItem(cLocale.toString(m.getKperek(), 'f', 1))); // Kperek: 1 знак (1.8)
        mountainTable->setItem(row, 7, new QTableWidgetItem(cLocale.toString(m.getDbaz(), 'f', 0))); // Dbaz: без знаков
        mountainTable->setItem(row, 8, new QTableWidgetItem(cLocale.toString(m.getDeltaH(), 'f', 0))); // DeltaH: без знаков
        mountainTable->setItem(row, 9, new QTableWidgetItem(cLocale.toString(m.getLambda(), 'f', 0)));
    }

    statusLabel->setText(QString("Загружено гор: %1").arg(mountains.size()));
}

void MainWindow::updateBASList() {
    QVector<BAS> basList = computationController->getAllBAS();

    QString basText = QString("В системе доступно %1 БАС для анализа:\n").arg(basList.size());

    for (int i = 0; i < basList.size(); i++) {
        basText += QString("%1. %2\n").arg(i + 1).arg(basList[i].getName());
    }

    basListLabel->setText(basText);
}

void MainWindow::onLoadCSVClicked() {
    QString initialDir = QDir::homePath();
    QString fileName = QFileDialog::getOpenFileName(this,
        "Выберите CSV файл с данными о горах",
        initialDir,
        "All Files (*)");

    if (fileName.isEmpty()) return;

    mountains = mountainLoader->loadFromCSV(fileName);

    if (mountains.isEmpty()) {
        QMessageBox::warning(this, "Ошибка",
            "Не удалось загрузить данные из файла или файл пустой.");
        return;
    }

    updateMountainTable();
    QMessageBox::information(this, "Успех",
        QString("Загружено %1 гор(ы) из файла.").arg(mountains.size()));
}

void MainWindow::onLoadTestDataClicked() {
    mountains = mountainLoader->loadTestData();
    updateMountainTable();

    QMessageBox::information(this, "Тестовые данные",
        QString("Загружено %1 тестовых гор.").arg(mountains.size()));
}

void MainWindow::onCalculateClicked() {
    if (!isMountainSelected) {
        QMessageBox::warning(this, "Ошибка", "Пожалуйста, выберите гору из таблицы.");
        return;
    }

    calculateButton->setEnabled(false);
    progressBar->setVisible(true);
    progressBar->setValue(0);
    statusLabel->setText("Выполняется расчет...");

    // Запуск расчетов
    computationController->calculateForMountain(selectedMountain);
}

void MainWindow::onMountainSelectionChanged() {
    QList<QTableWidgetItem*> selectedItems = mountainTable->selectedItems();

    if (selectedItems.isEmpty()) {
        isMountainSelected = false;
        calculateButton->setEnabled(false);
        return;
    }

    int row = selectedItems[0]->row();
    int mountainId = mountainTable->item(row, 0)->text().toInt();

    // Найти выбранную гору
    for (const Mountain& m : mountains) {
        if (m.getId() == mountainId) {
            selectedMountain = m;
            isMountainSelected = true;
            calculateButton->setEnabled(true);
            statusLabel->setText(QString("Выбрана гора: %1").arg(m.getName()));
            break;
        }
    }
}

void MainWindow::onCalculationProgress(int current, int total) {
    progressBar->setMaximum(total);
    progressBar->setValue(current);
    statusLabel->setText(QString("Расчет %1 из %2...").arg(current).arg(total));
}

void MainWindow::onCalculationComplete(QVector<OperationResult> results) {
    progressBar->setVisible(false);
    calculateButton->setEnabled(true);
    statusLabel->setText("Расчет завершен");

    showResults(results);
}

void MainWindow::onThresholdChanged() {
    // Обновляем пороговые значения при изменении
    bool ok;
    double probValue = probabilityThresholdEdit->text().toDouble(&ok);
    if (ok && probValue >= 0 && probValue <= 100) {
        thresholdSettings.probabilityThreshold = probValue;
    }

    double timeValue = timeThresholdEdit->text().toDouble(&ok);
    if (ok && timeValue > 0) {
        thresholdSettings.timeThreshold = timeValue;
    }

}

void MainWindow::showResults(const QVector<OperationResult>& results) {
    // Показать окно с результатами
    BASResultWindow *resultWindow = new BASResultWindow(results, nullptr);
    resultWindow->setAttribute(Qt::WA_DeleteOnClose);
    resultWindow->setWindowFlags(Qt::Window);
    resultWindow->show();
    resultWindow->raise();
    resultWindow->activateWindow();

    // Показать графики сравнения с настройками порогов
    ComparisonChart *chartWindow = new ComparisonChart(results, thresholdSettings, nullptr);
    chartWindow->setAttribute(Qt::WA_DeleteOnClose);
    chartWindow->setWindowFlags(Qt::Window);
    chartWindow->show();
    chartWindow->raise();
    chartWindow->activateWindow();
}
