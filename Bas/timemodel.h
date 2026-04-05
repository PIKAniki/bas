#ifndef TIMEMODEL_H
#define TIMEMODEL_H

#include "bas.h"
#include "Mountain.h"

class TimeModel {
public:
    TimeModel();

    // Основной метод расчета времени операции
    double calculateTotalOperationTime(const BAS& bas, const Mountain& mountain, int basCount);

    // Компоненты времени
    double calculateFlightTime(const BAS& bas, const Mountain& mountain);
    double calculateSearchTime(const BAS& bas, const Mountain& mountain, int basCount);
    double calculateChargeTime(const BAS& bas, int numberOfFlights);
    double calculateDeploymentTime(const BAS& bas, int basCount);

    // Расчет количества рейсов
    int calculateNumberOfFlights(const BAS& bas, const Mountain& mountain);

private:
    // Вспомогательные методы
    double calculatePathLength(const BAS& bas, const Mountain& mountain);
    double calculateAverageSpeed(const BAS& bas, const Mountain& mountain);
};

#endif // TIMEMODEL_H
