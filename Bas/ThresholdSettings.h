#ifndef THRESHOLDSETTINGS_H
#define THRESHOLDSETTINGS_H

// Структура для хранения пороговых значений
struct ThresholdSettings {
    double probabilityThreshold;  // Минимальная вероятность (%)
    double timeThreshold;         // Максимальное время (минуты)
    double costThreshold;         // Максимальная стоимость (тыс. рублей)
    int countThreshold;           // Оптимальное количество БАС

    ThresholdSettings()
        : probabilityThreshold(70.0),
          timeThreshold(240.0),
          costThreshold(100.0),
          countThreshold(3) {}

    ThresholdSettings(double prob, double time, double cost, int count)
        : probabilityThreshold(prob),
          timeThreshold(time),
          costThreshold(cost),
          countThreshold(count) {}
};

#endif // THRESHOLDSETTINGS_H
