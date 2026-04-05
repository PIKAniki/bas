#ifndef PROBABILITYMODEL_H
#define PROBABILITYMODEL_H

#include "bas.h"
#include "Mountain.h"

class ProbabilityModel {
public:
    ProbabilityModel();
    double Nident = 2.0;
    double Lkrit = 0.5;
    double PidentZad = 0.8;
    double betta = 1.97;
    double Nobn = 2.0;
    double Ptag = 0.6;
    double Pscan = 0.95;

    // Основной метод расчета вероятности выполнения операции
    double calculateOperationProbability(const BAS& bas, const Mountain& mountain);

    // Методы для расчета составляющих вероятностей
    // Здесь будут добавлены методы на основе ваших формул
    double calculateDetectionProbability(const BAS& bas, const Mountain& mountain);
    double calculateWeatherProbability(const Mountain& mountain);
    double calculateNavigationProbability(const BAS& bas, const Mountain& mountain);
    double calculateRECCOProbability(const BAS& bas, const Mountain& mountain);
    double calculateGSDneeded(const BAS& bas, const Mountain& mountain);
    double calculateHok(const BAS& bas, const Mountain& mountain, double GSDneeded);
    double calculateHtk(const BAS& bas, const Mountain& mountain, double GSDneeded);
    double calculateGSDident(const BAS& bas, const Mountain& mountain, double H);
    double calculatePident(const BAS& bas, const Mountain& mountain, double GSDident);
    double calculateGSDok(const BAS& bas, const Mountain& mountain, double Hok);
    double calculateGSDtk(const BAS& bas, const Mountain& mountain, double Htk);
    double calculatePok(const BAS& bas, const Mountain& mountain, double GSDok);
    double calculatePtk(const BAS& bas, const Mountain& mountain, double GSDtk);
    double calculatePrecco(const BAS& bas, const Mountain& mountain);
    double calculatePobn(double Pok, double Ptk, double Precco);


    // Вспомогательные методы
    double calculateOpticalRange(const BAS& bas, const Mountain& mountain);
    double calculateThermalRange(const BAS& bas, const Mountain& mountain);

private:
    // Приватные вспомогательные функции для расчетов
    double combineIndependentProbabilities(double p1, double p2);
    double combineDependentProbabilities(double p1, double p2, double correlation);
};

#endif // PROBABILITYMODEL_H
