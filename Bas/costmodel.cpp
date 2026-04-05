#include "costmodel.h"
#include <algorithm>

CostModel::CostModel() {
}

double CostModel::calculateTotalCost(const BAS& bas, int basCount, double operationTime) {
    double initialCost = calculateInitialCost(bas, basCount);
    double opCost = calculateOperationalCost(bas, basCount, operationTime);
    double operatorCost = calculateOperatorCost(bas, basCount, operationTime);
    double maintCost = calculateMaintenanceCost(bas, basCount, operationTime);

    return initialCost + opCost + operatorCost + maintCost;
}

double CostModel::calculateInitialCost(const BAS& bas, int basCount) {
    // Начальная стоимость развертывания
    return bas.getInitialCost() * basCount;
}

double CostModel::calculateOperationalCost(const BAS& bas, int basCount, double time) {
    // Стоимость эксплуатации БАС
    // time в минутах, переводим в часы
    double hours = time / 60.0;
    return bas.getHourlyCost() * basCount * hours;
}

double CostModel::calculateOperatorCost(const BAS& bas, int operatorCount, double time) {
    // Стоимость работы операторов
    // Предполагаем 1 оператор на 2 БАС
    double hours = time / 60.0;
    return bas.getOperatorCost() * operatorCount * hours;
}

double CostModel::calculateMaintenanceCost(const BAS& bas, int basCount, double time) {
    // Стоимость обслуживания (примерно 10% от операционной стоимости)
    double opCost = calculateOperationalCost(bas, basCount, time);
    return opCost * 0.1;
}

double CostModel::calculateCostPerHour(const BAS& bas, int basCount) {
    double hourlyCost = bas.getHourlyCost() * basCount;
    double operatorCost = bas.getOperatorCost() * ((basCount + 1) / 2); // 1 оператор на 2 БАС
    return hourlyCost + operatorCost;
}

double CostModel::calculateCostEffectiveness(double totalCost, double successProbability) {
    // Метрика эффективности затрат
    // Чем ниже, тем лучше (стоимость на единицу вероятности успеха)
    if (successProbability <= 0) return 1e9; // Очень высокое значение для невозможных операций

    return totalCost / successProbability;
}

double CostModel::calculateAmortization(const BAS& bas, double time) {
    // Амортизация оборудования (заглушка)
    return 0.0;
}
