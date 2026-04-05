#ifndef BASCOUNTMODEL_H
#define BASCOUNTMODEL_H

#include "bas.h"
#include "Mountain.h"

class BASCountModel {
public:
    BASCountModel();

    // Основной метод расчета необходимого количества БАС
    int calculateRequiredBASCount(const BAS& bas, const Mountain& mountain, double targetProbability);

    // Расчет количества на основе покрытия площади
    int calculateBASByAreaCoverage(const BAS& bas, const Mountain& mountain);

    // Расчет количества на основе времени операции
    int calculateBASByTimeConstraints(const BAS& bas, const Mountain& mountain, double maxTime);

    // Расчет с учетом резервирования
    int calculateBASWithRedundancy(const BAS& bas, const Mountain& mountain, double reliabilityFactor);

private:
    // Вспомогательные методы
    double calculateCoverageAreaPerBAS(const BAS& bas, double altitude);
    double calculateEffectiveSearchWidth(const BAS& bas);
};

#endif // BASCOUNTMODEL_H
