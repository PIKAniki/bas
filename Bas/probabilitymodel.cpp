#include "probabilitymodel.h"
#include <cmath>
#include <QtMath>
#include <QDebug>

ProbabilityModel::ProbabilityModel() {
}

double ProbabilityModel::calculateOperationProbability(const BAS& bas, const Mountain& mountain) {
    // Комплексный расчет общей вероятности
    double GSDneeded = calculateGSDneeded(bas, mountain);
        double Hok = calculateHok(bas, mountain, GSDneeded);
        double Htk = calculateHtk(bas, mountain, GSDneeded);
        double H = fmin(Hok, Htk);
        double GSDident = calculateGSDident(bas, mountain, H);
        double Pident = calculatePident(bas, mountain, GSDident);
        double GSDok = calculateGSDok(bas, mountain, Hok);
        double GSDtk = calculateGSDtk(bas, mountain, Htk);
        double Pok = calculatePok(bas, mountain, GSDok);
        double Ptk = calculatePtk(bas, mountain, GSDtk);
        double Precco = calculatePrecco(bas, mountain);
        double Pobn = calculatePobn(Pok, Ptk, Precco);
        double totalProbability = Pobn * Pident;

        qDebug().noquote() << QString::fromUtf8("\n╔══════════════════════════════════════════════════════════════╗");
        qDebug().noquote() << QString::fromUtf8("║                   РАСЧЕТ ДЛЯ БАС: %1                 ║").arg(bas.getName(), -25);
        qDebug().noquote() << QString::fromUtf8("╠══════════════════════════════════════════════════════════════╣");
        qDebug().noquote() << QString::fromUtf8("║ №  Параметр                     Значение             Ед.изм. ║");
        qDebug().noquote() << QString::fromUtf8("╠══════════════════════════════════════════════════════════════╣");
        qDebug().noquote() << QString::fromUtf8("║ 1  GSD необходимый             %1              м/пикс ║").arg(QString::number(GSDneeded, 'f', 3), 15);
        qDebug().noquote() << QString::fromUtf8("║ 2  Высота обнаружения (Hок)    %1                  м ║").arg(QString::number(Hok, 'f', 1), 15);
        qDebug().noquote() << QString::fromUtf8("║ 3  Высота сопровождения (Hтк)  %1                  м ║").arg(QString::number(Htk, 'f', 1), 15);
        qDebug().noquote() << QString::fromUtf8("║ 4  Рабочая высота (H)          %1                  м ║").arg(QString::number(H, 'f', 1), 15);
        qDebug().noquote() << QString::fromUtf8("║ 5  GSD идентификации           %1              м/пикс ║").arg(QString::number(GSDident, 'f', 3), 15);
        qDebug().noquote() << QString::fromUtf8("║ 6  Вероятность идентификации   %1 (%2%)        - ║")
            .arg(QString::number(Pident, 'f', 4), 8)
            .arg(QString::number(Pident*100, 'f', 1), 6);
        qDebug().noquote() << QString::fromUtf8("║ 7  GSD обнаружения             %1              м/пикс ║").arg(QString::number(GSDok, 'f', 3), 15);
        qDebug().noquote() << QString::fromUtf8("║ 8  GSD сопровождения           %1              м/пикс ║").arg(QString::number(GSDtk, 'f', 3), 15);
        qDebug().noquote() << QString::fromUtf8("║ 9  Вероятность обнаружения     %1 (%2%)        - ║")
            .arg(QString::number(Pok, 'f', 4), 8)
            .arg(QString::number(Pok*100, 'f', 1), 6);
        qDebug().noquote() << QString::fromUtf8("║ 10 Вероятность сопровождения   %1 (%2%)        - ║")
            .arg(QString::number(Ptk, 'f', 4), 8)
            .arg(QString::number(Ptk*100, 'f', 1), 6);
        qDebug().noquote() << QString::fromUtf8("║ 11 Вероятность рекомендаций    %1 (%2%)        - ║")
            .arg(QString::number(Precco, 'f', 4), 8)
            .arg(QString::number(Precco*100, 'f', 1), 6);
        qDebug().noquote() << QString::fromUtf8("║ 12 Вероятность операции        %1 (%2%)        - ║")
            .arg(QString::number(Pobn, 'f', 4), 8)
            .arg(QString::number(Pobn*100, 'f', 1), 6);
        qDebug().noquote() << QString::fromUtf8("╠══════════════════════════════════════════════════════════════╣");
        qDebug().noquote() << QString::fromUtf8("║ 13 ИТОГОВАЯ ВЕРОЯТНОСТЬ        %1 (%2%)        - ║")
            .arg(QString::number(totalProbability, 'f', 4), 8)
            .arg(QString::number(totalProbability*100, 'f', 1), 6);
        qDebug().noquote() << QString::fromUtf8("╚══════════════════════════════════════════════════════════════╝\n");
        return totalProbability;
}

double ProbabilityModel::calculateGSDneeded(const BAS& bas, const Mountain& mountain) {
    double numerator = Nident * Lkrit;
    double denominator = mountain.getKkontr() * qPow(-qLn(1 - PidentZad), 1.0 / betta);
    return numerator / denominator;
}

double ProbabilityModel::calculateGSDident(const BAS& bas, const Mountain& mountain, double H) {
    double numerator = H * bas.getSensorPixelOK();
    double denominator = bas.getFocalLengthOK() * 1000;
    return numerator / denominator;
}

double ProbabilityModel::calculateGSDok(const BAS& bas, const Mountain& mountain, double Hok) {
    double numerator = Hok * bas.getSensorPixelOK();
    double denominator = bas.getFocalLengthOK() * 1000;
    return numerator / denominator;
}

double ProbabilityModel::calculateGSDtk(const BAS& bas, const Mountain& mountain, double Htk) {
    double numerator = Htk * bas.getSensorPixelTK();
    double denominator = bas.getFocalLengthTK() * 1000;
    return numerator / denominator;
}

double ProbabilityModel::calculateHok(const BAS& bas, const Mountain& mountain, double GSDneeded) {
    double numerator = GSDneeded * bas.getFocalLengthOK() * 1000;
    double denominator = bas.getSensorPixelOK();
    return numerator / denominator;
}

double ProbabilityModel::calculateHtk(const BAS& bas, const Mountain& mountain, double GSDneeded) {
    double numerator = GSDneeded * bas.getFocalLengthTK() * 1000;
    double denominator = bas.getSensorPixelTK();
    return numerator / denominator;
}

double ProbabilityModel::calculatePident(const BAS& bas, const Mountain& mountain, double GSDident) {
    double powOfExp = qPow((Nident * Lkrit) / (GSDident * mountain.getKkontr()), betta);
    return 1 - exp(-powOfExp);
}

double ProbabilityModel::calculatePok(const BAS& bas, const Mountain& mountain, double GSDok) {
    double powOfExp = qPow((Nobn * Lkrit) / (GSDok * mountain.getKkontr()), betta);
    return 1 - exp(-powOfExp);
}

double ProbabilityModel::calculatePtk(const BAS& bas, const Mountain& mountain, double GSDtk) {
    double powOfExp = qPow((Nobn * Lkrit) / (GSDtk * mountain.getKkontr()), betta);
    return 1 - exp(-powOfExp);
}

double ProbabilityModel::calculatePrecco(const BAS& bas, const Mountain& mountain) {
    double Precco;
    if (bas.hasRECCO()) {
        Precco = Ptag * Pscan;
    } else {
        Precco = 0.0;
    }
    return Precco;
}

double ProbabilityModel::calculatePobn(double Pok, double Ptk, double Precco) {
    return 1 - (1 - Pok) * (1 - Ptk) * (1 - Precco);
}

double ProbabilityModel::calculateDetectionProbability(const BAS& bas, const Mountain& mountain) {
    // Заглушка для будущих формул
    return 0.85;
}

double ProbabilityModel::calculateWeatherProbability(const Mountain& mountain) {
    // Заглушка для будущих формул
    return 0.90;
}

double ProbabilityModel::calculateNavigationProbability(const BAS& bas, const Mountain& mountain) {
    // Заглушка для будущих формул
    return 0.95;
}

double ProbabilityModel::calculateRECCOProbability(const BAS& bas, const Mountain& mountain) {
    if (!bas.hasRECCO()) {
        return 1.0; // Если нет RECCO, не влияет на вероятность
    }
    // Заглушка для будущих формул
    return 0.75;
}

double ProbabilityModel::calculateOpticalRange(const BAS& bas, const Mountain& mountain) {
    // Формула будет добавлена позже
    return 1000.0;
}

double ProbabilityModel::calculateThermalRange(const BAS& bas, const Mountain& mountain) {
    // Формула будет добавлена позже
    return 800.0;
}

double ProbabilityModel::combineIndependentProbabilities(double p1, double p2) {
    return p1 * p2;
}

double ProbabilityModel::combineDependentProbabilities(double p1, double p2, double correlation) {
    return p1 * p2 * (1.0 + correlation);
}
