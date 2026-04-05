#include "computationcontroller.h"
#include <algorithm>
#include <limits>

ComputationController::ComputationController(QObject *parent)
    : QObject(parent) {
    initializeDefaultBAS();
}

void ComputationController::initializeDefaultBAS() {
    // БАС 1: DJI Matrice 30T
    BAS bas1("DJI Matrice 30T",
             41,      // t_charge [мин]
             23,      // v_cruise [м/с]
             6,       // v_vertical [м/с]
             1.5,      // d_turn [м]
             1.6,     // p_sensor_ok [мкм]
             6.83,      // f_ok [мм]
             82.9,      // alpha_ok [градусы]
             12,      // p_sensor_tk [мкм]
             13.5,      // f_tk [мм]
             40.6,      // alpha_tk [градусы]
             true,    // has_recco
             10000,    // c_hour [руб/ч]
             5000,    // c_operator [руб/ч]
             1000000);  // c_initial [руб]

    // БАС 2: DJI Matrice 350 RTK
    BAS bas2("DJI Matrice 350 RTK",
             55,      // t_charge [мин]
             23,      // v_cruise [м/с]
             6,       // v_vertical [м/с]
             1.5,       // d_turn [м]
             2.4,     // p_sensor_ok [мкм]
             6.83,      // f_ok [мм]
             82.9,      // alpha_ok [градусы]
             12,      // p_sensor_tk [мкм]
             13.5,      // f_tk [мм]
             40.6,      // alpha_tk [градусы]
             true,   // has_recco
             12000,    // c_hour [руб/ч]
             5000,    // c_operator [руб/ч]
             1000000);  // c_initial [руб]

    // БАС 3: DJI Matrice 3D/3TE
    BAS bas3("DJI Matrice 3D/3TE",
             43,      // t_charge [мин]
             21,      // v_cruise [м/с]
             6,       // v_vertical [м/с]
             2,       // d_turn [м]
             1.6,     // p_sensor_ok [мкм]
             6.83,      // f_ok [мм]
             82.9,      // alpha_ok [градусы]
             12,       // p_sensor_tk [мкм]
             13.5,      // f_tk [мм]
             40.6,      // alpha_tk [градусы]
             true,    // has_recco
             4000,    // c_hour [руб/ч]
             5000,    // c_operator [руб/ч]
             1000000);  // c_initial [руб]

    // БАС 4: Autel Robotics Dragonfish
    BAS bas4("Autel Robotics Dragonfish",
             50,      // t_charge [мин]
             20,      // v_cruise [м/с]
             5,     // v_vertical [м/с]
             3,      // d_turn [м]
             1.34,     // p_sensor_ok [мкм]
             4.5,      // f_ok [мм]
             94,      // alpha_ok [градусы]
             17,      // p_sensor_tk [мкм]
             9.1,      // f_tk [мм]
             36.9,      // alpha_tk [градусы]
             false,   // has_recco
             15000,    // c_hour [руб/ч]
             5000,    // c_operator [руб/ч]
             1000000);  // c_initial [руб]

    basList.append(bas1);
    basList.append(bas2);
    basList.append(bas3);
    basList.append(bas4);
}

void ComputationController::addBAS(const BAS& bas) {
    basList.append(bas);
}

QVector<OperationResult> ComputationController::calculateForMountain(const Mountain& mountain) {
    QVector<OperationResult> results;

    int total = basList.size();
    for (int i = 0; i < total; i++) {
        emit calculationProgress(i + 1, total);

        OperationResult result = calculateForSingleBAS(basList[i], mountain);
        results.append(result);
    }

    emit calculationComplete(results);
    return results;
}

OperationResult ComputationController::calculateForSingleBAS(const BAS& bas, const Mountain& mountain) {
    OperationResult result;
    result.bas = bas;
    result.mountain = mountain;

    // Последовательность расчетов
    result.probability = probabilityModel.calculateOperationProbability(bas, mountain);
    result.basCount = basCountModel.calculateRequiredBASCount(bas, mountain, 0.9);
    result.operationTime = timeModel.calculateTotalOperationTime(bas, mountain, result.basCount);
    result.totalCost = costModel.calculateTotalCost(bas, result.basCount, result.operationTime);
    result.costEffectiveness = costModel.calculateCostEffectiveness(result.totalCost, result.probability);

    return result;
}

OperationResult ComputationController::findBestBAS(const QVector<OperationResult>& results,
                                                   const QString& criterion) {
    if (results.isEmpty()) {
        return OperationResult();
    }

    OperationResult best = results[0];

    for (const auto& result : results) {
        if (criterion == "cost_effectiveness") {
            if (result.costEffectiveness < best.costEffectiveness) {
                best = result;
            }
        } else if (criterion == "probability") {
            if (result.probability > best.probability) {
                best = result;
            }
        } else if (criterion == "cost") {
            if (result.totalCost < best.totalCost) {
                best = result;
            }
        } else if (criterion == "time") {
            if (result.operationTime < best.operationTime) {
                best = result;
            }
        }
    }

    return best;
}
