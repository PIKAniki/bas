#ifndef COSTMODEL_H
#define COSTMODEL_H

#include "bas.h"
#include "Mountain.h"

class CostModel {
public:
    CostModel();

    // Основной метод расчета полной стоимости операции
    double calculateTotalCost(const BAS& bas, int basCount, double operationTime);

    // Компоненты стоимости
    double calculateInitialCost(const BAS& bas, int basCount);
    double calculateOperationalCost(const BAS& bas, int basCount, double time);
    double calculateOperatorCost(const BAS& bas, int operatorCount, double time);
    double calculateMaintenanceCost(const BAS& bas, int basCount, double time);

    // Расчет стоимости на час операции
    double calculateCostPerHour(const BAS& bas, int basCount);

    // Расчет эффективности затрат (cost-effectiveness)
    double calculateCostEffectiveness(double totalCost, double successProbability);

private:
    // Вспомогательные методы
    double calculateAmortization(const BAS& bas, double time);
};

#endif // COSTMODEL_H
