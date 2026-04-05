#include "timemodel.h"
#include <cmath>
#include <algorithm>

TimeModel::TimeModel() {
}

double TimeModel::calculateTotalOperationTime(const BAS& bas, const Mountain& mountain, int basCount) {
    double flightTime = calculateFlightTime(bas, mountain);
    double searchTime = calculateSearchTime(bas, mountain, basCount);
    int flights = calculateNumberOfFlights(bas, mountain);
    double chargeTime = calculateChargeTime(bas, flights);
    double deployTime = calculateDeploymentTime(bas, basCount);

    // Общее время (формула будет уточнена)
    return deployTime + flightTime + searchTime + chargeTime;
}

double TimeModel::calculateFlightTime(const BAS& bas, const Mountain& mountain) {
    // Время на перелет к зоне поиска и обратно
    double pathLength = calculatePathLength(bas, mountain);
    double avgSpeed = calculateAverageSpeed(bas, mountain);

    if (avgSpeed <= 0) return 0;

    return pathLength / avgSpeed / 60.0; // в минутах
}

double TimeModel::calculateSearchTime(const BAS& bas, const Mountain& mountain, int basCount) {
    // Заглушка - формула будет добавлена
    double area = mountain.getArea();
    double searchSpeed = bas.getCruiseSpeed();
    double effectiveWidth = 100.0; // будет рассчитываться

    if (searchSpeed <= 0 || effectiveWidth <= 0 || basCount <= 0) return 0;

    return (area / (searchSpeed * effectiveWidth * basCount)) / 60.0; // в минутах
}

double TimeModel::calculateChargeTime(const BAS& bas, int numberOfFlights) {
    // Количество зарядок = количество рейсов - 1
    int charges = std::max(0, numberOfFlights - 1);
    return charges * bas.getChargeTime();
}

double TimeModel::calculateDeploymentTime(const BAS& bas, int basCount) {
    // Время на развертывание системы (заглушка)
    return 15.0 * basCount; // 15 минут на каждый БАС
}

int TimeModel::calculateNumberOfFlights(const BAS& bas, const Mountain& mountain) {
    // Упрощенный расчет количества вылетов
    // Формула будет уточнена
    return 3;
}

double TimeModel::calculatePathLength(const BAS& bas, const Mountain& mountain) {
    // Упрощенная оценка длины пути
    return std::sqrt(mountain.getArea()) * 2.0;
}

double TimeModel::calculateAverageSpeed(const BAS& bas, const Mountain& mountain) {
    // Средняя скорость с учетом подъема и крейсерского полета
    double vertSpeed = bas.getVerticalSpeed();
    double cruiseSpeed = bas.getCruiseSpeed();
    double height = mountain.getHeight();

    // Упрощенная формула
    return (cruiseSpeed + vertSpeed) / 2.0;
}
