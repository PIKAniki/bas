#ifndef MOUNTAINLOADERSERVICE_H
#define MOUNTAINLOADERSERVICE_H

#include <QVector>
#include <QString>
#include "Mountain.h"

class MountainLoaderService {
public:
    MountainLoaderService();

    // Загрузка из CSV файла
    QVector<Mountain> loadFromCSV(const QString& filePath);

    // Загрузка тестовых данных
    QVector<Mountain> loadTestData();

    // Проверка валидности данных
    bool validateMountainData(const Mountain& mountain);

private:
    // Парсинг строки CSV
    QStringList parseCSVLine(const QString& line);

    // Преобразование строки в Mountain объект
    Mountain parseMountainFromCSV(const QStringList& fields, const QStringList& headers);
};

#endif // MOUNTAINLOADERSERVICE_H
