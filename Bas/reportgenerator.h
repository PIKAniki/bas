#ifndef REPORTGENERATOR_H
#define REPORTGENERATOR_H

#include <QString>
#include <QVector>
#include "computationcontroller.h"

class ReportGenerator {
public:
    ReportGenerator();

    // Генерация текстового отчета
    QString generateTextReport(const OperationResult& result);

    // Генерация сравнительного отчета
    QString generateComparisonReport(const QVector<OperationResult>& results);

    // Генерация отчета о лучшем БАС
    QString generateBestBASReport(const OperationResult& best,
                                  const QVector<OperationResult>& allResults);

    // Форматирование данных
    QString formatTime(double minutes);
    QString formatCost(double rubles);
    QString formatProbability(double prob);

private:
    QString createSeparator(int length = 60);
    QString createTableRow(const QString& label, const QString& value, int width = 60);
};

#endif // REPORTGENERATOR_H
