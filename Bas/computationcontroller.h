#ifndef COMPUTATIONCONTROLLER_H
#define COMPUTATIONCONTROLLER_H

#include <QObject>
#include <QVector>
#include "bas.h"
#include "Mountain.h"
#include "probabilitymodel.h"
#include "bascountmodel.h"
#include "timemodel.h"
#include "costmodel.h"

// Структура для хранения результатов расчета
struct OperationResult {
    BAS bas;
    Mountain mountain;
    double probability;
    int basCount;
    double operationTime;
    double totalCost;
    double costEffectiveness;

    OperationResult() : probability(0), basCount(0), operationTime(0),
                       totalCost(0), costEffectiveness(0) {}
};

class ComputationController : public QObject {
    Q_OBJECT

public:
    explicit ComputationController(QObject *parent = nullptr);

    // Инициализация БАС (4 системы по умолчанию)
    void initializeDefaultBAS();

    // Добавление БАС
    void addBAS(const BAS& bas);
    QVector<BAS> getAllBAS() const { return basList; }

    // Основной метод расчета для выбранной горы и всех БАС
    QVector<OperationResult> calculateForMountain(const Mountain& mountain);

    // Определение лучшего БАС
    OperationResult findBestBAS(const QVector<OperationResult>& results,
                                const QString& criterion = "cost_effectiveness");

signals:
    void calculationProgress(int current, int total);
    void calculationComplete(QVector<OperationResult> results);

private:
    QVector<BAS> basList;

    // Модели для расчетов
    ProbabilityModel probabilityModel;
    BASCountModel basCountModel;
    TimeModel timeModel;
    CostModel costModel;

    // Расчет для одного БАС
    OperationResult calculateForSingleBAS(const BAS& bas, const Mountain& mountain);
};

#endif // COMPUTATIONCONTROLLER_H
