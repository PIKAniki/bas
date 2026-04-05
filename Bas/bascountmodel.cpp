#include "bascountmodel.h"
#include <cmath>
#include <algorithm>

BASCountModel::BASCountModel() {
}

int BASCountModel::calculateRequiredBASCount(const BAS& bas, const Mountain& mountain, double targetProbability) {
    // Заглушка - формулы будут добавлены
    int countByArea = calculateBASByAreaCoverage(bas, mountain);
    int countByTime = calculateBASByTimeConstraints(bas, mountain, 240.0); // 4 часа по умолчанию

    return std::max(countByArea, countByTime);
}

int BASCountModel::calculateBASByAreaCoverage(const BAS& bas, const Mountain& mountain) {
    // Простой расчет на основе площади
    double mountainArea = mountain.getArea();
    double coveragePerBAS = calculateCoverageAreaPerBAS(bas, mountain.getHeight());

    if (coveragePerBAS <= 0) return 1;

    int count = static_cast<int>(std::ceil(mountainArea / coveragePerBAS));
    return std::max(1, count);
}

int BASCountModel::calculateBASByTimeConstraints(const BAS& bas, const Mountain& mountain, double maxTime) {
    // Заглушка для расчета по времени
    return 2;
}

int BASCountModel::calculateBASWithRedundancy(const BAS& bas, const Mountain& mountain, double reliabilityFactor) {
    int baseCount = calculateRequiredBASCount(bas, mountain, 0.9);
    return static_cast<int>(std::ceil(baseCount * reliabilityFactor));
}

double BASCountModel::calculateCoverageAreaPerBAS(const BAS& bas, double altitude) {
    // Упрощенный расчет площади покрытия
    // Формула будет заменена на реальную
    double fov = bas.getViewAngleOK() * M_PI / 180.0; // в радианы
    double width = 2.0 * altitude * std::tan(fov / 2.0);
    return width * width * 0.8; // Эффективная площадь с коэффициентом
}

double BASCountModel::calculateEffectiveSearchWidth(const BAS& bas) {
    // Заглушка
    return 100.0;
}
